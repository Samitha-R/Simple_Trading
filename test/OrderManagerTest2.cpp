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

int main()
{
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

    if (pendingShares[static_cast<int>(OrderSide::BUY)] != 2)
        return 1;

    ExecutionReportMessage exMsg1;
    exMsg1.setClientOrderID(orderID1);
    exMsg1.setExecType(ExecType::NEW);
    exMsg1.setOrderStatus(OrderStatus::NEW);
    exMsg1.setSymbolID(aaplID);
    exMsg1.setSide(OrderSide::BUY);
    exMsg1.setVolume(2);
    exMsg1.setCumVolume(0);
    exMsg1.setRemainingVolume(2);
    exMsg1.setLastQuantity(0);
    exMsg1.setAvgPrice(Price(0));
    exMsg1.getBrokerOrderId() = {"BROKER_ID1\0"};
    exMsg1.getExecId() = {"EXEC_ID1\0"};

    ExecutionReportEvent execReport1(0, exMsg1);

    if (!brokerProfile->handleEvent(execReport1))
        return false;

    auto& orderStatus = handler.getOrderStatusEvent();
    
    if ((orderStatus.getExecOrderID() != orderID1) || (orderStatus.getVolume() != 2) || (orderStatus.getFilledVolume() != 0) || (orderStatus.getStatus() != static_cast<int>(OrderStatus::NEW)))
        return  1;

    CancelOrderEvent cancelOrder(0, 0, 1, orderID1);
    auto cancelOrderID = brokerProfile->handleEvent(cancelOrder);

    if (!cancelOrderID)
        return false;

    auto& pendingCancellation = symbolEvent.getPendingCancellations();

    if (pendingCancellation[static_cast<int>(OrderSide::BUY)]!= 2)
        return 1;

    ExecutionReportMessage exMsg2;
    exMsg2.setClientOrderID(cancelOrderID);
    exMsg2.setOriginalClientOrderID(orderID1);
    exMsg2.setExecType(ExecType::CANCELED);
    exMsg2.setOrderStatus(OrderStatus::CANCELED);
    exMsg2.setSymbolID(aaplID);
    exMsg2.setSide(OrderSide::BUY);;
    exMsg2.setCumVolume(0);
    exMsg2.setRemainingVolume(0);
    exMsg2.setAvgPrice(Price(0));
    exMsg2.getBrokerOrderId() = {"BROKER_ID1\0"};
    exMsg2.getExecId() = {"EXEC_ID2\0"};

    ExecutionReportEvent execReport2(0, exMsg2);

    if (!brokerProfile->handleEvent(execReport2))
        return 1;

    if ((orderStatus.getExecOrderID() != orderID1) || (orderStatus.getVolume() != 2) || (orderStatus.getFilledVolume() != 0) || (orderStatus.getStatus() != static_cast<int>(OrderStatus::CANCELED)))
        return  1;
    
    if (pendingCancellation[static_cast<int>(OrderSide::BUY)] != 0)
        return 1;
    
    if (pendingShares[static_cast<int>(OrderSide::BUY)] != 0)
        return 1;

    if (brokerEvent.getCurrentBalance() != Price(100000))
        return 1;
        
    return 0;
}