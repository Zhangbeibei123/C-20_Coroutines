#include "sqlite_pool.h"
#include "sqlite_conn.h"

#include "dllist.h"
#include "loop/loop.h"

#include <assert.h>

static constexpr size_t CONN_NODE_MIN_SIZE = 10;
static constexpr size_t CONN_REQUEST_MAX_SIZE = 10;

struct SqlitePoolCtx
{
    HeapNode node;

    Heap *heap;
    uint32_t size;

    WorkerQueue queue;
    WorkerExecutor *executor;
    SqliteConn *conn;
};

struct SqliteQueryNode
{
    SqliteBinder *binder;
    OrmResult *result;
    SqlitePoolCtx *ctx;
    void (*callback)(OrmResult *result);

    void (*work)(LoopWorker *worker);
    void (*done)(LoopWorker *worker, int error);
};

struct SqlitePool::Impl
{
    std::string path;
    std::jthread thread;

    Heap rHeap;
    Heap wHeap;
};

static bool heapCompare(const struct HeapNode *a, const struct HeapNode *b)
{
    SqlitePoolCtx *nodeA = MEMBER_TO_TYPE(a, SqlitePoolCtx, node);
    SqlitePoolCtx *nodeB = MEMBER_TO_TYPE(b, SqlitePoolCtx, node);

    return nodeA->size < nodeB->size;
}

static SqlitePoolCtx *peekSqlitePoolCtx(Heap *heap, const char *path)
{
    HeapNode *heapNode = heapMin(heap);
    if (heapNode == nullptr)
    {
        // first insert nodes
        for (uint32_t i = 0; i < CONN_NODE_MIN_SIZE; i++)
        {
            SqlitePoolCtx *node = new SqlitePoolCtx();
            node->conn = new SqliteConn(path);
            node->heap = heap;
            node->size = 0;
            node->executor = WorkerExecutor::newAsyncExecutor(1);
            heapInsert(heap, &node->node, heapCompare);
        }

        heapNode = heapMin(heap);
    }

    assert(heapNode != nullptr);
    SqlitePoolCtx *connNode = MEMBER_TO_TYPE(heapNode, SqlitePoolCtx, node);
    if (connNode->size >= CONN_REQUEST_MAX_SIZE)
    {
        SqlitePoolCtx *node = new SqlitePoolCtx();
        node->conn = new SqliteConn(path);
        node->heap = heap;
        node->size = 1;
        node->executor = WorkerExecutor::newAsyncExecutor(1);
        heapInsert(heap, &node->node, heapCompare);
        return node;
    }

    connNode->size++;
    heapRemove(heap, &connNode->node, heapCompare);
    heapInsert(heap, &connNode->node, heapCompare);
    return connNode;
}

SqlitePool::SqlitePool(const char *path)
{
    m_impl = new Impl();
    m_impl->path = path;

    heapInit(&m_impl->rHeap);
    heapInit(&m_impl->wHeap);

    m_impl->thread = std::jthread(clearConnQueryWorker, this);
}

