#include "loop_post.h"
#include "loop.h"

int loopPostInit(LoopPost *post, Loop *loop, void (*done)(LoopPost *))
{
    memset(post, 0, sizeof(*post));

    post->loop = loop;
    post->done = done;

    return 0;
}

int loopPostClose(LoopPost *post)
{
    if (DL_LIST_IN(&post->node))
    {
        DLListRemove(&post->node);
    }

    return 0;
}

int loopPostSend(LoopPost *post)
{
    if (DL_LIST_IN(&post->node))
    {
        return EBUSY;
    }

    // add
    DLListTailAdd(&post->loop->pq, &post->node);

    // notify
    loopNotifySend(&post->loop->pqNotify);

    return 0;
}
