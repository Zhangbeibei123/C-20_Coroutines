#include "loop.h"

#include <assert.h>

static std::once_flag g_loop_once_guard;

typedef BOOL(WINAPI *sGetQueuedCompletionStatusEx)(HANDLE CompletionPort,
                                                   LPOVERLAPPED_ENTRY lpCompletionPortEntries,
                                                   ULONG ulCount,
                                                   PULONG ulNumEntriesRemoved,
                                                   DWORD dwMilliseconds,
                                                   BOOL fAlertable);

static sGetQueuedCompletionStatusEx pGetQueuedCompletionStatusEx = nullptr;

static void loopWinApiInit()
{
    HMODULE kernel32 = GetModuleHandleA("kernel32.dll");
    if (kernel32 == nullptr)
    {
        abort();
    }

    pGetQueuedCompletionStatusEx = (sGetQueuedCompletionStatusEx)GetProcAddress(kernel32, "GetQueuedCompletionStatusEx");
}

static void asyncWorkerDone(LoopAsync *async)
{
    DLList *q;
    DLList wq;

    async->loop->wqMutex.lock();
    DL_LIST_MOVE(&async->loop->wq, &wq);
    async->loop->wqMutex.unlock();

    while (!DL_LIST_EMPTY(&wq))
    {
        q = DLListTakeFirst(&wq);

        LoopWorker *worker = MEMBER_TO_TYPE(q, LoopWorker, doneNode);
        auto done = worker->done;
        worker->done = nullptr;

        done(worker, HANDLE_IS_ACTIVE(worker) ? 0 : ECANCELED);
    }
}

static void notifyPostDone(LoopNotify *notify)
{
    DLList *q;
    DLList pq;

    DL_LIST_MOVE(&notify->loop->pq, &pq);
    while (!DL_LIST_EMPTY(&pq))
    {
        q = DLListTakeFirst(&pq);

        LoopPost *post = MEMBER_TO_TYPE(q, LoopPost, node);
        post->done(post);
    }
}

static thread_local Loop *t_loop = nullptr;
static thread_local bool t_isLoopThread = false;

void setLoopThread()
{
    // 判断是否已经创建Loop线程
    assert(!t_isLoopThread);

    t_isLoopThread = true;
    t_loop = new Loop();
}

void clearLoopThread()
{
    t_isLoopThread = false;
    delete t_loop;
    t_loop = nullptr;
}

bool isLoopThread()
{
    return t_isLoopThread;
}

void setLoopStop()
{
    assert(isLoopThread());
    threadLoop()->stopFlag = true;
}

bool isLoopStop()
{
    assert(isLoopThread());
    return threadLoop()->stopFlag;
}

Loop *threadLoop()
{
    return t_isLoopThread ? t_loop : nullptr;
}

int loopInit(Loop *loop)
{
    std::call_once(g_loop_once_guard, loopWinApiInit);

    assert(isLoopThread());

    loop->stopFlag = false;

    // time
    LARGE_INTEGER prefFrequency;
    if (!QueryPerformanceFrequency(&prefFrequency))
    {
        abort();
    }
    loop->hrtimeFrequency = prefFrequency.QuadPart;

    loop->timeUs = 0;
    loopUpdateTime(loop);

    // coroutine
    loop->activeCoroutines = 0;
    DLListInit(&loop->activeCoroQueue);
    DLListInit(&loop->clearCoroQueue);

    // handle
    loop->activeHandles = 0;
    DLListInit(&loop->handleQueue);

    // req pending queue
    loop->activeReqs = 0;
    DLListInit(&loop->reqPendingQueue);

    // timer
    loop->timerCount = 0;
    heapInit(&loop->timerHeap);

    // iocp
    loop->iocp = CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0, 0);
    if (loop->iocp == nullptr)
    {
        abort();
    }

    // wq
    DLListInit(&loop->wq);
    loopAsyncInit(&loop->wqAsync, loop);
    loopAsyncStart(&loop->wqAsync, asyncWorkerDone);

    // post
    DLListInit(&loop->pq);
    loopNotifyInit(&loop->pqNotify, loop);
    loopNotifyStart(&loop->pqNotify, notifyPostDone);

    return 0;
}

