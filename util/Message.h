#ifndef MESSAGE_H
#define MESSAGE_H

#include <vector>
#include <cstring>
#include <ostream>
#include <chrono>
#include "TypeDef.h"
                            
class OutMessage;

class MsgBase
{
public:
    MsgBase() = default;
    MsgBase(MessageType type) : type_(type) {}
    MsgBase(MessageType type, MessageProtocol protocol) : type_(type), protocol_(protocol) {}
    bool operator==(const MsgBase& other) const;
public:
    MessageType getMessageType() const { return type_; }
    MessageProtocol getProtocol() const { return protocol_; }
    void setProtocol(MessageProtocol protocol) { protocol_ = protocol; }
protected:
    MessageType type_ = MessageType::UNDEFINED;
    MessageProtocol protocol_ = MessageProtocol::UNKNOWN;
};

class MessageHeader : public MsgBase
{
public:
    MessageHeader() : MsgBase(MessageType::HEADER) { senderCompID_[0] = '\0'; targetCompID_[0] = '\0';}
    void reset();
    bool operator==(const MessageHeader& other) const;
public:
    void setTimeStamp(TimeStamp time) { timestamp_ = time; }
    TimeStamp getTimeStamp() const { return timestamp_; }
    void setMessageSeqNum(std::size_t msgSeqNum) {  msgSeqNum_ =  msgSeqNum; }
    std::size_t getMessageSeqNum() const { return msgSeqNum_; }
    const std::array<char, 30>& getSenderCompID() const { return senderCompID_; }
    std::array<char, 30>& getSenderCompID()  { return senderCompID_; }
    const std::array<char, 30>& getTargetCompID()  const { return targetCompID_; }
    std::array<char, 30>& getTargetCompID()  { return targetCompID_; }
    void setTotalMsgSize(std::size_t size) { totalMsgSize_ = size; }
    std::size_t getTotalMsgSize() const { return totalMsgSize_;}
    void setBodyType(MessageType type) { bodyType_ = type; }
    MessageType getBodyType() const { return bodyType_; }
private:
    std::size_t msgSeqNum_ = 0;
    std::array<char, 30> senderCompID_;
    std::array<char, 30> targetCompID_;
    TimeStamp timestamp_ = 0;
    std::size_t totalMsgSize_ = 0;
    MessageType bodyType_ = MessageType::UNDEFINED;
};

class MarketUpdate
{
public:
    MarketUpdate(SymbolID id, UpdateAction updateAction, EntryType entryType, TimeStamp time, Price price, Volume volume, int position);
    MarketUpdate() = default;
    bool operator==(const MarketUpdate& other) const = default;
    void setSymbolID(SymbolID id) { id_ = id; }
    SymbolID getSymbolID() const { return id_; }
    void setUpdateSeqNum(std::size_t updateSeq) { updateSeqNum_ = updateSeq;}
    std::size_t getUpdateSeqNum() const { return updateSeqNum_;}
    void setUpdateAction(UpdateAction action)  { updateAction_ = action; }
    UpdateAction getUpdateAction() const { return updateAction_; }
    void setEntryType(EntryType entryType) { entryType_ = entryType;}
    EntryType getEntryType() const { return entryType_; }
    void setTimestamp(TimeStamp time) { time_ = time; }
    TimeStamp getTimeStamp() const { return time_; }
    void setPrice(Price price) { price_ = price; }
    Price getPrice() const { return price_; }
    void setVolume(Volume volume) {volume_ = volume; }
    Volume getVolume() const { return volume_; }
    void setPosition(int position) { position_ = position; }
    int getPosition() const { return position_;}
    void setRptSeq(std::size_t rptSeq) { rptSeq_ = rptSeq; }
    RptSeqType getRptSeq() const { return rptSeq_; }
    
private:
    SymbolID id_ = NoSymbolID;
    std::size_t updateSeqNum_ = 0;
    UpdateAction updateAction_ = UpdateAction::UNKNOWN;
    EntryType entryType_ = EntryType::UNKNOWN;
    TimeStamp time_ = 0;
    Price price_ = 0;
    Volume volume_ = 0;
    int position_  = -1;
    RptSeqType rptSeq_ = 0;
};

