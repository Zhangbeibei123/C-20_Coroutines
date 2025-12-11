#include "loop_async.h"
#include "loop.h"
#include "atomic.h"

#include <assert.h>

int loopAsyncInit(LoopAsync *async, Loop *loop)
{
    memset(async, 0, sizeof(*async));

    HANDLE_REF(async, loop, HANDLE_TYPE_ASYNC);

    REQUEST_INIT(&async->req, REQUEST_TYPE_ASYNC);
    async->req.data = async;

    return 0;
}

int loopAsyncClose(LoopAsync *async)
{
    if (!HANDLE_IS_REF(async))
    {
        return EINVAL;
    }

    loopAsyncStop(async);

    HANDLE_UN_REF(async);

    return 0;
}

int loopAsyncStart(LoopAsync* async, void (*callback)(LoopAsync*))
{
    assert(callback != nullptr);

    if (HANDLE_IS_ACTIVE(async))
    {
        return EBUSY;
    }

    HANDLE_ACTIVE(async);

    async->callback = callback;

    return 0;
}

int loopAsyncStop(LoopAsync *async)
{
    if (!HANDLE_IS_ACTIVE(async))
    {
        return EINVAL;
    }

    HANDLE_UN_ACTIVE(async);

    return 0;
}

int loopAsyncSend(LoopAsync *async)
{
    if (!HANDLE_IS_ACTIVE(async))
    {
        return EINVAL;
    }

    if (!atomic_set_bool(&async->sendFlag, true))
    {
        REQUEST_POST(&async->req, async->loop);
    }

    return 0;
}