SqlitePool::~SqlitePool()
{
    m_impl->thread.request_stop();
    if (m_impl->thread.joinable())
    {
        m_impl->thread.join();
    }

    HeapNode *node = nullptr;
    while ((node = heapMin(&m_impl->rHeap)) != nullptr)
    {
        SqlitePoolCtx *connNode = MEMBER_TO_TYPE(node, SqlitePoolCtx, node);
        heapDequeue(&m_impl->rHeap, heapCompare);

        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    while ((node = heapMin(&m_impl->wHeap)) != nullptr)
    {
        SqlitePoolCtx *connNode = MEMBER_TO_TYPE(node, SqlitePoolCtx, node);
        heapDequeue(&m_impl->wHeap, heapCompare);

        delete connNode->executor;
        delete connNode->conn;
        delete connNode;
    }

    delete m_impl;
}

const std::string &SqlitePool::path() const
{
    return m_impl->path;
}

static void work(LoopWorker *worker)
{
    SqliteQueryNode *queryNode = (SqliteQueryNode *)worker->data;
    SqlitePoolCtx *ctx = queryNode->ctx;

    ctx->conn->execSql(queryNode->binder, queryNode->result);
}

static void done(LoopWorker *worker, int error)
{
    SqliteQueryNode *queryNode = (SqliteQueryNode *)worker->data;
    SqlitePoolCtx *ctx = queryNode->ctx;

    queryNode->callback(queryNode->result);

    delete queryNode;

    ctx->size--;
    heapRemove(ctx->heap, &ctx->node, heapCompare);
    heapInsert(ctx->heap, &ctx->node, heapCompare);
}

void SqlitePool::execSql(struct LoopWorker *worker, SqliteBinder *binder, OrmResult *result, void (*callback)(OrmResult *))
{
    SqlitePoolCtx *ctx = nullptr;
    if (binder->mode() == SQLITE_BINDER_MODE_WRITE)
    {
        ctx = peekSqlitePoolCtx(&m_impl->wHeap, m_impl->path.c_str());
    }
    else
    {
        ctx = peekSqlitePoolCtx(&m_impl->rHeap, m_impl->path.c_str());
    }

    SqliteQueryNode *queryNode = new SqliteQueryNode();
    queryNode->binder = binder;
    queryNode->result = result;
    queryNode->callback = callback;
    queryNode->work = work;
    queryNode->done = done;
    queryNode->ctx = ctx;

    worker->data = queryNode;
    loopWorkerStart(worker, ctx->executor, &ctx->queue, queryNode->work, queryNode->done);
}

void SqlitePool::clearConnQueryWorker(std::stop_token token, SqlitePool *pool)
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
    }
}

void SqlitePool::heapClearConnQueryCallback(struct HeapNode *node)
{
    SqlitePoolCtx *ctx = MEMBER_TO_TYPE(node, SqlitePoolCtx, node);
    ctx->conn->clearQuery();
}

struct SqliteTransaction::Impl
{
    SqlitePoolCtx ctx;
};

SqliteTransaction::SqliteTransaction(const char *path)
{
    m_impl = new Impl();
    m_impl->ctx.executor = WorkerExecutor::newAsyncExecutor(1);
    m_impl->ctx.conn = new SqliteConn(path);
}

SqliteTransaction::~SqliteTransaction()
{
    delete m_impl->ctx.executor;
    delete m_impl->ctx.conn;
    delete m_impl;
}

static void transactionWork(LoopWorker *worker)
{
    SqliteQueryNode *queryNode = (SqliteQueryNode *)worker->data;
    SqlitePoolCtx *ctx = queryNode->ctx;

    ctx->conn->execSql(queryNode->binder, queryNode->result);
}

static void transactionDone(LoopWorker *worker, int error)
{
    SqliteQueryNode *queryNode = (SqliteQueryNode *)worker->data;
    SqlitePoolCtx *ctx = queryNode->ctx;

    queryNode->callback(queryNode->result);
    delete queryNode;
}

void SqliteTransaction::execSql(LoopWorker *worker, SqliteBinder *binder, OrmResult *result, void (*callback)(OrmResult *))
{
    SqliteQueryNode *queryNode = new SqliteQueryNode();
    queryNode->binder = binder;
    queryNode->result = result;
    queryNode->callback = callback;
    queryNode->work = transactionWork;
    queryNode->done = transactionDone;

    SqlitePoolCtx *ctx = &m_impl->ctx;
    queryNode->ctx = ctx;

    worker->data = queryNode;
    loopWorkerStart(worker, ctx->executor, &ctx->queue, queryNode->work, queryNode->done);
}

void SqliteTransaction::begin(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *))
{
    static SqliteBinder g_binder(SqliteBinderMode::SQLITE_BINDER_MODE_WRITE, "BEGIN;");

    execSql(worker, &g_binder, result, callback);
}

void SqliteTransaction::commit(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *))
{
    static SqliteBinder g_binder(SqliteBinderMode::SQLITE_BINDER_MODE_WRITE, "COMMIT;");
    execSql(worker, &g_binder, result, callback);
}

void SqliteTransaction::rollback(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *))
{
    static SqliteBinder g_binder(SqliteBinderMode::SQLITE_BINDER_MODE_WRITE, "ROLLBACK;");
    execSql(worker, &g_binder, result, callback);
}
