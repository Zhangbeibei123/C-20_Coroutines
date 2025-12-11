#include "loop_worker.h"
#include "loop.h"
#include "pool/threadpool.h"

struct WorkerQueue::Impl
{
    std::mutex mutex;

    DLList workers;
    size_t size;
};

class AsyncExecutor : public WorkerExecutor
{
public:
    AsyncExecutor(uint32_t threadSize)
    {
        init(threadSize);
    }

    ~AsyncExecutor()
    {
        release();
    }

    void init(uint32_t threadSize)
    {
        m_pool.init(threadSize);
    }

    void release()
    {
        m_pool.release(executorCancelTasks);
    }

    bool push(LoopWorker *worker, WorkerQueue *queue) override
    {
        worker->queue = queue;

        queue->m_impl->mutex.lock();
        DLListTailAdd(&queue->m_impl->workers, &worker->workNode);
        const bool scheduler = queue->m_impl->size == 0;
        ++queue->m_impl->size;
        queue->m_impl->mutex.unlock();

        if (scheduler)
        {
            m_pool.pushBack(&AsyncExecutor::executorRoutine, queue);
        }

        return true;
    }

private:
    static void executorRoutine(ThreadPool *pool, void *ctx)
    {
        bool finish = true;
        LoopWorker *worker = nullptr;
        WorkerQueue *queue = (WorkerQueue *)ctx;

        queue->m_impl->mutex.lock();
        if (!DL_LIST_EMPTY(&queue->m_impl->workers))
        {
            worker = MEMBER_TO_TYPE(DLListTakeFirst(&queue->m_impl->workers), LoopWorker, workNode);
            --queue->m_impl->size;
            finish = queue->m_impl->size == 0;
        }
        queue->m_impl->mutex.unlock();

        if (worker == nullptr)
        {
            return;
        }

        // 先插入任务
        if (!finish)
        {
            pool->pushBack(&AsyncExecutor::executorRoutine, queue);
        }

        // work : add(x,y)
        worker->work(worker);
        worker->work = nullptr;

        worker->loop->wqMutex.lock();
        DLListTailAdd(&worker->loop->wq, &worker->doneNode);
        loopAsyncSend(&worker->loop->wqAsync);
        worker->loop->wqMutex.unlock();
    }

    static void executorCancelTasks(void (*routine)(ThreadPool *pool, void *), void *ctx)
    {
        assert(isLoopThread());

        WorkerQueue *queue = (WorkerQueue *)ctx;

        while (!DL_LIST_EMPTY(&queue->m_impl->workers))
        {
            LoopWorker *worker = MEMBER_TO_TYPE(DLListTakeFirst(&queue->m_impl->workers), LoopWorker, workNode);
            worker->done(worker, ECANCELED);
        }
    }

private:
    ThreadPool m_pool;
};

class SyncExecutor : public WorkerExecutor
{
public:
    SyncExecutor(uint32_t threadSize)
    {
        init(threadSize);
    }

    ~SyncExecutor()
    {
        release();
    }

    void init(uint32_t threadSize)
    {
        m_pool.init(threadSize);
    }

    void release()
    {
        m_pool.release(executorCancelTasks);
    }

    bool push(LoopWorker *worker, WorkerQueue *queue) override
    {
        worker->queue = queue;

        queue->m_impl->mutex.lock();
        DLListTailAdd(&queue->m_impl->workers, &worker->workNode);
        const bool scheduler = queue->m_impl->size == 0;
        ++queue->m_impl->size;
        queue->m_impl->mutex.unlock();

        if (scheduler)
        {
            m_pool.pushBack(&SyncExecutor::executorRoutine, queue);
        }

        return true;
    }

private:
    static void executorRoutine(ThreadPool *pool, void *ctx)
    {
        LoopWorker *worker = nullptr;
        WorkerQueue *queue = (WorkerQueue *)ctx;

        queue->m_impl->mutex.lock();
        if (!DL_LIST_EMPTY(&queue->m_impl->workers))
        {
            worker = MEMBER_TO_TYPE(DLListTakeFirst(&queue->m_impl->workers), LoopWorker, workNode);
        }
        queue->m_impl->mutex.unlock();

        if (worker == nullptr)
        {
            return;
        }

        worker->work(worker);

        worker->loop->wqMutex.lock();
        DLListTailAdd(&worker->loop->wq, &worker->doneNode);
        loopAsyncSend(&worker->loop->wqAsync);
        worker->loop->wqMutex.unlock();

        bool finish = true;
        queue->m_impl->mutex.lock();
        --queue->m_impl->size;
        finish = queue->m_impl->size == 0;
        queue->m_impl->mutex.unlock();

        if (!finish)
        {
            pool->pushBack(&SyncExecutor::executorRoutine, queue);
        }
    }

