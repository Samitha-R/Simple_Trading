#include "Message.h"

bool MsgBase::operator==(const MsgBase& other) const
{
    return type_ == other.type_ && protocol_ == other.protocol_;
}


void MessageHeader::reset()
{
    msgSeqNum_ = 0;
    senderCompID_[0] = '\0';
    targetCompID_[0] = '\0';
    timestamp_ = 0;
    totalMsgSize_ = 0;
    bodyType_ = MessageType::UNDEFINED;
}

bool MessageHeader::operator==(const MessageHeader& other) const
{
    if (MsgBase::operator==(other) && msgSeqNum_ == other.msgSeqNum_ &&
        std::string_view(senderCompID_.data()) == std::string_view(other.senderCompID_.data()) &&
        std::string_view(targetCompID_.data()) == std::string_view(other.targetCompID_.data()) &&
        timestamp_ == other.timestamp_ &&
        totalMsgSize_ == other.totalMsgSize_ &&
        bodyType_ == other.bodyType_) {
            return true;
    }
    return true;
}

bool HeartBeatMessage::operator==(const HeartBeatMessage& other) const
{
    if (MsgBase::operator==(other) && std::string_view(testID_.data()) == std::string_view(other.testID_.data())) {
        return true;
    }
    return false;
}

void LogonMessage::reset()
{
    resetSeqNumFlag_ = ResetSeqNumFlag::UNKNOWN;
    heartBtSecond_ = 0;
    nextExpectedSeqNum_ = 0;
    encryptMethod_ = 0;
}

MarketUpdate::MarketUpdate(SymbolID id, UpdateAction updateAction, EntryType entryType, TimeStamp time, Price price, Volume volume, int position):
    id_(id), updateAction_(updateAction), entryType_(entryType), time_(time), price_(price), volume_(volume), position_(position) {}


MarketDataMessage::MarketDataMessage(std::size_t numSymbols, const std::vector<SymbolID> &interestedSymbols):
    MsgBase(MessageType::MARKET_DATA), fixMarketData_(numSymbols, SymbolMarketData(0))
{
        for (auto symbol : interestedSymbols) {
            fixMarketData_[symbol].reserve(64);
        }
}

void MarketDataMessage::reset()
{
    for (auto &symboldata : fixMarketData_) {
        symboldata.clear();
    }
    reqID_ = 0;
}

 bool LogoutMessage:: operator==(const LogoutMessage& other) const
 {
    if (MsgBase::operator==(other) && std::string_view(reason_.data()) == std::string_view(other.reason_.data())) {
        return true;
    }
    return false;
 }

void MarketDataRequestMessage::reset()
{
    reqID_ = 0;
    symbols_.clear();
    entryTypes_.clear();
    subscriptionType_ = SubscriptionRequestType::SNAPSHOT_AND_UPDATE;
    marketDepth_ = 0;
    updateType_ = UpdateType::INCREMENTAL_REFRESH;
}


void SnapshotMessage::reset()
{
    snapShotEntries_.clear();        
}

void ExecutionReportMessage::reset()
{
    clientOrderID_ = 0;
    brokerOrderId_[0] = '\0';
    execId_[0] = '\0';
    execType_ = ExecType::UNKNOWN;
    orderStatus_ = OrderStatus::UNKNOWN;
    symbol_ = NoSymbolID;
    side_ = OrderSide::UNKNOWN;
    volume_ = 0;
    cumVolume_ = 0;
    remainingVolume_ = 0;
    lastQuantity_ = 0;
    lastPrice_ = 0;
    avgPrice_ = 0;
}

bool ExecutionReportMessage::operator==(const ExecutionReportMessage& other) const
{
    if (MsgBase::operator==(other) && 
        (clientOrderID_ == other.clientOrderID_) && 
        (std::string_view(brokerOrderId_.data()) == std::string_view(other.brokerOrderId_.data())) &&
        (std::string_view(execId_.data()) == std::string_view(other.execId_.data())) &&
        (execType_ == other.execType_) &&
        (orderStatus_ == other.orderStatus_) &&
        (symbol_ == other.symbol_) &&
        (side_ == other.side_) &&
        (volume_ == other.volume_) &&
        (cumVolume_ == other.cumVolume_) &&
        (remainingVolume_ == other.remainingVolume_) &&
        (lastQuantity_ == other.lastQuantity_) &&
        (lastPrice_ == other.lastPrice_) &&
        (avgPrice_ == other.avgPrice_)) {
        return true;
    }
    return false;
}

void OrderCancelRejectMessage::reset()
{
    clientOrderID_ = 0;
    originalClientOrderId_ = 0;
    originalBrokerOrderId_[0] = '\0';
    orderStatus_ = OrderStatus::UNKNOWN;
    responseTo_ = CxlRejResponseTo::UNKNOWN;
    reason_ = CxlRejReason::UNKNOWN;
}

