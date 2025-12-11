#include "oci_pool.h"
#include "oci_conn.h"

#include "ocilib.h"

#include "heap.h"
#include "loop/loop.h"

#include <assert.h>
#include <thread>
#include <map>

static constexpr size_t CONN_THREAD_SIZE = 20;
static constexpr size_t CONN_REQUEST_MAX_SIZE = CONN_THREAD_SIZE;
static constexpr size_t CONN_NODE_MIN_SIZE = 20;
static constexpr size_t CONN_NODE_MAX_SIZE = 300;

static constexpr size_t TRANS_NODE_MIN_SIZE = 20;
static constexpr size_t TRANS_NODE_MAX_SIZE = 100;

struct OciTransConnNode
{
    DLList node;

    OciConn *conn;
    WorkerQueue queue;
    WorkerExecutor *executor;
};

struct OciTransConnPool
{
    DLList list;
    size_t connSize;
    size_t maxConnSize;

    std::mutex mutex;
    std::condition_variable cond;

    WorkerQueue queue;
    WorkerExecutor *executor;
};

struct OciConnNode
{
    HeapNode node;
    Heap *heap;

    OciConn *conn;
    uint32_t size;
    WorkerQueue queue;
    WorkerExecutor *executor;
};

struct OciQueryNode
{
    OciBinder *binder;
    OrmResult *result;
    OciConnNode *conn;
    void (*callback)(OrmResult *result);
};

struct OciBatchNode
{
    OciBatch *batch;
    OrmResult *result;
    OciConnNode *conn;
    void (*callback)(OrmResult *result);
};

struct OciStreamNode
{
    OciStream *stream;
    OrmResult *result;
    OciConnNode *conn;
    void (*callback)(OrmResult *result);
};

static OciTransConnNode *peekOciTransConnNode(OciTransConnPool *pool, const char *db, const char *user, const char *pwd, bool autoCommit)
{
    std::unique_lock locker(pool->mutex);
    if (!DL_LIST_EMPTY(&pool->list))
    {
        return MEMBER_TO_TYPE(DLListTakeFirst(&pool->list), OciTransConnNode, node);
    }

    if (pool->connSize < pool->maxConnSize)
    {
        auto connNode = new OciTransConnNode();
        connNode->conn = new OciConn(db, user, pwd, autoCommit, 0);
        connNode->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);
        pool->connSize++;

        return connNode;
    }

    while (DL_LIST_EMPTY(&pool->list))
    {
        pool->cond.wait(locker);
    }

    return MEMBER_TO_TYPE(DLListTakeFirst(&pool->list), OciTransConnNode, node);
}

static void pushOciTransConnPoolNode(OciTransConnPool *pool, OciTransConnNode *conn)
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

static void ociOnceInit()
{
    if (g_count == 0)
    {
        if (!OCI_Initialize(nullptr, nullptr, OCI_ENV_THREADED | OCI_ENV_CONTEXT))
        {
            abort();
        }
    }

    ++g_count;
}

static void ociOnceRelease()
{
    --g_count;
    if (g_count == 0)
    {
        OCI_Cleanup();
    }
}

struct OciPool::Impl
{
    Heap rHeap;
    Heap wHeap;
    Heap bHeap;
    Heap sHeap;

    OciTransConnPool pool;

    std::string db;
    std::string user;
    std::string pwd;
};

static bool heapCompare(const struct HeapNode *a, const struct HeapNode *b)
{
    OciConnNode *nodeA = MEMBER_TO_TYPE(a, OciConnNode, node);
    OciConnNode *nodeB = MEMBER_TO_TYPE(b, OciConnNode, node);

    return nodeA->size < nodeB->size;
}