using SymbolMarketData = std::vector<MarketUpdate>;

class MarketDataMessage : public MsgBase
{
    friend std::ostream& operator<<(std::ostream& os, const MarketDataMessage& marketData);
public:
    MarketDataMessage(std::size_t numSymbols, const std::vector<SymbolID> &interestedSymbols);  
    bool operator==(const MarketDataMessage& other) const = default;
    const SymbolMarketData& getFixMarketData(SymbolID id) const { return fixMarketData_[id]; }
    SymbolMarketData& getFixMarketData(SymbolID id) { return fixMarketData_[id]; }
    void addMarketData(const MarketUpdate& data) { fixMarketData_[data.getSymbolID()].push_back(data); }
    void reset();
    void setReqID(std::size_t reqID) { reqID_ = reqID; }
    std::size_t getReqID() const { return reqID_; }
    std::size_t numSymbols() const { return  fixMarketData_.size(); }
private:
    std::size_t reqID_ = 0;
    std::vector<SymbolMarketData> fixMarketData_;
    
};

class LogonMessage : public MsgBase
{
public:
    void reset();
    LogonMessage() : MsgBase(MessageType::LOGON) {}
    bool operator==(const LogonMessage& other) const = default;
    void setResetSeqNumFlag(ResetSeqNumFlag flag) { resetSeqNumFlag_ = flag; }
    ResetSeqNumFlag getResetSeqNumFlag() const { return resetSeqNumFlag_; }
    void setHeartBeatInterval(TimeStamp interval) { heartBtSecond_ = interval; }
    TimeStamp getHeartBeatInterval() const { return heartBtSecond_; }
    void setNextExpectedSeqNum(int seqNum) { nextExpectedSeqNum_ = seqNum; }
    int getNextExpectedSeqNum() const { return nextExpectedSeqNum_; }
    void setEncryptMethod(int encryptMethod) {encryptMethod_ = encryptMethod; }
    int getEncryptMethod() const { return encryptMethod_; }
    void setUserName(std::string_view userName) { userName_ = userName; }
    void setPassWord(std::string_view passWord) { passWord_ = passWord; }
    std::string_view getUserName() const { return userName_; }
    std::string_view getPassWord() const { return passWord_; }
private:
    ResetSeqNumFlag resetSeqNumFlag_ = ResetSeqNumFlag::UNKNOWN;
    TimeStamp heartBtSecond_ = 0;
    int nextExpectedSeqNum_ = 0;
    int encryptMethod_ = 0;
    std::string_view userName_;
    std::string_view passWord_;
};

class LogoutMessage : public MsgBase
{
public:
    LogoutMessage() : MsgBase(MessageType::LOGOUT) { reason_[0] = '\0';}
    bool operator==(const LogoutMessage& other) const;
public:
    void reset() { reason_[0] = '\0';}
    std::array<char,50>& getReason() { return reason_; }
    const std::array<char,50>& getReason() const { return reason_; }
private:
    std::array<char,50> reason_;
};

class HeartBeatMessage : public MsgBase
{
public:
    void reset() { testID_[0] = '\0'; }
    HeartBeatMessage() : MsgBase(MessageType::HEART_BEAT) { testID_[0] = '\0';}
    bool operator==(const HeartBeatMessage& other) const;
    std::array<char,50>& getTestID() { return testID_; }
    const std::array<char,50>& getTestID() const { return testID_; }
    std::size_t getTestIdLength() const { return strlen(testID_.data()); }
private:
    std::array<char,50> testID_;
};

