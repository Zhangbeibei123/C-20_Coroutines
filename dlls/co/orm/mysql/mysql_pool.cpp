#include "mysql_pool.h"
#include "mysql_conn.h"

#include "mysql.h"

#include "heap.h"
#include "loop/loop.h"

#include <assert.h>
#include <thread>

static constexpr size_t CONN_THREAD_SIZE = 1;
static constexpr size_t CONN_REQUEST_SIZE = 3;
static constexpr size_t CONN_NODE_MIN_SIZE = 20;
static constexpr size_t CONN_NODE_MAX_SIZE = 100;

static constexpr size_t TRANS_NODE_MIN_SIZE = 20;
static constexpr size_t TRANS_NODE_MAX_SIZE = 100;

struct MysqlTransConnNode
{
    DLList node;
    DLList clearNode;

    MysqlConn *conn;
    WorkerQueue queue;
    WorkerExecutor *executor;
};

struct MysqlTransConnPool
{
    DLList list;
    DLList clearList;

    size_t connSize;
    size_t maxConnSize;

    std::mutex mutex;
    std::condition_variable cond;

    WorkerQueue queue;
    WorkerExecutor *executor;
};

static MysqlTransConnNode *peekMysqlTransConnNode(MysqlTransConnPool *pool, const char *host, const char *user, const char *pwd, const char *db, unsigned int port, bool autoCommit)
{
    std::unique_lock locker(pool->mutex);
    if (!DL_LIST_EMPTY(&pool->list))
    {
        return MEMBER_TO_TYPE(DLListTakeFirst(&pool->list), MysqlTransConnNode, node);
    }

    if (pool->connSize < pool->maxConnSize)
    {
        auto connNode = new MysqlTransConnNode();
        connNode->conn = new MysqlConn(host, user, pwd, db, port, autoCommit);
        connNode->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);
        pool->connSize++;

        DLListTailAdd(&pool->clearList, &connNode->clearNode);
        return connNode;
    }

    while (DL_LIST_EMPTY(&pool->list))
    {
        pool->cond.wait(locker);
    }

    return MEMBER_TO_TYPE(DLListTakeFirst(&pool->list), MysqlTransConnNode, node);
}

static void pushMysqlTransConnPoolNode(MysqlTransConnPool *pool, MysqlTransConnNode *conn)
{
    std::unique_lock locker(pool->mutex);
    if (DL_LIST_EMPTY(&pool->list))
    {
        DLListTailAdd(&pool->list, &conn->node);
        pool->cond.notify_one();
    }
    else
    {
        DLListTailAdd(&pool->list, &conn->node);
    }
}

static uint16_t g_count = 0;

static void mysqlOnceInit()
{
    if (g_count == 0)
    {
        if (mysql_library_init(0, nullptr, nullptr))
        {
            abort();
        }
    }

    ++g_count;
}

static void mysqlOnceRelease()
{
    --g_count;

    if (g_count == 0)
    {
        mysql_library_end();
    }
}

struct MysqlConnNode
{
    HeapNode node;
    Heap *heap;

    MysqlConn *conn; // up:port ---> mysql
    uint32_t size; // n 条 连接

    WorkerQueue queue; // head node --> fun1 --> func2
    WorkerExecutor *executor; // 管理 thread pool
};

struct MysqlQueryNode
{
    MysqlBinder *binder;
    OrmResult *result;
    MysqlConnNode *conn;

    void (*callback)(OrmResult *result);
};

struct MysqlPool::Impl
{
    Heap rHeap;
    Heap wHeap;

    MysqlTransConnPool pool;

    std::string host;
    std::string user;
    std::string pwd;
    std::string db;
    unsigned int port;

    std::jthread thread;
};

static bool heapCompare(const struct HeapNode *a, const struct HeapNode *b)
{
    MysqlConnNode *nodeA = MEMBER_TO_TYPE(a, MysqlConnNode, node);
    MysqlConnNode *nodeB = MEMBER_TO_TYPE(b, MysqlConnNode, node);

    return nodeA->size < nodeB->size;
}

