#pragma once

#include "../channel.h"

#include "co/co_coroutine.h"
#include "co/co_worker.h"
#include "co/co_sleep.h"
#include "co/notify/co_notify.h"
#include "co/usb_can/co_usb_can.h"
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

class UsbCanChannel : public Channel
{
public:
	CHANNEL_API_EXPORT UsbCanChannel(uint32_t DevType, uint32_t DevIndex, uint32_t CANIndex, uint32_t baudRate, int32_t heartTimeout, std::shared_ptr<ChannelUnpack> unpack);
	CHANNEL_API_EXPORT ~UsbCanChannel();

public:
	CHANNEL_API_EXPORT bool open();

	CHANNEL_API_EXPORT bool close();

	CHANNEL_API_EXPORT Coroutine<void> read();

	CHANNEL_API_EXPORT Coroutine<void> write();

	CHANNEL_API_EXPORT Coroutine<void> heart();

public:
	CHANNEL_API_EXPORT void heartNotify();

public:
	CHANNEL_API_EXPORT int32_t heartTimeout() const;

	CHANNEL_API_EXPORT void setHeartTimeout(const int32_t& heartTimeout);

	CHANNEL_API_EXPORT uint32_t deviceType() const;
private:
	Coroutine<void> writeBuffers();

	Coroutine<void> writeMessages();

private:
	void clear();
private:
	//根据波特率获取ucTiming1，ucTiming2
	void ZhuanHuanBpos(int iPortBps, UCHAR& ucTiming1, UCHAR& ucTiming2);
	void SetInitCfg(UCHAR ucTiming0, UCHAR ucTiming1);

private:
	bool unpack(UnpackParams* params);

private:
	struct Impl;
	Impl* m_impl;
	;
};