class MarketDataRequestMessage : public MsgBase
{
public:
    MarketDataRequestMessage(std::size_t numSymbols = 5, std::size_t numEntryTypes = 3) : MsgBase(MessageType::MARKET_DATA_REQUEST) {
        symbols_.reserve(numSymbols);
        entryTypes_.reserve(numEntryTypes);
    }
    void reset();
    void addSymbol(SymbolID id) { symbols_.push_back(id); }
    void addEntryType(EntryType type) { entryTypes_.push_back(type); }
    void setRequestID(std::size_t id) { reqID_ = id; }
    void setSubscriptionType(SubscriptionRequestType type) { subscriptionType_ = type; }
    void setMarketDepth(std::size_t depth) { marketDepth_ = depth; }
    void setUpdateType(UpdateType type) { updateType_ = type; }
    std::size_t getReqID() const { return reqID_; }
    SubscriptionRequestType getSubscriptionType() const { return subscriptionType_; }
    std::size_t getMarketDepth() const { return marketDepth_; }
    UpdateType getUpdateType() const { return updateType_; }
    const std::vector<SymbolID>& getSymbols() const { return symbols_; }
    const std::vector<EntryType>& getEntryTypes() const { return entryTypes_; }
private:
    std::vector<SymbolID> symbols_;
    std::size_t reqID_ = 0;
    SubscriptionRequestType subscriptionType_ = SubscriptionRequestType::SNAPSHOT_AND_UPDATE;
    std::size_t marketDepth_ = 0;
    UpdateType updateType_ = UpdateType::INCREMENTAL_REFRESH;
    std::vector<EntryType> entryTypes_;
};

class SnapshotMessage : public MsgBase
{
friend std::ostream& operator<<(std::ostream& os, const SnapshotMessage& message);
public:
    SnapshotMessage(std::size_t numEntries = 500) : MsgBase(MessageType::SNAPSHOT) { snapShotEntries_.reserve(500); }
    bool operator==(const SnapshotMessage& other) const = default;
    void reset();
    void addSnapshotEntry(const MarketUpdate& entry) { snapShotEntries_.push_back(entry); }
    const std::vector<MarketUpdate>& getSnapshotEntries() const { return snapShotEntries_; }
    void setSymbolID(SymbolID id) { id_ = id; } 
    void setReqID(std::size_t reqID) { reqID_ = reqID; }
    SymbolID getSymbolID() const { return id_; }
    std::size_t getReqID() const { return reqID_; }
private:
    SymbolID id_ = NoSymbolID;
    std::size_t reqID_ = 0;
    std::vector<MarketUpdate> snapShotEntries_;
};

class NewOrderSingleMessage : public MsgBase
{
friend std::ostream& operator<<(std::ostream& os, const NewOrderSingleMessage& message);
public:
    NewOrderSingleMessage() : MsgBase(MessageType::NEW_ORDER_SINGLE) {}
    NewOrderSingleMessage(std::size_t clientOrderID, SymbolID symbolID, OrderSide side, std::chrono::system_clock::time_point orderTime, Volume orderVolume, Price orderPrice, OrderType orderType, TimeInForce timeInForce) : MsgBase(MessageType::NEW_ORDER_SINGLE), clientOrderID_(clientOrderID), symbolID_(symbolID), side_(side), orderTime_(orderTime), orderVolume_(orderVolume), orderPrice_(orderPrice), orderType_(orderType), timeInForce_(timeInForce) {}
public:
    void setClientOrderID(std::size_t clientOrderID) { clientOrderID_ = clientOrderID; }
    void setSymbolID(SymbolID symbolID) { symbolID_ = symbolID; }
    void setSide(OrderSide side) { side_ = side; }
    void setOrderTime(std::chrono::system_clock::time_point orderTime) { orderTime_ = orderTime; }
    void setOrderVolume(Volume orderVolume) { orderVolume_ = orderVolume; }
    void setOrderPrice(Price orderPrice) { orderPrice_ = orderPrice; }
    void setStopPrice(Price stopPrice) {stopPrice_ = stopPrice; }
    void setOrderType(OrderType orderType) { orderType_ = orderType; }
    void setTimeInForce(TimeInForce timeInForce) { timeInForce_ = timeInForce; }
    std::size_t getClientOrderID() const { return clientOrderID_; }
    SymbolID getSymbolID() const { return symbolID_; }
    OrderSide getSide() const { return side_; }
    std::chrono::system_clock::time_point getOrderTime() const { return orderTime_; }
    Volume getOrderVolume() const { return orderVolume_; }
    Price getOrderPrice() const { return orderPrice_; }
    Price getStopPrice() const { return stopPrice_; }
    OrderType getOrderType() const { return orderType_; }
    TimeInForce getTimeInForce() const { return timeInForce_; }
private:
    std::size_t clientOrderID_ = 0;
    SymbolID symbolID_ = NoSymbolID;
    OrderSide side_ = OrderSide::UNKNOWN;
    std::chrono::system_clock::time_point orderTime_;
    Volume orderVolume_ = 0;
    Price orderPrice_ = 0;
    Price stopPrice_ = 0;
    OrderType orderType_ = OrderType::UNKNOWN;
    TimeInForce timeInForce_ = TimeInForce::UNKNOWN;
};

