#ifndef __NETWORKDISPATCHER_H__
#define __NETWORKDISPATCHER_H__

#include "DispatcherEntity.h"

#include "co/co_coroutine.h"

#include "utils/ini_utils.h"
#include "protocol/wd20/wd20_protocol_config.h"
#include "protocol/wd20/wd20_protocol.h"

#include <stdint.h>

#include <functional>
#include <unordered_map>
#include <vector>
#include <map>

class DISPATCHER_API_EXPORT NetworkDispatcher
{

public:
    static NetworkDispatcher *getInstance();

public:
    NetworkDispatcher();
    ~NetworkDispatcher();

    Coroutine<void> init();

    Coroutine<void> run();

    Coroutine<void> stop();

    uint16_t id() const;

    const std::string &zm() const;

    const std::string &name() const;

    const std::string &jcglName() const;

    const std::unordered_map<uint16_t, std::shared_ptr<WD20Protocol>> &getWD20Protocols() const;

    std::shared_ptr<WD20Protocol> getWD20ProtocolsByType(uint16_t type) const;

public:
    void registerTcpChannelConnectHandler(uint16_t type, TcpChannelHandler *handler);
    void registerUnhandleTcpChannelConnectHandler(TcpChannelHandler *handler);

    void registerTcpChannelDisconnectHandler(uint16_t type, TcpChannelHandler *handler);
    void registerUnhandleTcpChannelDisconnectHandler(TcpChannelHandler *handler);

    void registerHLHTDataHandler(uint8_t dataType, HLHTMessageHandler *handler);
    void registerHLHTDataHandler(uint8_t dataType, uint8_t dataSubType, HLHTMessageHandler *handler);
    void registerUnhandleHLHTDataHandler(HLHTMessageHandler *handler);

    void registerHLHTCmdHandler(uint8_t dataType, HLHTMessageHandler *handler);
    void registerHLHTCmdHandler(uint8_t dataType, uint8_t dataSubType, HLHTMessageHandler *handler);
    void registerUnhandleHLHTCmdHandler(HLHTMessageHandler *handler);

    void registerHLHTInnerDataHandler(uint8_t dataType, HLHTInnerMessageHandler *handler);
    void registerHLHTInnerDataHandler(uint8_t dataType, uint8_t dataSubType, HLHTInnerMessageHandler *handler);
    void registerUnhandleHLHTInnerDataHandler(HLHTInnerMessageHandler *handler);

    void registerHLHTInnerCmdHandler(uint8_t dataType, HLHTInnerMessageHandler *handler);
    void registerHLHTInnerCmdHandler(uint8_t dataType, uint8_t dataSubType, HLHTInnerMessageHandler *handler);
    void registerUnhandleHLHTInnerCmdHandler(HLHTInnerMessageHandler *handler);

    void registerProtocolInnerDataHandler(uint16_t type, uint32_t code, InnerMessageHandler *handler);
    void registerInnerDataHandler(uint32_t code, InnerMessageHandler *handler);
    void registerProtocolUnhandleInnerDataHandler(uint16_t type, InnerMessageHandler *handler);
    void registerUnhandleInnerDataHandler(InnerMessageHandler *handler);

    void registerProtocolInnerCmdHandler(uint16_t type, uint32_t code, InnerMessageHandler *handler);
    void registerInnerCmdHandler(uint32_t code, InnerMessageHandler *handler);
    void registerProtocolUnhandleInnerCmdHandler(uint16_t type, InnerMessageHandler *handler);
    void registerUnhandleInnerCmdHandler(InnerMessageHandler *handler);

    void registerProtocolMsgStreamHandler(uint16_t type, uint32_t code, MsgStreamHandler *handler);
    void registerMsgStreamHandler(uint32_t code, MsgStreamHandler *handler);
    void registerProtocolUnhandleMsgStreamHandler(uint16_t type, MsgStreamHandler *handler);
    void registerUnhandleMsgStreamHandler(MsgStreamHandler *handler);

private:
    void initNetworkConfig(std::string path);

private:
    Coroutine<void> handleConnectSocket(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleDisconnectSocket(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleHLHTData(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleHLHTCmd(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleHLHTInnerData(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleHLHTInnerCmd(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleWDData(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleWDCmd(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> handleWDMsgStream(std::shared_ptr<WD20Protocol> protocol);

    Coroutine<void> dispatcherHLHTInnerData(std::shared_ptr<WD20Protocol> protocol, std::shared_ptr<ReadMessage> message);

    Coroutine<void> dispatcherHLHTInnerCmd(std::shared_ptr<WD20Protocol> protocol, std::shared_ptr<ReadMessage> message);

private:
    std::vector<WD20ProtocolConfig> readWD20ProtocolConfigs(IniUtils &ini);

public:
    void setCtlLogTimeFlag(bool value);

    const bool getCtlLogTimeFlag();

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __NETWORKDISPATCHER_H__
