#include "loop_io.h"
#include "loop.h"

int loopIoInit(LoopIo *io, Loop *loop)
{
    memset(io, 0, sizeof(*io));

    io->loop = loop;

    REQUEST_INIT(&io->req, REQUEST_TYPE_IO);
    io->req.data = io;

    return 0;
}

int loopIoClose(LoopIo *io)
{
    loopIoStop(io);

    return 0;
}

int loopIoStart(LoopIo *io, HANDLE handle, void (*callback)(LoopIo *))
{
    assert(callback != nullptr);

    if (REQUEST_IS_ACTIVE(&io->req))
    {
        return EBUSY;
    }

    REQUEST_ACTIVE(&io->req, io->loop);

    io->handle = handle;
    io->callback = callback;

    return 0;
}

int loopIoCancel(LoopIo *io)
{
    if (!REQUEST_IS_ACTIVE(&io->req))
    {
        return EINVAL;
    }

    REQUEST_UN_ACTIVE(&io->req, io->loop);

    CancelIoEx(io->handle, &io->req.overlapped);

    return 0;
}

int loopIoStop(LoopIo *io)
{
    if (!REQUEST_IS_ACTIVE(&io->req))
    {
        return EINVAL;
    }

    REQUEST_UN_ACTIVE(&io->req, io->loop);

    return 0;
}
