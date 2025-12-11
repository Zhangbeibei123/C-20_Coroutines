#ifndef __UDP_CHANNEL_H__
#define __UDP_CHANNEL_H__

#include "../channel.h"

#include "co/co_coroutine.h"
#include "co/co_worker.h"
#include "co/co_sleep.h"
#include "co/notify/co_notify.h"
#include "co/udp/co_udp_client.h"
#include "defer.h"

#include <string>
#include <list>
#include <memory>
#include <map>

#pragma warning(push)
#pragma warning(disable : 4200)

struct UdpChannelBuffer
{
    char ip[24];
    uint16_t port;
    char data[];
};

#pragma warning(pop)

class UdpChannel : public Channel
{
public:
    CHANNEL_API_EXPORT UdpChannel(std::string ip, uint16_t port, uint32_t maxLen, int32_t heartTime);
    CHANNEL_API_EXPORT ~UdpChannel();

public:
    CHANNEL_API_EXPORT bool bind();

    CHANNEL_API_EXPORT bool close();

    CHANNEL_API_EXPORT Coroutine<void> read();

    CHANNEL_API_EXPORT Coroutine<void> write();

    CHANNEL_API_EXPORT Coroutine<void> heart();

public:
    CHANNEL_API_EXPORT void heartNotify();

    CHANNEL_API_EXPORT void clear();

public:
    CHANNEL_API_EXPORT int32_t heartTimeout() const;

    CHANNEL_API_EXPORT void setHeartTimeout(const int32_t &heartTimeout);

    CHANNEL_API_EXPORT std::string ip() const;

    CHANNEL_API_EXPORT uint16_t port() const;

private:
    Coroutine<void> writeBuffers();

    Coroutine<void> writeMessages();


private:
    struct Impl;
    Impl *m_impl;
};

#endif // __UDP_CHANNEL_H__