bool OrderCancelRejectMessage::operator==(const OrderCancelRejectMessage& other) const
{
    if (MsgBase::operator==(other) && 
        (clientOrderID_ == other.clientOrderID_) && 
        (originalClientOrderId_ == other.originalClientOrderId_) &&
        (std::string_view(originalBrokerOrderId_.data()) == std::string_view(other.originalBrokerOrderId_.data())) &&
        (orderStatus_ == other.orderStatus_) &&
        (responseTo_ == other.responseTo_) &&
        (reason_ == other.reason_) && 
        (std::string_view(text_.data()) == std::string_view(other.text_.data()))) {
            return true;
        }
    
    return false;
}

std::ostream& operator<<(std::ostream& os, const MessageHeader& message)
{
    os << "MessageType:" << static_cast<int>(message.getMessageType()) << 
    " SenderCompId:" << message.getSenderCompID().data() <<
    " TargetCmpId:" << message.getTargetCompID().data() <<
    " MsgSeqNo:" << message.getMessageSeqNum() <<
    " Timestamp:" << message.getTimeStamp();
    return os;
}

std::ostream& operator<<(std::ostream& os, const MarketDataMessage& message)
{
    for (auto &symbolMarketData : message.fixMarketData_) {
        if (!symbolMarketData.empty()) {
            os << symbolMarketData << std::endl;
        }
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const SymbolMarketData& symbolMarketData)
{
    for (auto &marketData : symbolMarketData) {
        os << marketData << std::endl;
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const MarketUpdate& marketUpdate)
{
    os << "SymbolId:" << static_cast<int>(marketUpdate.getSymbolID()) <<
    " UpdateAction:" << static_cast<int>(marketUpdate.getUpdateAction()) <<
    " EntryType: " << static_cast<char>(marketUpdate.getEntryType()) <<
    " Price: " << marketUpdate.getPrice() <<
    " Volume: " << marketUpdate.getVolume() <<
    " Position: " << marketUpdate.getPosition();

    return os;
}

std::ostream& operator<<(std::ostream& os, const LogonMessage& message)
{
    os << " ResetSeqNumFlag:" << static_cast<int>(message.getResetSeqNumFlag()) <<
    " HeartBeatInterval:" << message.getHeartBeatInterval() <<
    " NextExpectedSeqNum:" << message.getNextExpectedSeqNum();
    return os;
}

std::ostream& operator<<(std::ostream& os, const HeartBeatMessage& message)
{
    os << " TestId: " << message.getTestID().data();
    return os;
}

std::ostream& operator<<(std::ostream& os, const SnapshotMessage& message)
{
    os << "ReqID:" << message.getReqID() << std::endl;

    for (auto &entry : message.snapShotEntries_) {
        os << entry << std::endl;
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const NewOrderSingleMessage& message)
{
    os << "ClientOrderID:" << message.getClientOrderID() <<
    " SymbolID:" << message.getSymbolID() <<
    " Side:" << static_cast<int>(message.getSide()) <<
    " OrderTime:" << message.getOrderTime() <<
    " OrderVolume:" << message.getOrderVolume() <<
    " OrderPrice:" << message.getOrderPrice() <<
    " OrderType:" << static_cast<int>(message.getOrderType()) <<
    " TimeInForce:" << static_cast<int>(message.getTimeInForce());
    return os;
}

std::ostream& operator<<(std::ostream& os, const ExecutionReportMessage& message)
{
    os << "ClientOrderID:" << message.getClientOrderID() <<
    " BrokerOrderID:" << message.getBrokerOrderId().data() <<
    " ExecID: " << message.getExecId().data() <<
    " ExecType:" << static_cast<int>(message.getExecType()) <<
    " OrderStatus:" << static_cast<int>(message.getOrderStatus()) <<
    " SymbolID:" << message.getSymbolID() <<
    " Side:" << static_cast<int>(message.getSide()) <<
    " Volume:" << message.getVolume() <<
    " CumVolume:" << message.getCumVolume() <<
    " RemainingVolume:" << message.getRemainingVolume() <<
    " LastQuantity:" << message.getLastQuantity() <<
    " Price:" << message.getLastPrice() <<
    " AvgPrice:" << message.getAvgPrice();
    return os;
}

std::ostream& operator<<(std::ostream& os, const OrderCancelRejectMessage& message)
{
    os << "ClientOrderID:" << message.getClientOrderID() <<
    " OriginalClientOrderID:" << message.getOriginalClientOrderID() <<
    " OriginalBrokerOrderID:" << message.getOriginalBrokerOrderID().data() <<
    " OrderStatus:" << static_cast<int>(message.getOrderStatus()) <<
    " ResponseTo:" << static_cast<int>(message.getResponseTo()) <<
    " Reason:" << static_cast<int>(message.getReason()) <<
    " Text:" << message.getText().data();
    return os;
}