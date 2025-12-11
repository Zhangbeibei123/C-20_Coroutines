#ifndef __LOOP_WORKER_H__
#define __LOOP_WORKER_H__

#include "macro.h"
#include "dllist.h"

#include <mutex>

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

struct Loop;

struct LoopWorker
{
    DLList node;
    DLList workNode;
    DLList doneNode;
    class WorkerQueue *queue;

    void *data;
    Loop *loop;

    uint32_t type;
    uint32_t flags;

    void (*work)(LoopWorker *);
    void (*done)(LoopWorker *, int);
};

class LOOP_API_EXPORT WorkerQueue
{
    friend class AsyncExecutor;
    friend class SyncExecutor;

public:
    WorkerQueue();
    ~WorkerQueue();

    size_t size() const;

    bool cancel(LoopWorker *worker);

private:
    struct Impl;
    Impl *m_impl;
};

class LOOP_API_EXPORT WorkerExecutor
{
public:
    WorkerExecutor();
    virtual ~WorkerExecutor();

    virtual bool push(LoopWorker *worker, WorkerQueue *queue) = 0;

public:
    static WorkerExecutor *newAsyncExecutor(uint32_t threadSize);

    static WorkerExecutor *newSyncExecutor(uint32_t threadSize);
};

class LOOP_API_EXPORT WorkerGlobal
{
public:
    static void init();

    static void release();

public:
    static WorkerExecutor *getAsyncWorkerExecutor();

    static WorkerExecutor *getSyncWorkerExecutor();
};

LOOP_API_EXPORT int loopWorkerInit(LoopWorker *worker, Loop *loop);

LOOP_API_EXPORT int loopWorkerClose(LoopWorker *worker);

LOOP_API_EXPORT int loopWorkerStart(LoopWorker *worker, WorkerExecutor *executor, WorkerQueue *queue, void (*work)(LoopWorker *), void (*done)(LoopWorker *, int));

LOOP_API_EXPORT int loopWorkerCancel(LoopWorker *worker);

LOOP_API_EXPORT int loopWorkerStop(LoopWorker *worker);


#endif // __LOOP_WORKER_H__
