#ifndef __LOOP_NOTIFY_H__
#define __LOOP_NOTIFY_H__

#include "macro.h"
#include "loop_handle.h"

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

struct Loop;

struct LoopNotify
{
    void *data;
    Loop *loop;

    uint32_t type;
    uint32_t flags;

    DLList node;

    void (*callback)(LoopNotify *notify);
    bool sendFlag;

    LoopRequest req;
};

LOOP_API_EXPORT int loopNotifyInit(LoopNotify *notify, Loop *loop);

LOOP_API_EXPORT int loopNotifyClose(LoopNotify *notify);

LOOP_API_EXPORT int loopNotifyStart(LoopNotify *notify, void (*callback)(LoopNotify *));

LOOP_API_EXPORT int loopNotifyStop(LoopNotify *notify);

LOOP_API_EXPORT int loopNotifySend(LoopNotify *notify);

#endif // __LOOP_NOTIFY_H__