static OciConnNode *peekOciConnNode(Heap *heap, const char *db, const char *user, const char *pwd, bool autoCommit, uint32_t fetchSize)
{
    HeapNode *heapNode = heapMin(heap);
    if (heapNode == nullptr)
    {
        // first insert nodes
        for (uint32_t i = 0; i < CONN_NODE_MIN_SIZE; i++)
        {
            OciConnNode *node = new OciConnNode();
            node->conn = new OciConn(db, user, pwd, autoCommit, fetchSize);
            node->heap = heap;
            node->size = 0;
            node->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);
            heapInsert(heap, &node->node, heapCompare);
        }

        heapNode = heapMin(heap);
    }

    assert(heapNode != nullptr);
    OciConnNode *connNode = MEMBER_TO_TYPE(heapNode, OciConnNode, node);
    if (connNode->size >= CONN_REQUEST_MAX_SIZE && heap->nelts < CONN_NODE_MAX_SIZE)
    {
        OciConnNode *node = new OciConnNode();
        node->conn = new OciConn(db, user, pwd, autoCommit, fetchSize);
        node->heap = heap;
        node->size = 1;
        node->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);
        heapInsert(heap, &node->node, heapCompare);
        return node;
    }

    connNode->size++;
    heapRemove(heap, &connNode->node, heapCompare);
    heapInsert(heap, &connNode->node, heapCompare);
    return connNode;
}

OciPool::OciPool(const char *db, const char *user, const char *pwd)
{
    ociOnceInit();

    m_impl = new Impl();
    m_impl->db = db;
    m_impl->user = user;
    m_impl->pwd = pwd;

    heapInit(&m_impl->rHeap);
    heapInit(&m_impl->wHeap);
    heapInit(&m_impl->bHeap);
    heapInit(&m_impl->sHeap);

    m_impl->pool.connSize = 0;
    m_impl->pool.maxConnSize = TRANS_NODE_MAX_SIZE;
    m_impl->pool.executor = WorkerExecutor::newAsyncExecutor(TRANS_NODE_MAX_SIZE);
    DLListInit(&m_impl->pool.list);

    for (int i = 0; i < TRANS_NODE_MIN_SIZE; i++)
    {
        auto connNode = new OciTransConnNode();
        connNode->conn = new OciConn(db, user, pwd, false, 0);
        connNode->executor = WorkerExecutor::newAsyncExecutor(CONN_THREAD_SIZE);

        m_impl->pool.connSize++;
        DLListTailAdd(&m_impl->pool.list, &connNode->node);
    }
}

OciPool::~OciPool()
{
    HeapNode *node = nullptr;
    while ((node = heapMin(&m_impl->rHeap)) != nullptr)
    {
        OciConnNode *connNode = MEMBER_TO_TYPE(node, OciConnNode, node);
        heapDequeue(&m_impl->rHeap, heapCompare);
        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    while ((node = heapMin(&m_impl->wHeap)) != nullptr)
    {
        OciConnNode *connNode = MEMBER_TO_TYPE(node, OciConnNode, node);
        heapDequeue(&m_impl->wHeap, heapCompare);
        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    while ((node = heapMin(&m_impl->bHeap)) != nullptr)
    {
        OciConnNode *connNode = MEMBER_TO_TYPE(node, OciConnNode, node);
        heapDequeue(&m_impl->bHeap, heapCompare);
        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    while ((node = heapMin(&m_impl->sHeap)) != nullptr)
    {
        OciConnNode *connNode = MEMBER_TO_TYPE(node, OciConnNode, node);
        heapDequeue(&m_impl->sHeap, heapCompare);
        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    while (!DL_LIST_EMPTY(&m_impl->pool.list))
    {
        OciTransConnNode *conn = MEMBER_TO_TYPE(DLListTakeFirst(&m_impl->pool.list), OciTransConnNode, node);
        delete conn;
    }

    delete m_impl->pool.executor;
    delete m_impl;

    ociOnceRelease();
}

static void work(LoopWorker *worker)
{
    OciQueryNode *node = (OciQueryNode *)worker->data;
    OciConnNode *connNode = node->conn;

    connNode->conn->exeSql(node->binder, node->result);
}

static void done(LoopWorker *worker, int error)
{
    OciQueryNode *node = (OciQueryNode *)worker->data;
    OciConnNode *connNode = node->conn;

    node->callback(node->result);
    delete node;

    connNode->size--;
    heapRemove(connNode->heap, &connNode->node, heapCompare);
    heapInsert(connNode->heap, &connNode->node, heapCompare);
}

void OciPool::execSql(LoopWorker *worker, OciBinder *binder, OrmResult *result, void (*callback)(OrmResult *result))
{
    OciConnNode *connNode = nullptr;
    if (binder->mode() == OCI_BINDER_MODE_WRITE)
    {
        connNode = peekOciConnNode(&m_impl->wHeap, m_impl->db.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), true, 0);
    }
    else
    {
        connNode = peekOciConnNode(&m_impl->rHeap, m_impl->db.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), false, 5000);
    }

    OciQueryNode *node = new OciQueryNode();
    node->conn = connNode;
    node->binder = binder;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, work, done);
}

static void batchWork(LoopWorker *worker)
{
    OciBatchNode *node = (OciBatchNode *)worker->data;
    OciConnNode *connNode = node->conn;

    connNode->conn->exeBatch(node->batch, node->result);
}

static void batchDone(LoopWorker *worker, int error)
{
    OciBatchNode *node = (OciBatchNode *)worker->data;
    OciConnNode *connNode = node->conn;

    node->callback(node->result);
    delete node;

    connNode->size--;
    heapRemove(connNode->heap, &connNode->node, heapCompare);
    heapInsert(connNode->heap, &connNode->node, heapCompare);
}

void OciPool::execBatch(LoopWorker *worker, OciBatch *batch, OrmResult *result, void (*callback)(OrmResult *result))
{
    OciConnNode *connNode = peekOciConnNode(&m_impl->bHeap, m_impl->db.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), true, 0);
    OciBatchNode *node = new OciBatchNode();

    node->conn = connNode;
    node->batch = batch;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, batchWork, batchDone);
}

