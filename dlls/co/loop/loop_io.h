#ifndef __LOOP_IO_H__
#define __LOOP_IO_H__

#include "macro.h"
#include "loop_request.h"

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

struct Loop;

struct LoopIo
{
    Loop *loop;

    HANDLE handle;
    void (*callback)(LoopIo *io);

    LoopRequest req;
};

LOOP_API_EXPORT int loopIoInit(LoopIo *io, Loop *loop);

LOOP_API_EXPORT int loopIoClose(LoopIo *io);

LOOP_API_EXPORT int loopIoStart(LoopIo *io, HANDLE handle, void (*callback)(LoopIo *));

LOOP_API_EXPORT int loopIoCancel(LoopIo *io);

LOOP_API_EXPORT int loopIoStop(LoopIo *io);

#endif // __LOOP_IO_H__
