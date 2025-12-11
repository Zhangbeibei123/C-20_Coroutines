#ifndef __LOOP_REQUEST_H__
#define __LOOP_REQUEST_H__

#include "dllist.h"

#include <stdint.h>

#include <Windows.h>

enum : uint32_t
{
    REQUEST_TYPE_UNKNOWN,
    REQUEST_TYPE_ASYNC,
    REQUEST_TYPE_ASYNC_NEW,
    REQUEST_TYPE_NOTIFY,
    REQUEST_TYPE_IO,
};

enum : uint32_t
{
    REQUEST_FLAG_ACTIVE = 1,
};

struct LoopRequest
{
    void *data;
    uint32_t type;
    uint32_t flags;

    DLList node;
    OVERLAPPED overlapped;
};

#define REQUEST_IS_ACTIVE(_req) (((_req)->flags) & REQUEST_FLAG_ACTIVE)

#define REQUEST_ACTIVE(_req, _loop)           \
    do                                        \
    {                                         \
        assert(!REQUEST_IS_ACTIVE(_req));     \
        (_req)->flags |= REQUEST_FLAG_ACTIVE; \
        (_loop)->activeReqs++;                \
    } while (0)

#define REQUEST_UN_ACTIVE(_req, _loop)         \
    do                                         \
    {                                          \
        assert(REQUEST_IS_ACTIVE(_req));       \
        (_req)->flags &= ~REQUEST_FLAG_ACTIVE; \
        assert((_loop)->activeReqs > 0);       \
        (_loop)->activeReqs--;                 \
    } while (0)

#define REQUEST_INIT(_req, _type)        \
    do                                   \
    {                                    \
        (_req)->type = _type;            \
        (_req)->overlapped.Internal = 0; \
    } while (0)

#define REQUEST_POST(_req, _loop)                                                  \
    do                                                                             \
    {                                                                              \
        if (!PostQueuedCompletionStatus((_loop)->iocp, 0, 0, &(_req)->overlapped)) \
        {                                                                          \
            abort();                                                               \
        }                                                                          \
    } while (0)

#endif // __LOOP_REQUEST_H__
