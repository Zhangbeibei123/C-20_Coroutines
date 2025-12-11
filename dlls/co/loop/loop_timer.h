#ifndef __LOOP_TIMER_H__
#define __LOOP_TIMER_H__

#include "macro.h"
#include "loop_handle.h"
#include "heap.h"

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

struct Loop;

struct LoopTimer
{
    void *data;
    Loop *loop;

    uint32_t type;
    uint32_t flags;

    DLList node;

    void (*callback)(LoopTimer *timer, int);

    uint64_t id;
    uint64_t delayUs;
    uint64_t timeoutUs;
    HeapNode timerNode;
};

LOOP_API_EXPORT int loopTimerInit(LoopTimer *timer, Loop *loop);

LOOP_API_EXPORT int loopTimerClose(LoopTimer *timer);

LOOP_API_EXPORT int loopTimerStart(LoopTimer *timer, uint64_t delayUs, void (*callback)(LoopTimer *, int));

LOOP_API_EXPORT int loopTimerCancel(LoopTimer *timer);

LOOP_API_EXPORT int loopTimerStop(LoopTimer *timer);

#endif // __LOOP_TIMER_H__