static void streamWork(LoopWorker *worker)
{
    OciStreamNode *node = (OciStreamNode *)worker->data;
    OciConnNode *connNode = node->conn;

    connNode->conn->exeStream(node->stream, node->result);
}

static void streamDone(LoopWorker *worker, int error)
{
    OciStreamNode *node = (OciStreamNode *)worker->data;
    OciConnNode *connNode = node->conn;

    node->callback(node->result);
    delete node;

    connNode->size--;
    heapRemove(connNode->heap, &connNode->node, heapCompare);
    heapInsert(connNode->heap, &connNode->node, heapCompare);
}

void OciPool::execStream(LoopWorker *worker, OciStream *stream, OrmResult *result, void (*callback)(OrmResult *result))
{
    OciConnNode *connNode = peekOciConnNode(&m_impl->sHeap, m_impl->db.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), false, 5000);
    OciStreamNode *node = new OciStreamNode();

    node->conn = connNode;
    node->stream = stream;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, streamWork, streamDone);
}

struct OciTransQueryNode
{
    OciBinder *binder;
    OrmResult *result;
    OciTransConnNode *conn;
    void (*callback)(OrmResult *result);
};

struct OciTransBatchNode
{
    OciBatch *batch;
    OrmResult *result;
    OciTransConnNode *conn;
    void (*callback)(OrmResult *result);
};

struct OciTransBeginNode
{
    const char *db;
    const char *user;
    const char *pwd;

    OciTransConnPool *pool;
    OciTransConnNode **conn;

    OrmResult *result;
    void (*callback)(OrmResult *result);
};

struct OciTransCommitNode
{
    OrmResult *result;
    OciTransConnNode *conn;
    void (*callback)(OrmResult *result);
};

struct OciTransRollbackNode
{
    OrmResult *result;
    OciTransConnNode *conn;
    void (*callback)(OrmResult *result);
};

struct OciTransaction::Impl
{
    const char *db;
    const char *user;
    const char *pwd;

    OciTransConnPool *connPool;
    OciTransConnNode *connNode;
};

OciTransaction::OciTransaction(OciPool *pool)
{
    m_impl = new Impl();
    m_impl->db = pool->m_impl->db.c_str();
    m_impl->user = pool->m_impl->user.c_str();
    m_impl->pwd = pool->m_impl->pwd.c_str();
    m_impl->connPool = &pool->m_impl->pool;
    m_impl->connNode = nullptr;
}

OciTransaction::~OciTransaction()
{
    if (m_impl->connNode != nullptr)
    {
        pushOciTransConnPoolNode(m_impl->connPool, m_impl->connNode);
        m_impl->connNode = nullptr;
    }

    delete m_impl;
}