static MysqlConnNode *peekMysqlConnNode(Heap *heap, const char *host, const char *user, const char *pwd, const char *db, unsigned int port, bool autoCommit)
{
    HeapNode *heapNode = heapMin(heap);

    // 连接池没有初始化，则初始创建20个node = 20 条conn
    if (heapNode == nullptr)
    {
        for (uint32_t i = 0; i < CONN_NODE_MIN_SIZE; i++)
        {
            MysqlConnNode *node = new MysqlConnNode();
            node->conn = new MysqlConn(host, user, pwd, db, port, autoCommit);
            node->heap = heap;
            node->size = 0;
            // 创建单线程的线程池
            // 异步线程池里面的线程数量 = 1
            node->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);
            heapInsert(heap, &node->node, heapCompare);
        }

        heapNode = heapMin(heap);
    }

    assert(heapNode != nullptr);
    MysqlConnNode *connNode = MEMBER_TO_TYPE(heapNode, MysqlConnNode, node);

    // 超过最大阈值（每条连接执行3条sql）且没有超过连接池最大数目（100条连接）
    // 则创建新连接
    if (connNode->size >= CONN_REQUEST_SIZE && heap->nelts < CONN_NODE_MAX_SIZE)
    {
        MysqlConnNode *node = new MysqlConnNode();
        node->conn = new MysqlConn(host, user, pwd, db, port, autoCommit);
        node->heap = heap;
        node->size = 1;
        node->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);
        heapInsert(heap, &node->node, heapCompare);
        return node;
    }

    // 有新的sql请求
    connNode->size++;

    // 调整小根堆
    heapRemove(heap, &connNode->node, heapCompare);
    heapInsert(heap, &connNode->node, heapCompare);
    return connNode;
}

MysqlPool::MysqlPool(const char *host, const char *user, const char *pwd, const char *db, unsigned int port)
{
    mysqlOnceInit();

    m_impl = new Impl();
    m_impl->host = host;
    m_impl->user = user;
    m_impl->pwd = pwd;
    m_impl->db = db;
    m_impl->port = port;

    heapInit(&m_impl->rHeap);
    heapInit(&m_impl->wHeap);

    m_impl->pool.connSize = 0;
    m_impl->pool.maxConnSize = TRANS_NODE_MAX_SIZE;
    m_impl->pool.executor = WorkerExecutor::newAsyncExecutor(TRANS_NODE_MAX_SIZE);
    DLListInit(&m_impl->pool.list);
    DLListInit(&m_impl->pool.clearList);

    for (int i = 0; i < TRANS_NODE_MIN_SIZE; i++)
    {
        auto connNode = new MysqlTransConnNode();
        connNode->conn = new MysqlConn(host, user, pwd, db, port, false);
        connNode->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);

        m_impl->pool.connSize++;
        DLListTailAdd(&m_impl->pool.list, &connNode->node);
    }

    m_impl->thread = std::jthread(clearConnQueryWorker, this);
}

