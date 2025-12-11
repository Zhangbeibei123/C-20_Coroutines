#ifndef __LOOP_HANDLE_H__
#define __LOOP_HANDLE_H__

#include "dllist.h"
#include "loop_request.h"

#include <stdint.h>

enum : uint32_t
{
    HANDLE_TYPE_UNKNOWN,
    HANDLE_TYPE_TIMER,
    HANDLE_TYPE_ASYNC,
    HANDLE_TYPE_ASYNC_NEW,
    HANDLE_TYPE_NOTIFY,
    HANDLE_TYPE_WORKER,
};

enum : uint32_t
{
    HANDLE_FLAG_REF = 1,
    HANDLE_FLAG_ACTIVE = 1 << 1,
};

#define HANDLE_IS_REF(_handle) (((_handle)->flags) & HANDLE_FLAG_REF)

#define HANDLE_IS_ACTIVE(_handle) (((_handle)->flags) & HANDLE_FLAG_ACTIVE)

#define HANDLE_REF(_handle, _loop, _type)                       \
    do                                                          \
    {                                                           \
        assert(!HANDLE_IS_REF(_handle));                        \
        (_handle)->loop = _loop;                                \
        (_handle)->type = (_type);                              \
        (_handle)->flags |= HANDLE_FLAG_REF;                    \
        DLListTailAdd(&(_loop)->handleQueue, &(_handle)->node); \
    } while (0)

#define HANDLE_UN_REF(_handle)                \
    do                                        \
    {                                         \
        assert(HANDLE_IS_REF(_handle));       \
        DLListRemove(&(_handle)->node);       \
        (_handle)->flags &= ~HANDLE_FLAG_REF; \
    } while (0)

#define HANDLE_ACTIVE(_handle)                  \
    do                                          \
    {                                           \
        assert(!HANDLE_IS_ACTIVE(_handle));     \
        (_handle)->flags |= HANDLE_FLAG_ACTIVE; \
        (_handle)->loop->activeHandles++;       \
    } while (0)

#define HANDLE_UN_ACTIVE(_handle)                \
    do                                           \
    {                                            \
        assert(HANDLE_IS_ACTIVE(_handle));       \
        (_handle)->flags &= ~HANDLE_FLAG_ACTIVE; \
        (_handle)->loop->activeHandles--;        \
    } while (0)

#endif // __LOOP_HANDLE_H__
