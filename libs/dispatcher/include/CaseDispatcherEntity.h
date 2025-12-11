#ifndef __CASEDISPATCHERENTITY_H__
#define __CASEDISPATCHERENTITY_H__

#include "CaseDispatcherDefine.h"

#include "dllist.h"
#include "co/co_coroutine.h"
#include "protocol/case/case_protocol.h"

#include <vector>
#include <string>
#include <functional>
#include <memory>

struct CaseTcpChannelHandler
{
    DLList node;
    std::function<Coroutine<void>(std::shared_ptr<CaseProtocol>, std::shared_ptr<TcpChannel>)> handler;
};

struct CaseMessageHandler
{
    DLList node;
    std::function<Coroutine<void>(std::shared_ptr<CaseProtocol>, std::shared_ptr<CaseMessage>)> handler;
};



#endif // __CASEDISPATCHERENTITY_H__
