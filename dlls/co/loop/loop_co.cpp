#include "loop_co.h"
#include "loop.h"
#include "co/co_coroutine.h"
#include "co/notify/co_notify.h"

void loopCoInit(LoopCo *co, Loop *loop, std::coroutine_handle<> handle, const std::source_location &location)
{
    co->loop = loop;
    co->ref_count = 2;

    co->terminate = 0;
    co->childType = 0;
    co->childAddress = nullptr;

    co->handle = handle;

    co->timeUs = co->loop->timeUs;
    co->location = location;

    ++co->loop->activeCoroutines;
    DLListTailAdd(&co->loop->activeCoroQueue, &co->node);
}

void loopCoClose(LoopCo *co)
{
    assert(co->ref_count > 0);
    --co->ref_count;
    if (co->ref_count == 0)
    {
        DLListRemove(&co->node);
        DLListTailAdd(&co->loop->clearCoroQueue, &co->node);
    }
}

void loopCoRef(LoopCo *co)
{
    co->ref_count++;
}

void loopCoUnref(LoopCo *co)
{
    assert(co->ref_count > 0);
    --co->ref_count;
    if (co->ref_count == 0)
    {
        DLListRemove(&co->node);
        DLListTailAdd(&co->loop->clearCoroQueue, &co->node);
    }
}

void loopCoCancel(LoopCo *co)
{
    switch (co->childType)
    {
    case LOOP_CO_CHILD_TYPE_HANDLE:
        loopCoCancel(&HandleTypeBase<void>::from_address(co->childAddress).promise().loopCo);
        break;
    case LOOP_CO_CHILD_TYPE_IO:
        loopIoCancel((LoopIo *)co->childAddress);
        break;
    case LOOP_CO_CHILD_TYPE_NOTIFY:
    {
        CoNotify *notify = (CoNotify *)co->childAddress;
        notify->notify(false);
    }
        break;
    case LOOP_CO_CHILD_TYPE_TIMER:
        loopTimerCancel((LoopTimer *)co->childAddress);
        break;
    case LOOP_CO_CHILD_TYPE_WORKER:
        loopWorkerCancel((LoopWorker *)co->childAddress);
        break;
    default:
        break;
    }
}

void loopCoTerminate(LoopCo *co)
{
    co->terminate = 1;

    switch (co->childType)
    {
    case LOOP_CO_CHILD_TYPE_HANDLE:
        loopCoTerminate(&HandleTypeBase<void>::from_address(co->childAddress).promise().loopCo);
        break;
    case LOOP_CO_CHILD_TYPE_IO:
        loopIoCancel((LoopIo *)co->childAddress);
        break;
    case LOOP_CO_CHILD_TYPE_NOTIFY:
    {
        CoNotify *notify = (CoNotify *)co->childAddress;
        notify->notify(false);
    }
        break;
    case LOOP_CO_CHILD_TYPE_TIMER:
        loopTimerCancel((LoopTimer *)co->childAddress);
        break;
    case LOOP_CO_CHILD_TYPE_WORKER:
        loopWorkerCancel((LoopWorker *)co->childAddress);
        break;
    default:
        break;
    }
}