class ExecutionReportMessage : public MsgBase
{
friend std::ostream& operator<<(std::ostream& os, const ExecutionReportMessage& message);
public:
    void reset();
    ExecutionReportMessage() : MsgBase(MessageType::EXECUTION_REPORT) { brokerOrderId_[0] = '\0'; execId_[0] = '\0'; }
    bool operator==(const ExecutionReportMessage& other) const;
    void setClientOrderID(std::size_t clientOrderID) { clientOrderID_ = clientOrderID; }
    void setOriginalClientOrderID(std::size_t originalClientOrderId) { originalClientOrderId_ = originalClientOrderId; }
    void setExecType(ExecType execType) { execType_ = execType; }
    void setOrderStatus(OrderStatus orderStatus) { orderStatus_ = orderStatus; }
    void setSymbolID(SymbolID symbol) { symbol_ = symbol; }
    void setSide(OrderSide side) { side_ = side; }
    void setVolume(Volume volume) { volume_ = volume; }
    void setLimitPrice(Price limitPrice) { limitPrice_ = limitPrice; }
    void setCumVolume(Volume cumVolume) { cumVolume_ = cumVolume; }
    void setRemainingVolume(Volume remainingVolume) { remainingVolume_ = remainingVolume; }
    void setLastQuantity(Volume lastQuantity) { lastQuantity_ = lastQuantity; }
    void setLastPrice(Price lastPrice) { lastPrice_ = lastPrice; }
    void setAvgPrice(Price avgPrice) { avgPrice_ = avgPrice; }
    void getClientOrderID(std::size_t clientOrderID) { clientOrderID_ = clientOrderID; }
    std::size_t getClientOrderID() const { return clientOrderID_; }
    std::size_t getOriginalClientOrderID() const { return originalClientOrderId_; }
    ExecType getExecType() const { return execType_; }
    OrderStatus getOrderStatus() const { return orderStatus_; }
    SymbolID getSymbolID() const { return symbol_; }
    OrderSide getSide() const { return side_; }
    Volume getVolume() const { return volume_; }
    Price getLimitPrice() const { return limitPrice_; }
    Volume getCumVolume() const { return cumVolume_; }
    Price getLastPrice() const { return lastPrice_; }
    Price getAvgPrice() const { return avgPrice_; }
    Volume getRemainingVolume() const { return remainingVolume_; }
    Volume getLastQuantity() const { return lastQuantity_; }
    std::array<char, 50>& getBrokerOrderId() { return brokerOrderId_; }
    const std::array<char, 50>& getBrokerOrderId() const { return brokerOrderId_; }
    std::array<char, 50>& getExecId() { return execId_; }
    const std::array<char, 50>& getExecId() const { return execId_; }
    std::array<char, 50>& getText() { return text_; }
    const std::array<char, 50>& getText() const { return text_; }
private:
    std::size_t clientOrderID_ = 0;
    std::size_t originalClientOrderId_ = 0;
    std::array<char, 50> brokerOrderId_;
    std::array<char, 50> execId_;
    ExecType execType_ = ExecType::UNKNOWN;
    OrderStatus orderStatus_ = OrderStatus::UNKNOWN;
    SymbolID symbol_ = NoSymbolID;
    OrderSide side_ = OrderSide::UNKNOWN;
    Price limitPrice_ = 0;
    Volume volume_ = 0;
    Volume cumVolume_ = 0;
    Volume remainingVolume_ = 0;
    Volume lastQuantity_ = 0;
    Price lastPrice_ = 0;
    Price avgPrice_ = 0;
    std::array<char, 50> text_;
};