MysqlPool::~MysqlPool()
{
    m_impl->thread.request_stop();
    if (m_impl->thread.joinable())
    {
        m_impl->thread.join();
    }

    HeapNode *node = nullptr;
    while ((node = heapMin(&m_impl->rHeap)) != nullptr)
    {
        MysqlConnNode *connNode = MEMBER_TO_TYPE(node, MysqlConnNode, node);
        heapDequeue(&m_impl->rHeap, heapCompare);
        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    while ((node = heapMin(&m_impl->wHeap)) != nullptr)
    {
        MysqlConnNode *connNode = MEMBER_TO_TYPE(node, MysqlConnNode, node);
        heapDequeue(&m_impl->wHeap, heapCompare);
        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    while (!DL_LIST_EMPTY(&m_impl->pool.list))
    {
        MysqlTransConnNode *conn = MEMBER_TO_TYPE(DLListTakeFirst(&m_impl->pool.list), MysqlTransConnNode, node);
        delete conn;
    }

    delete m_impl->pool.executor;
    delete m_impl;

    mysqlOnceRelease();
}

// 线程池执行work函数
static void work(LoopWorker *worker)
{
    MysqlQueryNode *node = (MysqlQueryNode *)worker->data;
    MysqlConnNode *connNode = node->conn;

    connNode->conn->exeSql(node->binder, node->result);
}

static void done(LoopWorker *worker, int error)
{
    MysqlQueryNode *node = (MysqlQueryNode *)worker->data;
    MysqlConnNode *connNode = node->conn;

    node->callback(node->result);
    delete node;

    connNode->size--;

    heapRemove(connNode->heap, &connNode->node, heapCompare);
    heapInsert(connNode->heap, &connNode->node, heapCompare);
}

void MysqlPool::execSql(LoopWorker *worker, MysqlBinder *binder, OrmResult *result, void (*callback)(OrmResult *result))
{
    MysqlConnNode *connNode = nullptr;
    if (binder->mode() == MYSQL_BINDER_MODE_WRITE)
    {
        // 获取最小负载的连接node
        // peekMysqlConnNode : 从连接池小根堆里面，去选择一个负载最小的一个节点
        // 负载最小：node里面的conn最少
        connNode = peekMysqlConnNode(&m_impl->wHeap, m_impl->host.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), m_impl->db.c_str(), m_impl->port, true);
    }
    else
    {
        connNode = peekMysqlConnNode(&m_impl->rHeap, m_impl->host.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), m_impl->db.c_str(), m_impl->port, true);
    }

    MysqlQueryNode *node = new MysqlQueryNode();

    node->conn = connNode;
    node->binder = binder;
    node->result = result;
    node->callback = callback;

    worker->data = node;

    // 线程池里面讲过
    loopWorkerStart(worker, connNode->executor, &connNode->queue, work, done);
}

void MysqlPool::clearConnQueryWorker(std::stop_token token, MysqlPool *pool)
{
    uint32_t count = 0;
    while (!token.stop_requested())
    {
        if (++count % 30 != 0)
        {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        heapForeach(heapMin(&pool->m_impl->wHeap), heapClearConnQueryCallback);
        heapForeach(heapMin(&pool->m_impl->rHeap), heapClearConnQueryCallback);

        DLList *n, *next;
        DL_LIST_FOREACH(&pool->m_impl->pool.clearList, n, next)
        {
            MysqlTransConnNode *connNode = MEMBER_TO_TYPE(n, MysqlTransConnNode, clearNode);
            connNode->conn->clearQuery();
        }
    }
}

void MysqlPool::heapClearConnQueryCallback(HeapNode *node)
{
    MysqlConnNode *ctx = MEMBER_TO_TYPE(node, MysqlConnNode, node);
    ctx->conn->clearQuery();
}

struct MysqlTransQueryNode
{
    MysqlBinder *binder;
    OrmResult *result;
    MysqlTransConnNode *conn;

    void (*callback)(OrmResult *result);
};

struct MysqlTransBeginNode
{
    const char *host;
    const char *user;
    const char *pwd;
    const char *db;
    unsigned int port;

    MysqlTransConnPool *pool;
    MysqlTransConnNode **conn;

    OrmResult *result;
    void (*callback)(OrmResult *result);
};

struct MysqlTransCommitNode
{
    MysqlTransConnNode *conn;

    OrmResult *result;
    void (*callback)(OrmResult *result);
};

struct MysqlTransRollbackNode
{
    MysqlTransConnNode *conn;

    OrmResult *result;
    void (*callback)(OrmResult *result);
};

struct MysqlTransaction::Impl
{
    const char *host;
    const char *user;
    const char *pwd;
    const char *db;
    unsigned int port;

    MysqlTransConnPool *connPool;
    MysqlTransConnNode *connNode;
};

MysqlTransaction::MysqlTransaction(MysqlPool *pool)
{
    m_impl = new Impl();
    m_impl->host = pool->m_impl->host.c_str();
    m_impl->user = pool->m_impl->user.c_str();
    m_impl->pwd = pool->m_impl->pwd.c_str();
    m_impl->db = pool->m_impl->db.c_str();
    m_impl->port = pool->m_impl->port;

    m_impl->connPool = &pool->m_impl->pool;
    m_impl->connNode = nullptr;
}

MysqlTransaction::~MysqlTransaction()
{
    if (m_impl->connNode != nullptr)
    {
        pushMysqlTransConnPoolNode(m_impl->connPool, m_impl->connNode);
        m_impl->connNode = nullptr;
    }

    delete m_impl;
}

static void transWork(LoopWorker *worker)
{
    MysqlTransQueryNode *node = (MysqlTransQueryNode *)worker->data;
    MysqlTransConnNode *connNode = node->conn;

    connNode->conn->exeSql(node->binder, node->result);
}

static void transDone(LoopWorker *worker, int error)
{
    MysqlTransQueryNode *node = (MysqlTransQueryNode *)worker->data;
    node->callback(node->result);
    delete node;
}

void MysqlTransaction::execSql(LoopWorker *worker, MysqlBinder *binder, OrmResult *result, void (*callback)(OrmResult *result))
{
    assert(m_impl->connNode != nullptr);
    MysqlTransConnNode *connNode = m_impl->connNode;
    MysqlTransQueryNode *node = new MysqlTransQueryNode();

    node->conn = connNode;
    node->binder = binder;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, transWork, transDone);
}

