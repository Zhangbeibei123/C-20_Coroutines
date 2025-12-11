#ifndef __LOOP_H__
#define __LOOP_H__

#include "macro.h"
#include "dllist.h"
#include "heap.h"
#include "atomic.h"

#include "loop_async.h"
#include "loop_async_new.h"
#include "loop_notify.h"
#include "loop_timer.h"
#include "loop_worker.h"
#include "loop_io.h"
#include "loop_co.h"
#include "loop_post.h"

#include <stdint.h>
#include <assert.h>

#include <mutex>

#include <Windows.h>

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

#define TIME_UNIT_NANOSEC 1000000000
#define TIME_UNIT_USEC 1000000
#define TIME_UNIT_MSEC 1000

struct Loop
{
    // stop flag 
    bool stopFlag;

    // time 记录当前事件，用于判断超时事件
    uint64_t hrtimeFrequency;
    uint64_t timeUs;

    // coroutine 链表形式管理协程
    uint64_t activeCoroutines;
    DLList activeCoroQueue;
    DLList clearCoroQueue;

    // handle
    uint64_t activeHandles;
    DLList handleQueue;

    // req 链表管理处理IO、网络请求
    uint64_t activeReqs;
    DLList reqPendingQueue;

    // timer  链表管理小根堆定时器
    uint64_t timerCount;
    Heap timerHeap;

    // loop io completion port 完成端口，监听线程池
    HANDLE iocp; 

    // worker queue 链表形式管理线程池任务
    DLList wq;
    LoopAsync wqAsync;
    std::mutex wqMutex;

    // post queue
    DLList pq;
    LoopNotify pqNotify;
};

struct Loop;

LOOP_API_EXPORT void setLoopThread();

LOOP_API_EXPORT void clearLoopThread();

LOOP_API_EXPORT bool isLoopThread();

LOOP_API_EXPORT void setLoopStop();

LOOP_API_EXPORT bool isLoopStop();

LOOP_API_EXPORT Loop *threadLoop();

LOOP_API_EXPORT int loopInit(Loop *loop);

LOOP_API_EXPORT int loopClose(Loop *loop);

LOOP_API_EXPORT int loopRun(Loop *loop);

LOOP_API_EXPORT int loopRunOnce(Loop *loop);

LOOP_API_EXPORT int loopRunTimeout(Loop *loop, uint64_t timeout);

LOOP_API_EXPORT int loopUpdateTime(Loop *loop);

LOOP_API_EXPORT bool loopAlive(Loop *loop);

LOOP_API_EXPORT uint64_t loopHrtime(Loop *loop, uint32_t unit);

LOOP_API_EXPORT uint64_t loopBackendTimeout(Loop *loop);

LOOP_API_EXPORT uint64_t loopNextTimeout(Loop *loop);

#endif // __LOOP_H__
