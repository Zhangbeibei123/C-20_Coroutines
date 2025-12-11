#include "threadpool.h"

#include "dllist.h"

#include <atomic>
#include <functional>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <list>
#include <vector>
#include <set>

static DLList g_exitNode;

struct PoolNode
{
    DLList node;
    void (*routine)(ThreadPool *, void *);
    void *ctx;
};

struct ThreadPool::Impl
{
    uint32_t idleThreads;
    uint32_t size;

    std::mutex mutex;
    std::condition_variable cond;
    DLList tasks; // 任务头节点

    std::vector<std::thread> threads;
};

ThreadPool::ThreadPool()
{
    m_impl = new Impl();
    m_impl->idleThreads = 0;
    m_impl->size = 0;

    DLListInit(&m_impl->tasks);
}

ThreadPool::~ThreadPool()
{
    delete m_impl;
}

void ThreadPool::init(uint32_t size)
{
    m_impl->threads.clear();
    m_impl->threads.reserve(size);
    for (uint32_t i = 0; i < size; i++)
    {
        std::thread t(&ThreadPool::worker, this);
        m_impl->threads.emplace_back(std::move(t));
    }

    m_impl->size = size;
}

void ThreadPool::release(void (*pending)(void (*routine)(ThreadPool *, void *), void *ctx))
{
    m_impl->mutex.lock();

    // 插入结束节点
    DLListHeadAdd(&m_impl->tasks, &g_exitNode);
    m_impl->cond.notify_all();
    m_impl->mutex.unlock();

    for (auto &t : m_impl->threads)
    {
        if (t.joinable())
        {
            t.join();
        }
    }

    DLListTakeFirst(&m_impl->tasks);

    DLList *n, *next;
    DL_LIST_FOREACH(&m_impl->tasks, n, next)
    {
        PoolNode *node = (PoolNode *)n;
        pending(node->routine, node->ctx);
        delete node;
    }

    DLListInit(&m_impl->tasks);
}

// m_pool.pushBack(&AsyncExecutor::executorRoutine, queue); queue->fun1->fun2->fun3
void ThreadPool::pushBack(void (*routine)(ThreadPool *, void *), void *ctx)
{
    PoolNode *node = new PoolNode();
    node->routine = routine;
    node->ctx = ctx;

    m_impl->mutex.lock();
    DLListTailAdd(&m_impl->tasks, &node->node);

    if (m_impl->idleThreads > 0)
    {
        m_impl->cond.notify_one();
    }

    m_impl->mutex.unlock();
}

void ThreadPool::pushFront(void (*routine)(ThreadPool *, void *), void *ctx)
{
    PoolNode *node = new PoolNode();
    node->routine = routine;
    node->ctx = ctx;

    m_impl->mutex.lock();
    DLListHeadAdd(&m_impl->tasks, &node->node);

    if (m_impl->idleThreads > 0)
    {
        m_impl->cond.notify_one();
    }

    m_impl->mutex.unlock();
}

uint32_t ThreadPool::idleThreads() const { return m_impl->idleThreads; }

uint32_t ThreadPool::size() const { return m_impl->size; }

void ThreadPool::worker(ThreadPool *pool)
{
    std::unique_lock<std::mutex> lock(pool->m_impl->mutex);
    while (true)
    {
        while (DL_LIST_EMPTY(&pool->m_impl->tasks))
        {
            ++pool->m_impl->idleThreads;
            pool->m_impl->cond.wait(lock);
            --pool->m_impl->idleThreads;
        }

        DLList *node = DL_LIST_FIRST(&pool->m_impl->tasks);

        if (node == &g_exitNode)
        {
            pool->m_impl->cond.notify_one();
            break;
        }

        DLListRemove(node);

        lock.unlock();

        PoolNode *pNode = (PoolNode *)node;
        pNode->routine(pool, pNode->ctx);

        delete pNode;

        lock.lock();
    }
}