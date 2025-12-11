#ifndef __CASEDISPATCHER_H__
#define __CASEDISPATCHER_H__

#include "CaseDispatcherEntity.h"

#include "co/co_coroutine.h"

#include "utils/ini_utils.h"

#include "protocol/case/case_protocol_config.h"
#include "protocol/case/case_protocol.h"

#include <stdint.h>

#include <functional>
#include <unordered_map>
#include <vector>
#include <map>

class CASE_DISPATCHER_API_EXPORT CaseDispatcher
{

public:
    static CaseDispatcher *getInstance();

public:
    CaseDispatcher();
    ~CaseDispatcher();

    Coroutine<void> init();

    Coroutine<void> run();

    Coroutine<void> stop();

    std::shared_ptr<CaseProtocol> getCaseProtocol(uint16_t code = 1) const;

public:
    void registerTcpChannelConnectHandler(CaseTcpChannelHandler *handler);

    void registerTcpChannelDisconnectHandler(CaseTcpChannelHandler *handler);

    void registerCaseMessageHandler(CaseMessageHandler *handler);

private:
    void initCaseConfig(std::string path);

private:
    Coroutine<void> handleConnectSocket(std::shared_ptr<CaseProtocol> protocol);

    Coroutine<void> handleDisconnectSocket(std::shared_ptr<CaseProtocol> protocol);

    Coroutine<void> handleCaseMessages(std::shared_ptr<CaseProtocol> protocol);

private:
    std::vector<CaseProtocolConfig> readCaseProtocolConfigs(IniUtils &ini);

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __CASEDISPATCHER_H__
