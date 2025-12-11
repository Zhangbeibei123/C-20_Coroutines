#ifndef __THREADPOOL_H__
#define __THREADPOOL_H__

#include "macro.h"
#include <stdint.h>

#ifdef _THREADPOOL_API_EXPORT
#define THREADPOOL_API_EXPORT API_EXPORT
#else
#define THREADPOOL_API_EXPORT
#endif

class THREADPOOL_API_EXPORT ThreadPool
{
public:
    ThreadPool();

    ~ThreadPool();

    void init(uint32_t size);

    void release(void (*pending)(void (*routine)(ThreadPool *, void *), void *ctx));

    void pushBack(void (*routine)(ThreadPool *, void *), void *ctx);

    void pushFront(void (*routine)(ThreadPool *, void *), void *ctx);

public:
    uint32_t idleThreads() const;

    uint32_t size() const;

private:
    static void worker(ThreadPool *pool);

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __THREADPOOL_H__