int loopClose(Loop *loop)
{
    assert(!loopAlive(loop));

    loopAsyncClose(&loop->wqAsync);

    loopNotifyClose(&loop->pqNotify);

    return 0;
}

extern bool timerLessThan(const HeapNode *node1, const HeapNode *node2);

static void loopRunTimers(Loop *loop)
{
    HeapNode *node;
    while (nullptr != (node = heapMin(&loop->timerHeap)))
    {
        LoopTimer *timer = MEMBER_TO_TYPE(node, LoopTimer, timerNode);

        if (timer->timeoutUs > loop->timeUs)
        {
            // no timer timeout
            break;
        }

        // stop
        loopTimerStop(timer);

        // timeout
        timer->callback(timer, 0);
    }
}

static void runAsyncRequest(LoopRequest *req)
{
    LoopAsync *async = (LoopAsync *)req->data;

    atomic_set_bool(&async->sendFlag, false);

    if (HANDLE_IS_ACTIVE(async))
    {
        async->callback(async);
    }
}

static void runAsyncNewRequest(LoopRequest *req)
{
    LoopAsyncNew *async = (LoopAsyncNew *)req->data;

    atomic_set_bool(&async->sendFlag, false);

    if (HANDLE_IS_ACTIVE(async))
    {
        async->callback(async);
    }
    else if (!HANDLE_IS_REF(async))
    {
        delete async;
    }
}

static void runNotifyRequest(LoopRequest *req)
{
    LoopNotify *notify = (LoopNotify *)req->data;

    notify->sendFlag = false;

    if (HANDLE_IS_ACTIVE(notify))
    {
        notify->callback(notify);
    }
}

static void runIoRequest(LoopRequest *req)
{
    LoopIo *io = (LoopIo *)req->data;
    io->callback(io);
}

static void loopRunRequests(Loop *loop)
{
    DLList *node;
    LoopRequest *req;

    DLList list;
    DL_LIST_MOVE(&loop->reqPendingQueue, &list);

    while (!DL_LIST_EMPTY(&list))
    {
        node = DLListTakeFirst(&list);
        req = MEMBER_TO_TYPE(node, LoopRequest, node);

        switch (req->type)
        {
        case REQUEST_TYPE_ASYNC:
            runAsyncRequest(req);
            break;
        case REQUEST_TYPE_ASYNC_NEW:
            runAsyncNewRequest(req);
            break;
        case REQUEST_TYPE_NOTIFY:
            runNotifyRequest(req);
            break;
        case REQUEST_TYPE_IO:
            runIoRequest(req);
            break;
        default:
            break;
        }
    }
}

static void loopPoll(Loop *loop, uint64_t timeout)
{
    uint64_t timeoutPoint = loop->timeUs + timeout;
    OVERLAPPED_ENTRY overlappeds[128];
    bool success;
    ULONG count, i;
    LoopRequest *req;
    for (;;)
    {
        success = pGetQueuedCompletionStatusEx(loop->iocp, overlappeds, ARRAYSIZE(overlappeds), &count, (DWORD)(timeout / 1000), false);

        if (success)
        {
            for (i = 0; i < count; i++)
            {
                if (overlappeds[i].lpOverlapped)
                {
                    req = MEMBER_TO_TYPE(overlappeds[i].lpOverlapped, LoopRequest, overlapped);
                    DLListTailAdd(&loop->reqPendingQueue, &req->node);
                }
            }
        }
        else if (GetLastError() != WAIT_TIMEOUT)
        {
            abort();
        }
        else if (timeout > 0)
        {
            loopUpdateTime(loop);

            if (timeoutPoint > loop->timeUs)
            {
                timeout = timeoutPoint - loop->timeUs;
                continue;
            }
        }

        break;
    }
}

static void loopPollWin(Loop *loop, uint64_t timeout)
{
    DWORD bytes;
    ULONG_PTR key;
    OVERLAPPED *overlapped;
    LoopRequest *req;
    uint64_t timeoutPoint = loop->timeUs + timeout;
    for (;;)
    {
        GetQueuedCompletionStatus(loop->iocp, &bytes, &key, &overlapped, (DWORD)(timeout / 1000));

        if (overlapped)
        {
            req = MEMBER_TO_TYPE(overlapped, LoopRequest, overlapped);
            DLListTailAdd(&loop->reqPendingQueue, &req->node);

            loopUpdateTime(loop);
        }
        else if (GetLastError() != WAIT_TIMEOUT)
        {
            abort();
        }
        else if (timeout > 0)
        {
            loopUpdateTime(loop);
            if (timeoutPoint > loop->timeUs)
            {
                timeout = timeoutPoint - loop->timeUs;
                continue;
            }
        }

        break;
    }
}

