#include "FixMessageParser.h"
#include "FixMessageBuilder.h"
#include "Gateway.h"
#include "BrokerProfile.h"
#include "ExecutionEngine.h"
#include "BinaryLogger.h"

class ExecEventHandler
{
public:
    void notify(const EventBase& event) {
        if (event.getEventType() == EventType::SYMBOL_STATUS) {
            symEvent_ = static_cast<const SymbolStatusEvent&>(event);
        } else if (event.getEventType() == EventType::BROKER_STATUS) {
            brokerEvent_ = static_cast<const BrokerStatusEvent&>(event);
        } else if (event.getEventType() == EventType::ORDER_STATUS) {
            orderStatusEvent_ = static_cast<const OrderStatusEvent&>(event);
        }
    }
    const SymbolStatusEvent& getSymbolEvent() { return symEvent_; }
    const BrokerStatusEvent& getBrokerEvent() { return brokerEvent_; }
    const OrderStatusEvent& getOrderStatusEvent() { return orderStatusEvent_; }
private:
    SymbolStatusEvent symEvent_;
    BrokerStatusEvent brokerEvent_;
    OrderStatusEvent orderStatusEvent_;
};

int main() {
    auto tm = std::chrono::system_clock::time_point(std::chrono::nanoseconds(1796889330688378363));
    auto numBrokers = 1;
    ExecEventHandler handler;
    TradeSymbols symbols;
    auto aaplID = symbols.addSymbol("AAPL");
    BinaryLogger binaryLoger(LogConfig(), "system");
    ExecutionGateway exGateway(numBrokers,0);
    
    ExecutionEngine executionEngine(symbols.getNumSymbols(), numBrokers, 1024,  exGateway);
    auto brokerProfile = executionEngine.addBrokerProfile(0, 2, 4, 3);
    brokerProfile->setBalance(Price(100000));
    brokerProfile->registerForOrderManagerEvent(&handler);
    SingleOrderEvent so1(0, 0, 1, aaplID, OrderSide::BUY, tm, 2, Price(10000), OrderType::MARKET, TimeInForce::GOOD_TILL_DATE);
    auto orderID1 = brokerProfile->handleEvent(so1);

    if (orderID1 == 0)
        return 1;

    auto& brokerEvent = handler.getBrokerEvent();

    if (brokerEvent.getCurrentBalance() != Price(80000))
        return 1;

    auto& symbolEvent = handler.getSymbolEvent();

    if (symbolEvent.getSymbolID() != aaplID)
        return 1;

    auto& pendingShares = symbolEvent.getPendingShares();

    if (pendingShares[static_cast<int>(OrderSide::BUY)]!= 2)
        return 1;

    ExecutionReportMessage exMsg1;
    exMsg1.setClientOrderID(orderID1);
    exMsg1.setExecType(ExecType::TRADE);
    exMsg1.setOrderStatus(OrderStatus::PARTIALLY_FILLED);
    exMsg1.setSymbolID(aaplID);
    exMsg1.setSide(OrderSide::BUY);
    exMsg1.setVolume(2);
    exMsg1.setCumVolume(1);
    exMsg1.setRemainingVolume(1);
    exMsg1.setLastPrice(Price(10000));
    exMsg1.setLastQuantity(1);
    exMsg1.setAvgPrice(Price(10000));
    exMsg1.getBrokerOrderId() = {"BROKER_ID1\0"};
    exMsg1.getExecId() = {"EXEC_ID1\0"};

    ExecutionReportEvent execReport1(0, exMsg1);
    bool result = brokerProfile->handleEvent(execReport1);

    if (!result)
        return false;

    if (pendingShares[static_cast<int>(OrderSide::BUY)]!= 1)
        return 1;

    if (symbolEvent.getOwnShares() != 1)
        return 1;

    auto& orderStatus = handler.getOrderStatusEvent();
    
    if ((orderStatus.getExecOrderID() != orderID1) || (orderStatus.getVolume() != 2) || (orderStatus.getFilledVolume() != 1) || (orderStatus.getStatus() != static_cast<int>(OrderStatus::PARTIALLY_FILLED)))
        return  1;

    EditOrderEvent orderEdit(0, 0, 2, 1, Price(10000), 3);

    auto editOrderID = brokerProfile->handleEvent(orderEdit);

    if (!editOrderID)
        return 1;
    
    if (pendingShares[static_cast<int>(OrderSide::BUY)]!= 2)
        return 1;
    
    if (brokerEvent.getCurrentBalance() != Price(70000))
        return 1;

    ExecutionReportMessage exMsg2;
    exMsg2.setOriginalClientOrderID(orderID1);
    exMsg2.setClientOrderID(editOrderID);
    exMsg2.setExecType(ExecType::REPLACED);
    exMsg2.setOrderStatus(OrderStatus::PARTIALLY_FILLED);
    exMsg2.setSymbolID(aaplID);
    exMsg2.setSide(OrderSide::BUY);
    exMsg2.setVolume(3);
    exMsg2.setCumVolume(1);
    exMsg2.setRemainingVolume(2);
    exMsg2.setLastPrice(Price(10000));
    exMsg2.setLastQuantity(1);
    exMsg2.setAvgPrice(Price(10000));
    exMsg2.getBrokerOrderId() = {"BROKER_ID2\0"};
    exMsg2.getExecId() = {"EXEC_ID2\0"};

    ExecutionReportEvent execReport2(0, exMsg2);

    if (!brokerProfile->handleEvent(execReport2))
        return 1;
    
    if ((orderStatus.getExecOrderID() != editOrderID) || (orderStatus.getVolume() != 3) || (orderStatus.getFilledVolume() != 1) || (orderStatus.getStatus() != static_cast<int>(OrderStatus::PARTIALLY_FILLED)))
        return  1;

    ExecutionReportMessage exMsg3;
    exMsg3.setClientOrderID(editOrderID);
    exMsg3.setExecType(ExecType::TRADE);
    exMsg3.setOrderStatus(OrderStatus::FILLED);
    exMsg3.setSymbolID(aaplID);
    exMsg3.setSide(OrderSide::BUY);
    exMsg3.setVolume(3);
    exMsg3.setCumVolume(3);
    exMsg3.setRemainingVolume(0);
    exMsg3.setLastPrice(Price(10000));
    exMsg3.setLastQuantity(2);
    exMsg3.setAvgPrice(Price(10000));
    exMsg3.getBrokerOrderId() = {"BROKER_ID2\0"};
    exMsg3.getExecId() = {"EXEC_ID3\0"};

    ExecutionReportEvent execReport3(0, exMsg3);

    if (!brokerProfile->handleEvent(execReport3))
        return 1;

    if ((orderStatus.getExecOrderID() != editOrderID) || (orderStatus.getVolume() != 3) || (orderStatus.getFilledVolume() != 3) || (orderStatus.getStatus() != static_cast<int>(OrderStatus::FILLED)))
        return  1;

    if ((symbolEvent.getOwnShares() != 3) || (symbolEvent.getAvgBuyPrice() != Price(10000)))
        return 1;

    if (pendingShares[static_cast<int>(OrderSide::BUY)]!= 0)
        return 1;

    return 0;
}