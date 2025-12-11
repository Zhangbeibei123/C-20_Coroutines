#include "loop_timer.h"
#include "loop.h"

#include <assert.h>

bool timerLessThan(const HeapNode *node1, const HeapNode *node2)
{
    LoopTimer *timer1 = MEMBER_TO_TYPE(node1, LoopTimer, timerNode);
    LoopTimer *timer2 = MEMBER_TO_TYPE(node2, LoopTimer, timerNode);

    if (timer1->timeoutUs < timer2->timeoutUs)
    {
        return true;
    }

    if (timer1->timeoutUs > timer2->timeoutUs)
    {
        return false;
    }

    return timer1->id < timer2->id;
}

int loopTimerInit(LoopTimer *timer, Loop *loop)
{
    memset(timer, 0, sizeof(*timer));

    HANDLE_REF(timer, loop, HANDLE_TYPE_TIMER);

    return 0;
}

int loopTimerClose(LoopTimer *timer)
{
    if (!HANDLE_IS_REF(timer))
    {
        return EINVAL;
    }

    loopTimerStop(timer);

    HANDLE_UN_REF(timer);

    return 0;
}

int loopTimerStart(LoopTimer *timer, uint64_t delayUs, void (*callback)(LoopTimer *, int))
{
    assert(callback != nullptr);

    if (HANDLE_IS_ACTIVE(timer))
    {
        return EBUSY;
    }

    HANDLE_ACTIVE(timer);

    timer->delayUs = delayUs; // 50s
    timer->timeoutUs = timer->loop->timeUs + delayUs; // 绝对unix时间戳  与 Loop的unix比较，判断是否超时
    timer->callback = callback;
    timer->id = timer->loop->timerCount++;

    heapInsert(&timer->loop->timerHeap, &timer->timerNode, timerLessThan);

    return 0;
}

LOOP_API_EXPORT int loopTimerCancel(LoopTimer *timer)
{
    if (!HANDLE_IS_ACTIVE(timer))
    {
        return EINVAL;
    }

    HANDLE_UN_ACTIVE(timer);
    heapRemove(&timer->loop->timerHeap, &timer->timerNode, timerLessThan);

    timer->callback(timer, ECANCELED);

    return 0;
}

int loopTimerStop(LoopTimer *timer)
{
    if (!HANDLE_IS_ACTIVE(timer))
    {
        return EINVAL;
    }

    heapRemove(&timer->loop->timerHeap, &timer->timerNode, timerLessThan);
    HANDLE_UN_ACTIVE(timer);

    return 0;
}
