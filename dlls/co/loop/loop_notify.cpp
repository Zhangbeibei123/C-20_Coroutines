#include "loop_notify.h"
#include "loop.h"
#include "atomic.h"

#include <assert.h>

int loopNotifyInit(LoopNotify *notify, Loop *loop)
{
    memset(notify, 0, sizeof(*notify));

    HANDLE_REF(notify, loop, HANDLE_TYPE_NOTIFY);

    REQUEST_INIT(&notify->req, REQUEST_TYPE_NOTIFY);
    notify->req.data = notify;

    return 0;
}

int loopNotifyClose(LoopNotify *notify)
{
    if (!HANDLE_IS_REF(notify))
    {
        return EINVAL;
    }

    loopNotifyStop(notify);

    HANDLE_UN_REF(notify);

    return 0;
}

int loopNotifyStart(LoopNotify *notify, void (*callback)(LoopNotify *))
{
    assert(callback != nullptr);

    if (HANDLE_IS_ACTIVE(notify))
    {
        return EBUSY;
    }

    HANDLE_ACTIVE(notify);

    notify->callback = callback;

    return 0;
}

int loopNotifyStop(LoopNotify *notify)
{
    if (!HANDLE_IS_ACTIVE(notify))
    {
        return EINVAL;
    }

    HANDLE_UN_ACTIVE(notify);

    return 0;
}

int loopNotifySend(LoopNotify *notify)
{
    if (!HANDLE_IS_ACTIVE(notify))
    {
        return EINVAL;
    }

    if (!notify->sendFlag)
    {
        notify->sendFlag = true;

        REQUEST_POST(&notify->req, notify->loop);
    }

    return 0;
}
