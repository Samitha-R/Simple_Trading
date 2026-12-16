#ifndef BROKER_PROFILE_H
#define BROKER_PROFILE_H

#include <vector>
#include <chrono>
#include "FastRingBuffer.h"
#include "ExecutionEvents.h"
#include "OrderManager.h"
#include "Gateway.h"

class BrokerProfile
{
    friend std::ostream& operator<<(std::ostream &os, const BrokerProfile& bp);
public:
    BrokerProfile(BrokerID id, std::size_t orderEntrySlots, std::size_t maxOrders, std::size_t maxOrdersPerSec, std::vector<SymbolState> &symbolStates_, ExecutionGateway& executionGateway);
    void creditBalance(const Price& amount);
    bool debitBalance(const Price& amount);
    void setBalance(const Price& amount);
    Price getBalance() const;
    void setMaxOrderSize(unsigned int maxSize);
    void setMinOrderSize(unsigned int minSize);
    void setMaxPriceDeviation(double deviation);
    BrokerID getID() const { return id_; }
    Volume getMaxOrderSize() const;
    Volume getMinOrderSize() const;
    void registerForOrderManagerEvent(Subscriber subscriber);
    Price calculateCommission(Price sharePrice, int numShares, OrderSide side);
    Price calculateCost(Price sharePrice, int numShares, OrderSide side);
    std::size_t handleEvent(const SingleOrderEvent& order);
    bool handleEvent(const ExecutionReportEvent& event);
    bool handleEvent(const OrderCancelRejectEvent& event);
    std::size_t handleEvent(const CancelOrderEvent& event);
    std::size_t handleEvent(const EditOrderEvent& event);
private:
    bool isOrderRateWithinLimit();
    template<typename T> void notifyOrderManagerEventListners(const T& event);
private:
    BrokerID id_;
    Price currentBalance_ = 0;  
    Volume maxOrdersPerSec_ = 1000;
    Volume maxOrderSize_ = 10000;
    Volume minOrderSize_ = 1;
    double maxPriceDeviation_ = 0.05; // 5% price deviation
    OrderManager orderManager_;
    std::vector<Subscriber> orderManagerEventListeners_;
    FastRingBuffer<std::chrono::steady_clock::time_point> orderTimestamps_;
    ExecutionGateway& executionGateway_;
};

template<typename T> void BrokerProfile::notifyOrderManagerEventListners(const T& event)
{
    for (auto& subscriber : orderManagerEventListeners_) {
        subscriber.notify(event);
    }
}

std::ostream& operator<<(std::ostream &os, const BrokerProfile& bp);
#endif