class OrderReplaceMessage : public MsgBase
{
public:
    OrderReplaceMessage() : MsgBase(MessageType::ORDER_REPLACE){}
    OrderReplaceMessage(std::size_t clientOrderID, std::size_t originalClientOrderId, std::string_view originalBrokerOrderId, SymbolID symbol, OrderSide side, std::chrono::system_clock::time_point orderTime, Volume volume, Price price, OrderType type, TimeInForce timeInForce) : 
    MsgBase(MessageType::ORDER_REPLACE), clientOrderId_(clientOrderID), originalClientOrderId_(originalClientOrderId), originalBrokerOrderId_(originalBrokerOrderId), symbol_(symbol), side_(side), orderTime_(orderTime), volume_(volume), price_(price), type_(type), timeInForce_(timeInForce) {

    }
    void setClientOrderID(std::size_t clientOrderId) { clientOrderId_ = clientOrderId; }
    void setOriginalOrderID(std::size_t originalOrderId) { originalClientOrderId_ = originalOrderId; }
    void setOriginalBrokerOrderID(std::string_view brokerOrderId) { originalBrokerOrderId_ = brokerOrderId; }
    void setSymbolID(SymbolID symbol) { symbol_ = symbol; }
    void setSide(OrderSide side) { side_ = side; }
    void setOrderTime(std::chrono::system_clock::time_point orderTime) { orderTime_ = orderTime; }
    void setVolume(Volume volume) { volume_ = volume; }
    void setPrice(Price price) { price_ = price; }
    void setStopPrice(Price stopPrice) { stopPrice_ = stopPrice; }
    void setType(OrderType type) { type_ = type; }
    void setTimeInForce(TimeInForce timeInForce) { timeInForce_ = timeInForce; }
    std::size_t getClientOrderID() const { return clientOrderId_; }
    std::size_t getOriginalClientOrderID() const { return originalClientOrderId_; }
    std::string_view getOriginalBrokerOrderID() const { return originalBrokerOrderId_; }
    SymbolID getSymbolID() const { return symbol_; }
    OrderSide getSide() const { return side_; }
    std::chrono::system_clock::time_point getOrderTime() const { return orderTime_; }
    Volume getVolume() const { return volume_; }
    Price getPrice() const { return price_; }
    Price getStopPrice() const { return stopPrice_; }
    OrderType getType() const { return type_; }
    TimeInForce getTimeInForce() const { return timeInForce_; }
private:
    std::size_t clientOrderId_ = 0;
    std::size_t originalClientOrderId_ = 0;
    std::string_view originalBrokerOrderId_;
    SymbolID symbol_ = NoSymbolID;
    OrderSide side_ = OrderSide::UNKNOWN;
    std::chrono::system_clock::time_point orderTime_;
    Volume volume_ = 0;
    Price price_ = 0;
    Price stopPrice_ = 0;
    OrderType type_ = OrderType::UNKNOWN;
    TimeInForce timeInForce_ = TimeInForce::UNKNOWN;
};

