#ifndef __LOOP_CO_H__
#define __LOOP_CO_H__

#include "macro.h"
#include "dllist.h"

#include <coroutine>
#include <source_location>

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

enum : uint8_t
{
    LOOP_CO_CHILD_TYPE_UNKNOWN,
    LOOP_CO_CHILD_TYPE_HANDLE,
    LOOP_CO_CHILD_TYPE_WORKER,
    LOOP_CO_CHILD_TYPE_TIMER,
    LOOP_CO_CHILD_TYPE_IO,
    LOOP_CO_CHILD_TYPE_NOTIFY,
};

struct Loop;

struct LoopCo
{
    DLList node;

    Loop *loop;
    uint32_t ref_count;

    uint8_t terminate;
    uint8_t childType;
    void *childAddress;

    std::coroutine_handle<> handle;
    std::coroutine_handle<> parent_handle;

    uint64_t timeUs;
    std::source_location location;
};

LOOP_API_EXPORT void loopCoInit(LoopCo *co, Loop *loop, std::coroutine_handle<> handle, const std::source_location &location);

LOOP_API_EXPORT void loopCoClose(LoopCo *co);

LOOP_API_EXPORT void loopCoRef(LoopCo *co);

LOOP_API_EXPORT void loopCoUnref(LoopCo *co);

LOOP_API_EXPORT void loopCoCancel(LoopCo *co);

LOOP_API_EXPORT void loopCoTerminate(LoopCo *co);

#endif // __LOOP_CO_H__
