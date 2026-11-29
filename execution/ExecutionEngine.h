#ifndef EXECUTION_ENGINE_H
#define EXECUTION_ENGINE_H

#include <vector>
#include <thread>
#include "Events.h"
#include "CommonUtils.h"
#include "MWSRNoOverWriteSlotRingBuffer.h"
#include "ExecutionEvents.h"
#include "BrokerProfile.h"
#include "SymbolState.h"
#include "Gateway.h"

using ComEventType = std::variant<SingleOrderEvent, CancelOrderEvent, EditOrderEvent, ExecutionReportEvent, OrderCancelRejectEvent>;

class ExecutionEngine
{
public:
    ExecutionEngine(std::size_t numSymbols, std::size_t numBrokers, std::size_t eventQueueSize, ExecutionGateway& executionGateway);
    BrokerProfile* addBrokerProfile(BrokerID id, std::size_t orderEntrySlots, std::size_t maxOrders, std::size_t maxOrdersPerSec);
    bool start();
    void stop();
    void notify(const EventBase& event);
    void registerForOrderManagerEvent(Subscriber subscriber);
private:
    void exec();
public:
    std::atomic<bool> running_ = false;
    std::vector<std::unique_ptr<BrokerProfile>> brokerProfiles_;
    std::vector<SymbolState> symbolStates_;
    MWSRNoOverWriteSlotRingBuffer<ComEventType> eventQueue_;
    ExecutionGateway& executionGateway_;
    std::jthread eventProcessingThread_;
};

#endif