static void transBeginWork(LoopWorker *worker)
{
    MysqlTransBeginNode *node = (MysqlTransBeginNode *)worker->data;
    auto &connNode = *node->conn;

    if (connNode == nullptr)
    {
        connNode = peekMysqlTransConnNode(node->pool, node->host, node->user, node->pwd, node->db, node->port, false);
    }

    node->result->success = true;
}

static void transBeginDone(LoopWorker *worker, int error)
{
    MysqlTransBeginNode *node = (MysqlTransBeginNode *)worker->data;

    node->callback(node->result);

    delete node;
}

void MysqlTransaction::begin(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result))
{
    MysqlTransBeginNode *node = new MysqlTransBeginNode();

    node->pool = m_impl->connPool;
    node->conn = &m_impl->connNode;

    node->host = m_impl->host;
    node->user = m_impl->user;
    node->pwd = m_impl->pwd;
    node->db = m_impl->db;
    node->port = m_impl->port;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, node->pool->executor, &node->pool->queue, transBeginWork, transBeginDone);
}

static void transCommitWork(LoopWorker *worker)
{
    MysqlTransCommitNode *node = (MysqlTransCommitNode *)worker->data;
    MysqlTransConnNode *connNode = node->conn;

    connNode->conn->commit(node->result);
}

static void transCommitDone(LoopWorker *worker, int error)
{
    MysqlTransCommitNode *node = (MysqlTransCommitNode *)worker->data;

    node->callback(node->result);

    delete node;
}

void MysqlTransaction::commit(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result))
{
    assert(m_impl->connNode != nullptr);
    MysqlTransConnNode *connNode = m_impl->connNode;
    MysqlTransCommitNode *node = new MysqlTransCommitNode();

    node->conn = connNode;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, transCommitWork, transCommitDone);
}

static void transRollbackWork(LoopWorker *worker)
{
    MysqlTransRollbackNode *node = (MysqlTransRollbackNode *)worker->data;
    MysqlTransConnNode *connNode = node->conn;

    connNode->conn->rollback(node->result);
}

static void transRollbackDone(LoopWorker *worker, int error)
{
    MysqlTransRollbackNode *node = (MysqlTransRollbackNode *)worker->data;

    node->callback(node->result);

    delete node;
}

void MysqlTransaction::rollback(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result))
{
    assert(m_impl->connNode != nullptr);
    MysqlTransConnNode *connNode = m_impl->connNode;
    MysqlTransRollbackNode *node = new MysqlTransRollbackNode();

    node->conn = connNode;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, transRollbackWork, transRollbackDone);
}