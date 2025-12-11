#include "loop_async_new.h"
#include "loop.h"
#include "atomic.h"

#include <assert.h>

LoopAsyncNew *loopAsyncNewCreate(Loop *loop)
{
    LoopAsyncNew *async = new LoopAsyncNew();
    memset(async, 0, sizeof(*async));

    HANDLE_REF(async, loop, HANDLE_TYPE_ASYNC_NEW);

    REQUEST_INIT(&async->req, REQUEST_TYPE_ASYNC_NEW);
    async->req.data = async;

    return async;
}

int loopAsyncNewFree(LoopAsyncNew *async)
{
    if (!HANDLE_IS_REF(async))
    {
        return EINVAL;
    }

    loopAsyncNewStop(async);

    HANDLE_UN_REF(async);

    loopAsyncNewSend(async);

    return 0;
}

int loopAsyncNewStart(LoopAsyncNew *async, void (*callback)(LoopAsyncNew *))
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

int loopAsyncNewStop(LoopAsyncNew *async)
{
    if (!HANDLE_IS_ACTIVE(async))
    {
        return EINVAL;
    }

    HANDLE_UN_ACTIVE(async);

    return 0;
}

int loopAsyncNewSend(LoopAsyncNew *async)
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
