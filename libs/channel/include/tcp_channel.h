#ifndef __TCP_CHANNEL_H__
#define __TCP_CHANNEL_H__

#include "../channel.h"

#include "co/co_coroutine.h"
#include "co/co_worker.h"
#include "co/co_sleep.h"
#include "co/notify/co_notify.h"
#include "co/tcp/co_tcp_client.h"
#include "co/tcp/co_tcp_server.h"
#include "defer.h"

#include <string>
#include <list>
#include <memory>
#include <map>

class ChannelUnpack;

class TcpChannel : public Channel
{
public:
    CHANNEL_API_EXPORT TcpChannel(std::string ip, uint16_t port, int32_t heartTimeout, int32_t readTimeout, int32_t writeTimeout, std::shared_ptr<ChannelUnpack> unpack);

    CHANNEL_API_EXPORT TcpChannel(SOCKET sock, std::string ip, uint16_t port, int32_t heartTimeout, int32_t readTimeout, int32_t writeTimeout, std::shared_ptr<ChannelUnpack> unpack);

    CHANNEL_API_EXPORT ~TcpChannel();

public:
    CHANNEL_API_EXPORT Coroutine<bool> connect(int32_t timeout);

    CHANNEL_API_EXPORT Coroutine<bool> connect(const char *ip, uint16_t port, int32_t timeout);

    CHANNEL_API_EXPORT Coroutine<bool> disconnect(int32_t timeout);

    CHANNEL_API_EXPORT Coroutine<void> read();

    CHANNEL_API_EXPORT Coroutine<void> write();

    CHANNEL_API_EXPORT Coroutine<void> heart();

public:
    CHANNEL_API_EXPORT void heartNotify();

    CHANNEL_API_EXPORT void clear();

public:
    CHANNEL_API_EXPORT int32_t heartTimeout() const;

    CHANNEL_API_EXPORT void setHeartTimeout(const int32_t &heartTimeout);

    CHANNEL_API_EXPORT int32_t readTimeout() const;

    CHANNEL_API_EXPORT void setReadTimeout(const int32_t &readTimeout);

    CHANNEL_API_EXPORT int32_t writeTimeout() const;

    CHANNEL_API_EXPORT void setWriteTimeout(const int32_t &writeTimeout);

    CHANNEL_API_EXPORT const std::string &ip() const;

    CHANNEL_API_EXPORT uint8_t lastIp() const;

    CHANNEL_API_EXPORT uint16_t port() const;

    CHANNEL_API_EXPORT time_t connectTime() const;

    CHANNEL_API_EXPORT time_t disconnectTime() const;

public:
    CHANNEL_API_EXPORT Coroutine<bool> sendMessage(std::shared_ptr<ReadMessage> message);

    CHANNEL_API_EXPORT Coroutine<bool> sendMessage(std::vector<std::shared_ptr<ReadMessage>> &messages);

    CHANNEL_API_EXPORT Coroutine<bool> sendMessage(std::list<std::shared_ptr<ReadMessage>> &messages);

    CHANNEL_API_EXPORT Coroutine<bool> sendBuffer(std::shared_ptr<WriteBuffer> buffer);

    CHANNEL_API_EXPORT Coroutine<bool> sendBuffer(std::vector<std::shared_ptr<WriteBuffer>> &buffers);

    CHANNEL_API_EXPORT Coroutine<bool> sendBuffer(std::list<std::shared_ptr<WriteBuffer>> &buffers);

private:
    Coroutine<void> writeBuffers();

    Coroutine<void> writeMessages();

private:
    bool unpack(UnpackParams *params);

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __TCP_CHANNEL_H__
