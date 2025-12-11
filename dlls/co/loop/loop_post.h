#ifndef __LOOP_POST_H__
#define __LOOP_POST_H__

#include "macro.h"
#include "dllist.h"

#ifdef _LOOP_API_EXPORT
#define LOOP_API_EXPORT API_EXPORT
#else
#define LOOP_API_EXPORT
#endif

struct Loop;

struct LoopPost
{
    DLList node;

    void *data;
    Loop *loop;

    void (*done)(LoopPost *);
};

LOOP_API_EXPORT int loopPostInit(LoopPost *post, Loop *loop, void (*done)(LoopPost *));

LOOP_API_EXPORT int loopPostClose(LoopPost *post);

LOOP_API_EXPORT int loopPostSend(LoopPost *post);

#endif // __LOOP_POST_H__