class OrderCancelMessage : public MsgBase
{
public:
    OrderCancelMessage(std::size_t clientOrderID, std::size_t originalClientOrderId, std::string_view originalBrokerOrderId, SymbolID symbol, OrderSide side, Volume volume, std::chrono::system_clock::time_point orderTime) :
    MsgBase(MessageType::ORDER_CANCEL), clientOrderId_(clientOrderID), originalClientOrderId_(originalClientOrderId), originalBrokerOrderId_(originalBrokerOrderId), symbol_(symbol), side_(side), volume_(volume), orderTime_(orderTime) {}
    OrderCancelMessage() : MsgBase(MessageType::ORDER_CANCEL) {}
    void setClientOrderID(std::size_t clientOrderId) { clientOrderId_ = clientOrderId; }
    void setOriginalOrderID(std::size_t originalOrderId) { originalClientOrderId_ = originalOrderId; }
    void setOriginalBrokerOrderID(std::string_view brokerOrderId) { originalBrokerOrderId_ = brokerOrderId; }
    void setSymbolID(SymbolID symbol) { symbol_ = symbol; }
    void setSide(OrderSide side) { side_ = side; }
    void setOrderTime(std::chrono::system_clock::time_point orderTime) { orderTime_ = orderTime; }
    void setVolume(Volume volume) { volume_ = volume; }
    std::size_t getClientOrderID() const { return clientOrderId_; }
    std::size_t getOriginalClientOrderID() const { return originalClientOrderId_; }
    std::string_view getOriginalBrokerOrderID() const { return originalBrokerOrderId_; }
    SymbolID getSymbolID() const { return symbol_; }
    OrderSide getSide() const { return side_; }
    std::chrono::system_clock::time_point getOrderTime() const { return orderTime_; }
    Volume getVolume() const { return volume_; }    
private:
    std::size_t clientOrderId_ = 0;
    std::size_t originalClientOrderId_ = 0;
    std::string_view originalBrokerOrderId_;
    SymbolID symbol_ = NoSymbolID;
    OrderSide side_ = OrderSide::UNKNOWN;
    Volume volume_ = 0;
    std::chrono::system_clock::time_point orderTime_;
};

class OrderCancelRejectMessage : public MsgBase
{
public:
    OrderCancelRejectMessage() : MsgBase(MessageType::ORDER_CANCEL_REJECT) { 
        originalBrokerOrderId_[0] = '\0';
    }
    bool operator==(const OrderCancelRejectMessage& other) const;
    void setClientOrderID(std::size_t clientOrderId) { clientOrderID_ = clientOrderId; }
    void setOriginalClientOrderID(std::size_t originalClientOrderId) { originalClientOrderId_ = originalClientOrderId; }
    void setOrderStatus(OrderStatus orderStatus) { orderStatus_ = orderStatus; }
    void setResponseTo(CxlRejResponseTo responseTo) { responseTo_ = responseTo; }
    void setReason(CxlRejReason reason) { reason_ = reason; }
    void reset();
    std::size_t getClientOrderID() const { return clientOrderID_; }
    std::size_t getOriginalClientOrderID() const { return originalClientOrderId_; }
    OrderStatus getOrderStatus() const { return orderStatus_; }
    CxlRejResponseTo getResponseTo() const { return responseTo_; }
    CxlRejReason getReason() const { return reason_; }
    std::array<char, 50>& getOriginalBrokerOrderID() { return originalBrokerOrderId_; }
    const std::array<char, 50>& getOriginalBrokerOrderID() const { return originalBrokerOrderId_; }
    std::array<char, 50>& getText() { return text_; }
    const std::array<char, 50>& getText() const { return text_; }
private:
    std::size_t clientOrderID_ = 0;
    std::size_t originalClientOrderId_ = 0;
    std::array<char, 50> originalBrokerOrderId_;
    OrderStatus orderStatus_ = OrderStatus::UNKNOWN;
    CxlRejResponseTo responseTo_ = CxlRejResponseTo::UNKNOWN;
    CxlRejReason reason_ = CxlRejReason::UNKNOWN;
    std::array<char, 50> text_;
};

std::ostream& operator<<(std::ostream& os, const MessageHeader& message);
std::ostream& operator<<(std::ostream& os, const MarketDataMessage& message);
std::ostream& operator<<(std::ostream& os, const SymbolMarketData& symbolMarketData);
std::ostream& operator<<(std::ostream& os, const MarketUpdate& marketUpdate);
std::ostream& operator<<(std::ostream& os, const LogonMessage& message);
std::ostream& operator<<(std::ostream& os, const HeartBeatMessage& message);
std::ostream& operator<<(std::ostream& os, const SnapshotMessage& message);
std::ostream& operator<<(std::ostream& os, const NewOrderSingleMessage& message);
std::ostream& operator<<(std::ostream& os, const ExecutionReportMessage& message);
std::ostream& operator<<(std::ostream& os, const OrderCancelRejectMessage& message);


#endif
