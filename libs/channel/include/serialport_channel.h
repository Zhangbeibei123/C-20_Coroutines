#ifndef __SERIALPORT_CHANNEL_H__
#define __SERIALPORT_CHANNEL_H__

#include "../channel.h"

#include "co/co_coroutine.h"
#include "co/co_worker.h"
#include "co/co_sleep.h"
#include "co/notify/co_notify.h"
#include "co/serialport/co_serialport.h"
#include "defer.h"

#include <string>
#include <list>
#include <memory>
#include <map>

#if __has_include(<format>)
#include <format>
#else
#include "format.h"
#endif

class ChannelUnpack;

class SerialPortChannel : public Channel
{
public:
    CHANNEL_API_EXPORT SerialPortChannel(std::string comm, uint32_t baudRate, uint8_t dataBit, uint8_t stopBit, uint8_t parity, int32_t heartTimeout, std::shared_ptr<ChannelUnpack> unpack);
    CHANNEL_API_EXPORT ~SerialPortChannel();

public:
    CHANNEL_API_EXPORT bool open();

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

    CHANNEL_API_EXPORT std::string comm() const;

private:
    Coroutine<void> writeBuffers();

    Coroutine<void> writeMessages();


private:
    bool unpack(UnpackParams *params);

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __SERIALPORT_CHANNEL_H__