    static void executorCancelTasks(void (*routine)(ThreadPool *pool, void *), void *ctx)
    {
        assert(isLoopThread());

        WorkerQueue *queue = (WorkerQueue *)ctx;

        while (!DL_LIST_EMPTY(&queue->m_impl->workers))
        {
            LoopWorker *worker = MEMBER_TO_TYPE(DLListTakeFirst(&queue->m_impl->workers), LoopWorker, workNode);
            worker->done(worker, ECANCELED);
        }
    }

private:
    ThreadPool m_pool;
};

class ExectorManager
{
public:
    static ExectorManager *getInstance()
    {
        static ExectorManager *g_instance = new ExectorManager();
        return g_instance;
    }

    void init()
    {
        uint32_t threadSize = std::thread::hardware_concurrency();
        threadSize = threadSize < 4 ? 4 : threadSize;

        m_asyncWorkerExecutor = new AsyncExecutor(threadSize);
        m_syncWorkerExecutor = new SyncExecutor(threadSize);
    }

    void release()
    {
        if (m_asyncWorkerExecutor != nullptr)
        {
            delete m_asyncWorkerExecutor;
            m_asyncWorkerExecutor = nullptr;
        }

        if (m_syncWorkerExecutor != nullptr)
        {
            delete m_syncWorkerExecutor;
            m_syncWorkerExecutor = nullptr;
        }
    }

    AsyncExecutor *getAsyncWorkerExecutor()
    {
        return m_asyncWorkerExecutor;
    }

    SyncExecutor *getSyncWorkerExecutor()
    {
        return m_syncWorkerExecutor;
    }

public:
    ExectorManager()
        : m_asyncWorkerExecutor(nullptr),
          m_syncWorkerExecutor(nullptr)
    {
    }

    ~ExectorManager()
    {
    }

private:
    AsyncExecutor *m_asyncWorkerExecutor;
    SyncExecutor *m_syncWorkerExecutor;
};

void WorkerGlobal::init()
{
    auto instance = ExectorManager::getInstance();
    instance->init();
}

void WorkerGlobal::release()
{
    auto instance = ExectorManager::getInstance();
    instance->release();

    delete instance;
}

WorkerExecutor *WorkerGlobal::getAsyncWorkerExecutor()
{
    return ExectorManager::getInstance()->getAsyncWorkerExecutor();
}

WorkerExecutor *WorkerGlobal::getSyncWorkerExecutor()
{
    return ExectorManager::getInstance()->getSyncWorkerExecutor();
}

WorkerQueue::WorkerQueue()
{
    m_impl = new Impl();
    m_impl->size = 0;

    DLListInit(&m_impl->workers);
}

WorkerQueue::~WorkerQueue()
{
    delete m_impl;
}

size_t WorkerQueue::size() const
{
    std::unique_lock locker(m_impl->mutex);
    return m_impl->size;
}

bool WorkerQueue::cancel(LoopWorker *worker)
{
    std::unique_lock locker(m_impl->mutex);
    if (worker->workNode.pre == nullptr || worker->workNode.next == nullptr)
    {
        return false;
    }

    DLListRemove(&worker->workNode);
    --m_impl->size;

    return true;
}

int loopWorkerInit(LoopWorker *worker, Loop *loop)
{
    memset(worker, 0, sizeof(*worker));

    HANDLE_REF(worker, loop, HANDLE_TYPE_WORKER);

    return 0;
}

int loopWorkerClose(LoopWorker *worker)
{
    if (!HANDLE_IS_REF(worker))
    {
        return EINVAL;
    }

    loopWorkerStop(worker);

    HANDLE_UN_REF(worker);

    return 0;
}

// // null, excutor， null head， work(add(x+y)), done(..resume)
int loopWorkerStart(LoopWorker *worker, WorkerExecutor *executor, WorkerQueue *queue, void (*work)(LoopWorker *), void (*done)(LoopWorker *, int))
{
    assert(work != nullptr);
    assert(done != nullptr);

    worker->work = work; // add（x,y）
    worker->done = done;

    HANDLE_ACTIVE(worker);

    executor->push(worker, queue);

    return 0;
}

int loopWorkerCancel(LoopWorker *worker)
{
    if (!HANDLE_IS_ACTIVE(worker))
    {
        return EINVAL;
    }

    HANDLE_UN_ACTIVE(worker);

    if (worker->queue->cancel(worker))
    {
        worker->done(worker, ECANCELED);
    }

    return 0;
}

int loopWorkerStop(LoopWorker *worker)
{
    if (!HANDLE_IS_ACTIVE(worker))
    {
        return EINVAL;
    }

    HANDLE_UN_ACTIVE(worker);

    worker->work = nullptr;
    worker->done = nullptr;

    return 0;
}

WorkerExecutor::WorkerExecutor()
{
}

WorkerExecutor::~WorkerExecutor()
{
}

WorkerExecutor *WorkerExecutor::newAsyncExecutor(uint32_t threadSize)
{
    return new AsyncExecutor(threadSize);
}

WorkerExecutor *WorkerExecutor::newSyncExecutor(uint32_t threadSize)
{
    return new SyncExecutor(threadSize);
}