#ifndef __LOOP_ASYNC_NEW_H__
#define __LOOP_ASYNC_NEW_H__

#include "macro.h"
#include "loop_handle.h"

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

struct Loop;

struct LoopAsyncNew
{
    void *data;
    Loop *loop;

    uint32_t type;
    uint32_t flags;

    DLList node;

    void (*callback)(LoopAsyncNew *async);
    volatile bool sendFlag;

    LoopRequest req;
};

LOOP_API_EXPORT LoopAsyncNew *loopAsyncNewCreate(Loop *loop);

LOOP_API_EXPORT int loopAsyncNewFree(LoopAsyncNew *async);

LOOP_API_EXPORT int loopAsyncNewStart(LoopAsyncNew *async, void (*callback)(LoopAsyncNew *));

LOOP_API_EXPORT int loopAsyncNewStop(LoopAsyncNew *async);

LOOP_API_EXPORT int loopAsyncNewSend(LoopAsyncNew *async);

#endif // __LOOP_ASYNC_NEW_H__
