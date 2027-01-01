#include "LogMessage.h"


SessionCreated::SessionCreated(SessionIDType id, PortType port, std::string_view hostName, std::chrono::system_clock::time_point time) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id), port_(port)
{
    auto size = std::min(hostName.size(), sizeof(hostName_) - 1);
    std::memcpy(hostName_, hostName.data(), size);
    hostName_[size] = '\0';
}

std::ostream& operator<<(std::ostream& os, const SessionCreated& msg)
{
    os << "Type:SESSION_CREATED" << " Time:" << msg.time_ << " session:" << msg.id_ << " port:" << msg.port_ << " host:" << msg.hostName_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const SessionConnected& msg)
{
    os << "Type:SESSION_CONNECTED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const SessionConnecting& msg)
{
    os << "Type:SESSION_CONNECTING" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const SessionDisconnected& msg)
{
    os << "Type:SESSION_DISCONNECTED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const OutgoingSlotUnavailable& msg)
{
    os << "Type:OUTGOING_SLOT_UNAVAILABLE" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const MessageBuildingFailed& msg)
{
    os << "Type:MESSAGE_BUILDING_FAILED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const ImidiateSessionClosed& msg)
{
    os << "Type:IMIDIATE_SESSION_CLOSED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const LogonSuccess& msg)
{
    os << "Type:LOGON_SUCCESS" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const LogonFailed& msg)
{
    os << "Type:LOGON_FAILED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const LogonMessageSendingFailed& msg)
{
    os << "Type:LOGON_MESSAGE_SENDING_FAILED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const HeartBeatRecieved& msg)
{
    os << "Type:HEART_BEAT_RECIEVED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const HeartBeatSending& msg)
{
    os << "Type:HEART_BEAT_SENDING" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const InputRingBufferOverflow& msg)
{
    os << "Type:INPUT_RING_BUFFER_OVERFLOW" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const MessageParseError& msg)
{
    const auto& data = msg.getMessage();
    auto count = std::min<std::size_t>(msg.getMessageSize(), data.size());

    os << "Type:MESSAGE_PARSE_ERROR"
       << " Time:" << msg.getTimeStamp()
       << " session:" << msg.getSessionID()
       << " errorType:" << static_cast<int>(msg.getErrorType())
       << " errorPos:" << msg.getErrorPosition()
       << " messageSize:" << msg.getMessageSize()
       << " message:" << std::string_view(data.data(), count);
    return os;
}

std::ostream& operator<<(std::ostream& os, const HighMissingMessageCount& msg)
{
    os << "Type:HIGH_MISSING_MESSAGE_COUNT" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const InputMessageDoesNotFitInGapBuffer& msg)
{
    os << "Type:INPUT_MESSAGE_DOES_NOT_FIT_IN_GAP_BUFFER" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const MarketDataRequestSendingFailed& msg)
{
    os << "Type:MARKET_DATA_REUEST_SENDING_FAILED" << " Time:" << msg.time_ << " session:" << msg.id_;
    return os;
}

std::ostream& operator<<(std::ostream& os, const StringLog& msg)
{
    std::string_view text = msg.getMessage();
    if (!text.empty() && text.back() == '\0')
        text.remove_suffix(1);
    os << "Type:STRING_MESSAGE" << " Time:" << msg.getTime() << " message:" << text << std::endl;
    return os;
}

std::ostream& operator<<(std::ostream& os, const SnapshotLog& msg)
{
    os << "Type:SNAPSHOT"
       << " Time:" << msg.getTimeStamp()
       << " session:" << msg.getSessionID()
       << " msgSeqNum:" << msg.getMsgSeqNum()
       << " messageTime:" << msg.getMessageTime()
       << " reqID:" << msg.getReqID()
       << " totalEntries:" << msg.getTotalEntries()
       << " loggedEntries:" << msg.getLoggedEntries();

    const auto& data = msg.getMarketData();
    auto count = std::min<std::size_t>(msg.getLoggedEntries(), data.size());

    for (std::size_t i = 0; i < count; ++i) {
        os << "\n  [" << i << "] " << data[i];
    }

    return os;
}

std::ostream& operator<<(std::ostream& os, const MarketDataLog& msg)
{
    os << "Type:MARKET_DATA"
       << " Time:" << msg.getTimeStamp()
       << " session:" << msg.getSessionID()
       << " msgSeqNum:" << msg.getMsgSeqNum()
       << " messageTime:" << msg.getMessageTime()
       << " reqID:" << msg.getReqID()
       << " totalEntries:" << msg.getTotalEntries()
       << " loggedEntries:" << msg.getLoggedEntries();

    const auto& data = msg.getMarketData();
    auto count = std::min<std::size_t>(msg.getLoggedEntries(), data.size());

    for (std::size_t i = 0; i < count; ++i) {
        os << "\n  [" << i << "] " << data[i];
    }

    return os;
}