static void loopClearCoroutines(Loop *loop)
{
    DLList list;
    DL_LIST_MOVE(&loop->clearCoroQueue, &list);

    while (!DL_LIST_EMPTY(&list))
    {
        LoopCo *loopCo = (LoopCo *)DLListTakeFirst(&list);
        loopCo->handle.destroy();

        --loop->activeCoroutines;
    }
}

int loopRun(Loop *loop)
{
    uint64_t timeout;
    while (true)
    {
        loopUpdateTime(loop);

        loopRunTimers(loop);

        loopRunRequests(loop);

        loopClearCoroutines(loop);

        if (!loopAlive(loop))
        {
            break;
        }

        timeout = loopBackendTimeout(loop);

        if (pGetQueuedCompletionStatusEx)
        {
            loopPoll(loop, timeout);
        }
        else
        {
            loopPollWin(loop, timeout);
        }
    }

    return 0;
}

int loopRunOnce(Loop *loop)
{
    loopUpdateTime(loop);

    loopRunTimers(loop);

    loopRunRequests(loop);

    loopClearCoroutines(loop);

    if (!loopAlive(loop))
    {
        return 0;
    }

    if (pGetQueuedCompletionStatusEx)
    {
        loopPoll(loop, 0);
    }
    else
    {
        loopPollWin(loop, 0);
    }

    loopRunTimers(loop);

    loopRunRequests(loop);

    loopClearCoroutines(loop);

    return 0;
}

int loopRunTimeout(Loop *loop, uint64_t timeout)
{
    loopUpdateTime(loop);

    loopRunTimers(loop);

    loopRunRequests(loop);

    loopClearCoroutines(loop);

    if (!loopAlive(loop))
    {
        return 0;
    }

    if (pGetQueuedCompletionStatusEx)
    {
        loopPoll(loop, timeout);
    }
    else
    {
        loopPollWin(loop, timeout);
    }

    loopRunTimers(loop);

    loopRunRequests(loop);

    loopClearCoroutines(loop);

    return 0;
}

int loopUpdateTime(Loop *loop)
{
    uint64_t newTime = loopHrtime(loop, TIME_UNIT_USEC);
    assert(newTime >= loop->timeUs);
    loop->timeUs = newTime;

    return 0;
}

bool loopAlive(Loop *loop)
{
    if (loop->activeReqs > 0)
    {
        return true;
    }

    if (loop->activeHandles > 2)
    {
        return true;
    }

    if (loop->activeCoroutines > 0)
    {
        return true;
    }

    return false;
}

uint64_t loopHrtime(Loop *loop, uint32_t unit)
{
    LARGE_INTEGER counter;
    double unitFreq;
    double result;

    if (!QueryPerformanceCounter(&counter))
    {
        abort();
    }

    unitFreq = (double)loop->hrtimeFrequency / unit;
    result = (double)counter.QuadPart / unitFreq;
    return (uint64_t)result;
}

uint64_t loopBackendTimeout(Loop *loop)
{
    if (loop->stopFlag)
    {
        return 0;
    }

    if (loop->activeHandles > 0)
    {
        return loopNextTimeout(loop);
    }

    if (loop->activeReqs > 0)
    {
        return loopNextTimeout(loop);
    }

    if (DL_LIST_EMPTY(&loop->reqPendingQueue))
    {
        return loopNextTimeout(loop);
    }

    return 0;
}

uint64_t loopNextTimeout(Loop *loop)
{
    HeapNode *node = heapMin(&loop->timerHeap);
    if (nullptr == node)
    {
        return -1;
    }

    LoopTimer *timer = MEMBER_TO_TYPE(node, LoopTimer, timerNode);
    if (timer->timeoutUs <= loop->timeUs)
    {
        return 0;
    }

    uint64_t diff = timer->timeoutUs - loop->timeUs;

    return diff;
}
