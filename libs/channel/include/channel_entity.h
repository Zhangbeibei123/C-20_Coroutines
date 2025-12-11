#ifndef __CHANNEL_ENTITY_H__
#define __CHANNEL_ENTITY_H__

#include "channel_define.h"
#include "dllist.h"

#include <stdint.h>

#include <list>
#include <memory>

class Channel;

struct ChannelStateNotify
{
    DLList node;
    void (*callback)(void *data, ChannelState state);
    void *data;
};

struct WriteBuffer
{
    char *data;
    uint32_t size;
    std::shared_ptr<char[]> buffer;
};

struct ReadMessage
{
    char *data;
    uint32_t size;
    std::weak_ptr<Channel> channel;
    std::shared_ptr<char[]> buffer;
};

struct UnpackParams
{
    uint32_t bufLen;
    uint32_t head;
    uint32_t index;
    uint32_t offset;
    uint32_t tail;

    std::list<std::shared_ptr<ReadMessage>> messages;
    std::weak_ptr<Channel> channel;
    std::shared_ptr<char[]> buffer;
};

#endif // __CHANNEL_ENTITY_H__
