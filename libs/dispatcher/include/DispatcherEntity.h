#ifndef __DISPATCHERENTITY_H__
#define __DISPATCHERENTITY_H__

#include "DispatcherDefine.h"

#include "dllist.h"
#include "co/co_coroutine.h"
#include "protocol/wd20/wd20_protocol.h"
#include "protocol/wd20/wd20_protocol_stream.h"

#include <vector>
#include <string>
#include <functional>
#include <memory>

struct TcpChannelHandler
{
    DLList node;
    std::function<Coroutine<void>(std::shared_ptr<WD20Protocol>, std::shared_ptr<TcpChannel>)> handler;
};

struct HLHTMessageHandler
{
    DLList node;
    std::function<Coroutine<void>(std::shared_ptr<WD20Protocol>, std::shared_ptr<ReadMessage>)> handler;
};

struct HLHTInnerMessageHandler
{
    DLList node;
    std::function<Coroutine<void>(std::shared_ptr<WD20Protocol>, std::shared_ptr<ReadMessage>, std::shared_ptr<char[]>)> handler;
};

struct InnerMessageHandler
{
    DLList node;
    std::function<Coroutine<void>(std::shared_ptr<WD20Protocol>, std::shared_ptr<ReadMessage>)> handler;
};

struct MsgStreamHandler
{
    DLList node;
    std::function<Coroutine<void>(std::shared_ptr<WD20Protocol>, std::shared_ptr<ReadMessage>, std::shared_ptr<WD20MsgDOStream>)> handler;
};

#endif // __DISPATCHERENTITY_H__