static void transWork(LoopWorker *worker)
{
    OciTransQueryNode *node = (OciTransQueryNode *)worker->data;
    OciTransConnNode *connNode = node->conn;

    connNode->conn->exeSql(node->binder, node->result);
}

static void transDone(LoopWorker *worker, int error)
{
    OciTransQueryNode *node = (OciTransQueryNode *)worker->data;
    node->callback(node->result);
    delete node;
}

void OciTransaction::execSql(LoopWorker *worker, OciBinder *binder, OrmResult *result, void (*callback)(OrmResult *result))
{
    assert(m_impl->connNode != nullptr);
    OciTransConnNode *connNode = m_impl->connNode;
    OciTransQueryNode *node = new OciTransQueryNode();

    node->conn = connNode;
    node->binder = binder;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, transWork, transDone);
}

static void transBatchWork(LoopWorker *worker)
{
    OciTransBatchNode *node = (OciTransBatchNode *)worker->data;
    OciTransConnNode *connNode = node->conn;

    connNode->conn->exeBatch(node->batch, node->result);
}

static void transBatchDone(LoopWorker *worker, int error)
{
    OciTransBatchNode *node = (OciTransBatchNode *)worker->data;

    node->callback(node->result);

    delete node;
}

void OciTransaction::execBatch(LoopWorker *worker, OciBatch *batch, OrmResult *result, void (*callback)(OrmResult *result))
{
    OciTransConnNode *connNode = m_impl->connNode;
    OciTransBatchNode *node = new OciTransBatchNode();

    node->conn = connNode;
    node->batch = batch;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, transBatchWork, transBatchDone);
}

static void transBeginWork(LoopWorker *worker)
{
    OciTransBeginNode *node = (OciTransBeginNode *)worker->data;
    auto &connNode = *node->conn;

    if (connNode == nullptr)
    {
        connNode = peekOciTransConnNode(node->pool, node->db, node->user, node->pwd, false);
    }

    node->result->success = true;
}

static void transBeginDone(LoopWorker *worker, int error)
{
    OciTransBeginNode *node = (OciTransBeginNode *)worker->data;

    node->callback(node->result);

    delete node;
}

void OciTransaction::begin(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result))
{
    OciTransBeginNode *node = new OciTransBeginNode();

    node->pool = m_impl->connPool;
    node->conn = &m_impl->connNode;
    node->user = m_impl->user;
    node->pwd = m_impl->pwd;
    node->db = m_impl->db;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, node->pool->executor, &node->pool->queue, transBeginWork, transBeginDone);
}

static void transCommitWork(LoopWorker *worker)
{
    OciTransCommitNode *node = (OciTransCommitNode *)worker->data;
    OciTransConnNode *connNode = node->conn;

    connNode->conn->commit(node->result);
}

static void transCommitDone(LoopWorker *worker, int error)
{
    OciTransCommitNode *node = (OciTransCommitNode *)worker->data;

    node->callback(node->result);

    delete node;
}

void OciTransaction::commit(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result))
{
    assert(m_impl->connNode != nullptr);

    OciTransConnNode *connNode = m_impl->connNode;
    OciTransCommitNode *node = new OciTransCommitNode();

    node->conn = connNode;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, transCommitWork, transCommitDone);
}

static void transRollbackWork(LoopWorker *worker)
{
    OciTransRollbackNode *node = (OciTransRollbackNode *)worker->data;
    OciTransConnNode *connNode = node->conn;

    connNode->conn->rollback(node->result);
}

static void transRollbackDone(LoopWorker *worker, int error)
{
    OciTransRollbackNode *node = (OciTransRollbackNode *)worker->data;

    node->callback(node->result);

    delete node;
}

void OciTransaction::rollback(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result))
{
    assert(m_impl->connNode != nullptr);

    OciTransConnNode *connNode = m_impl->connNode;
    OciTransRollbackNode *node = new OciTransRollbackNode();

    node->conn = connNode;
    node->result = result;
    node->callback = callback;

    worker->data = node;
    loopWorkerStart(worker, connNode->executor, &connNode->queue, transRollbackWork, transRollbackDone);
}
