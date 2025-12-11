#ifndef __CHANNEL_H__
#define __CHANNEL_H__

#include "channel_entity.h"

#include "co/co_coroutine.h"

class Channel : public std::enable_shared_from_this<Channel>
{
public:
    CHANNEL_API_EXPORT Channel(ChannelState state);
    CHANNEL_API_EXPORT virtual ~Channel();

public:
    CHANNEL_API_EXPORT Coroutine<std::list<std::shared_ptr<ReadMessage>>> getMessages();

    CHANNEL_API_EXPORT void writeBuffer(std::shared_ptr<WriteBuffer> buffer);

    CHANNEL_API_EXPORT void writeMessage(std::shared_ptr<ReadMessage> message);

    CHANNEL_API_EXPORT void writeBuffer(std::list<std::shared_ptr<WriteBuffer>> buffers);

    CHANNEL_API_EXPORT void writeMessage(std::list<std::shared_ptr<ReadMessage>> messages);

    CHANNEL_API_EXPORT void clearBuffers();

public:
    CHANNEL_API_EXPORT void addStateNotifyNode(DLList *node);

public:
    CHANNEL_API_EXPORT ChannelState state() const;

    CHANNEL_API_EXPORT void setState(ChannelState state);

protected:
    CHANNEL_API_EXPORT void addMessage(std::shared_ptr<ReadMessage> message);

    CHANNEL_API_EXPORT void addMessages(std::list<std::shared_ptr<ReadMessage>> messages);

    CHANNEL_API_EXPORT Coroutine<std::list<std::shared_ptr<ReadMessage>>> getWriteMessages();

    CHANNEL_API_EXPORT Coroutine<std::list<std::shared_ptr<WriteBuffer>>> getWriteBuffers();

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __CHANNEL_H__
