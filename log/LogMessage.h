#ifndef LOG_MESSAGE_H
#define LOG_MESSAGE_H

#include <string>
#include <cstring>
#include <cstdint>
#include <memory>
#include <chrono>
#include "TypeDef.h"
#include "Message.h"
#include "ParseStatus.h"
 
enum class LogMessageType : uint32_t
{
    SESSIION_CREATED,
    SESSION_CONNECTED,
    SESSION_CONNECTING,
    SESSION_DISCONNECTED,
    IMIDIATE_SESSION_CLOSED,
    OUTGOING_SLOT_UNAVAILABLE,
    MESSAGE_BUILDING_FAILED,
    LOGON_SUCCESS,
    LOGON_FAILED,
    LOGON_MESSAGE_SENDING_FAILED,
    HEART_BEAT_RECIEVED,
    HEART_BEAT_SENDING,
    INPUT_RING_BUFFER_OVERFLOW,
    MESSAGE_PARSE_ERROR,
    HIGH_MISSING_MESSAGE_COUNT,
    INPUT_MESSAGE_DOES_NOT_FIT_IN_GAP_BUFFER,
    MARKET_DATA_REUEST_SENDING_FAILED,
    STRING_MESSAGE,
    SNAPSHOT,
    MARKET_DATA,
    FILE_END,
    COUNT
};

using MessageLengthType = std::size_t;

class SessionCreated
{
    friend std::ostream& operator<<(std::ostream& os, const SessionCreated& msg);
public:
    SessionCreated() { hostName_[0] = '\0';}
    SessionCreated(SessionIDType id, PortType port, std::string_view hostName, std::chrono::system_clock::time_point = std::chrono::system_clock::now());
    bool operator==(const SessionCreated& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
    PortType getPort() const { return port_; }
    std::string_view getHostName() const { return std::string_view(hostName_); }
private:
    LogMessageType type_ = LogMessageType::SESSIION_CREATED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
    PortType port_ = 0;
    char hostName_[HostNameMaxSize];
};

class SessionConnected
{
    friend std::ostream& operator<<(std::ostream& os, const SessionConnected& msg);
public:
    SessionConnected() = default;
    SessionConnected(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const SessionConnected& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::SESSION_CONNECTED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class SessionConnecting
{
    friend std::ostream& operator<<(std::ostream& os, const SessionConnecting& msg);
public:
    SessionConnecting() = default;
    SessionConnecting(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const SessionConnecting& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::SESSION_CONNECTING;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class SessionDisconnected
{
    friend std::ostream& operator<<(std::ostream& os, const SessionDisconnected& msg);
public:
    SessionDisconnected() = default;
    SessionDisconnected(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const SessionDisconnected& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::SESSION_DISCONNECTED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class OutgoingSlotUnavailable
{
    friend std::ostream& operator<<(std::ostream& os, const OutgoingSlotUnavailable& msg);
public:
    OutgoingSlotUnavailable() = default;
    OutgoingSlotUnavailable(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const OutgoingSlotUnavailable& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::OUTGOING_SLOT_UNAVAILABLE;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class MessageBuildingFailed
{
    friend std::ostream& operator<<(std::ostream& os, const MessageBuildingFailed& msg);
public:
    MessageBuildingFailed() = default;
    MessageBuildingFailed(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const MessageBuildingFailed& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }    
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::MESSAGE_BUILDING_FAILED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class ImidiateSessionClosed
{
    friend std::ostream& operator<<(std::ostream& os, const ImidiateSessionClosed& msg);
public:
    ImidiateSessionClosed() = default;
    ImidiateSessionClosed(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const ImidiateSessionClosed& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::IMIDIATE_SESSION_CLOSED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class LogonSuccess
{
    friend std::ostream& operator<<(std::ostream& os, const LogonSuccess& msg);
public:
    LogonSuccess() = default;
    LogonSuccess(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const LogonSuccess& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::LOGON_SUCCESS;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class LogonFailed
{
    friend std::ostream& operator<<(std::ostream& os, const LogonFailed& msg);
public:
    LogonFailed() = default;
    LogonFailed(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const LogonFailed& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::LOGON_FAILED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class LogonMessageSendingFailed
{
    friend std::ostream& operator<<(std::ostream& os, const LogonMessageSendingFailed& msg);
public:
    LogonMessageSendingFailed() = default;
    LogonMessageSendingFailed(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const LogonMessageSendingFailed& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::LOGON_MESSAGE_SENDING_FAILED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class HeartBeatRecieved
{
    friend std::ostream& operator<<(std::ostream& os, const HeartBeatRecieved& msg);
public:
    HeartBeatRecieved() = default;
    HeartBeatRecieved(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const HeartBeatRecieved& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::HEART_BEAT_RECIEVED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class HeartBeatSending
{
    friend std::ostream& operator<<(std::ostream& os, const HeartBeatSending& msg);
public:
    HeartBeatSending() = default;
    HeartBeatSending(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const  HeartBeatSending& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::HEART_BEAT_SENDING;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class InputRingBufferOverflow
{
    friend std::ostream& operator<<(std::ostream& os, const InputRingBufferOverflow& msg);
public:
    InputRingBufferOverflow() = default;
    InputRingBufferOverflow(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const InputRingBufferOverflow& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::INPUT_RING_BUFFER_OVERFLOW;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

template<typename T> class BinaryMessageReaderImpl;

template<std::size_t ArrSize> class TemplateMessageParseError
{
    friend class BinaryMessageReaderImpl<TemplateMessageParseError<ArrSize>>;

public:
    TemplateMessageParseError() = default;
    TemplateMessageParseError(SessionIDType id, const ParseError& error, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : 
        time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id), errorType_(error.getErrorType()), errorPosition_(error.getReadPosition()) , messageSize_(std::min(ArrSize, errorPosition_)){}
    bool operator==(const TemplateMessageParseError& other) const;
    void setMessageSize(std::size_t size) { messageSize_ = size; }
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
    ParseError::ErrorType getErrorType() const { return errorType_; }
    std::size_t getErrorPosition() const { return errorPosition_; }
    std::size_t getMessageSize() const { return messageSize_; }
    const std::array<char, ArrSize>& getMessage() const { return   message_; }
    std::array<char, ArrSize>& getMessage() { return   message_; }
private:
    LogMessageType type_ = LogMessageType::MESSAGE_PARSE_ERROR;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
    ParseError::ErrorType errorType_ = ParseError::ErrorType::UNKNOWN;
    std::size_t errorPosition_ = 0;
    std::size_t messageSize_ = 0;
    std::array<char, ArrSize> message_;
};

template<std::size_t ArrSize> bool TemplateMessageParseError<ArrSize>::operator==(const TemplateMessageParseError& other) const
{
    std::string_view s1(message_.data(), messageSize_);
    std::string_view s2(other.message_.data(), other.messageSize_);

    return (type_ == other.type_) && (time_ == other.time_) && (id_ == other.id_) && (errorType_ == other.errorType_) &&
            (errorPosition_ == other.errorPosition_) && (messageSize_ == other.messageSize_) && (s1 == s2);
}
using MessageParseError = TemplateMessageParseError<2048>;

class HighMissingMessageCount
{
    friend std::ostream& operator<<(std::ostream& os, const HighMissingMessageCount& msg);
public:
    HighMissingMessageCount() = default;
    HighMissingMessageCount(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const HighMissingMessageCount& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::HIGH_MISSING_MESSAGE_COUNT;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class InputMessageDoesNotFitInGapBuffer
{
    friend std::ostream& operator<<(std::ostream& os, const InputMessageDoesNotFitInGapBuffer& msg);
public:
    InputMessageDoesNotFitInGapBuffer() = default;
    InputMessageDoesNotFitInGapBuffer(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const InputMessageDoesNotFitInGapBuffer& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::INPUT_MESSAGE_DOES_NOT_FIT_IN_GAP_BUFFER;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class MarketDataRequestSendingFailed
{
    friend std::ostream& operator<<(std::ostream& os, const MarketDataRequestSendingFailed& msg);
public:
    MarketDataRequestSendingFailed() = default;
    MarketDataRequestSendingFailed(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const MarketDataRequestSendingFailed& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::MARKET_DATA_REUEST_SENDING_FAILED;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class FileEndLog
{
    friend std::ostream& operator<<(std::ostream& os, const FileEndLog& msg);
public:
    FileEndLog() = default;
    bool operator==(const FileEndLog& other) const = default;
    LogMessageType getType() const { return type_; }
private:
    LogMessageType type_ = LogMessageType::FILE_END;
};

template<std::size_t ArrSize> class TemplateStringLog
{
    friend  class BinaryMessageReaderImpl<TemplateStringLog<ArrSize>>;
public:
    TemplateStringLog() {}
    TemplateStringLog(std::string_view msg, std::chrono::system_clock::time_point time = std::chrono::system_clock::now());
    bool operator==(const TemplateStringLog& other) const
    {
        return (time_ == other.time_) && (msgSize_ == other.msgSize_) && (strcmp(message_, other.message_) == 0);
    }
    LogMessageType getType() const { return type_; }
    MessageLengthType getMessageSize() const { return msgSize_; }
    std::string_view getMessage() const { return std::string_view(message_, msgSize_); }
    TimeStamp getTime() const { return time_; }
private:
    LogMessageType type_ = LogMessageType::STRING_MESSAGE;
    TimeStamp time_ = 0;
    MessageLengthType msgSize_ = 0;
    char message_[ArrSize];
};

template<std::size_t ArrSize> TemplateStringLog<ArrSize>::TemplateStringLog(std::string_view msg, std::chrono::system_clock::time_point time) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count())
{
        if (msg.length() >= ArrSize)
            throw std::invalid_argument("size of message larger or equal to array size");
        std::memcpy(message_, msg.data(), msg.size());
        message_[msg.size()] = '\0';
        msgSize_ = msg.size() + 1;
}

using StringLog = TemplateStringLog<512>;

template<std::size_t ArrSize> class TemplateSnapshotLog
{
    friend class BinaryMessageReaderImpl<TemplateSnapshotLog<ArrSize>>;
public:
    TemplateSnapshotLog() = default;
    TemplateSnapshotLog(SessionIDType id, const MessageHeader& header, const SnapshotMessage& message, std::chrono::system_clock::time_point time = std::chrono::system_clock::now());

    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
    std::size_t getMsgSeqNum() const { return msgSeqNum_; }
    std::size_t getReqID() const { return reqID_; }
    TimeStamp getMessageTime() const { return messageTime_; }
    unsigned int getTotalEntries() const { return totEntries_; }
    unsigned int getLoggedEntries() const { return loggedEntries_; }
    const std::array<MarketUpdate, ArrSize>& getMarketData() const { return marketData_; }

private:
    LogMessageType type_ = LogMessageType::SNAPSHOT;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
    std::size_t msgSeqNum_ = 0;
    TimeStamp messageTime_ = 0;
    std::size_t reqID_ = 0;
    unsigned int totEntries_ = 0;
    unsigned int loggedEntries_ = 0;
    std::array<MarketUpdate, ArrSize> marketData_;
};
template<std::size_t ArrSize>  TemplateSnapshotLog<ArrSize>::TemplateSnapshotLog(SessionIDType id,  const MessageHeader& header, const SnapshotMessage& message, std::chrono::system_clock::time_point time) :
    time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id), msgSeqNum_(header.getMessageSeqNum()), messageTime_(header.getTimeStamp()), reqID_(message.getReqID())
{
    auto& snapShot = message.getSnapshotEntries();
    totEntries_ = snapShot.size();
    loggedEntries_ = std::min(ArrSize, static_cast<std::size_t>(totEntries_));
    std::copy(snapShot.begin(), snapShot.begin() + loggedEntries_, marketData_.begin());
}

using SnapshotLog = TemplateSnapshotLog<20>;

template<std::size_t ArrSize> class TemplateMarketDataLog
{
    friend class BinaryMessageReaderImpl<TemplateMarketDataLog<ArrSize>>;
public:
    TemplateMarketDataLog() = default;
    TemplateMarketDataLog(SessionIDType id, const MessageHeader& header, const MarketDataMessage& message, std::chrono::system_clock::time_point time = std::chrono::system_clock::now());

    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
    std::size_t getMsgSeqNum() const { return msgSeqNum_; }
    TimeStamp getMessageTime() const { return messageTime_; }
    std::size_t getReqID() const { return reqID_; }
    unsigned int getTotalEntries() const { return totEntries_; }
    unsigned int getLoggedEntries() const { return loggedEntries_; }
    const std::array<MarketUpdate, ArrSize>& getMarketData() const { return marketData_; }

private:
    LogMessageType type_ = LogMessageType::MARKET_DATA;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
    std::size_t msgSeqNum_ = 0;
    TimeStamp messageTime_ = 0;
    std::size_t reqID_ = 0;
    unsigned int totEntries_ = 0;
    unsigned int loggedEntries_ = 0;
    std::array<MarketUpdate, ArrSize> marketData_;
};

template<std::size_t ArrSize>  TemplateMarketDataLog<ArrSize>::TemplateMarketDataLog(SessionIDType id, const MessageHeader& header, const MarketDataMessage& message, std::chrono::system_clock::time_point time) :
    time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id), msgSeqNum_(header.getMessageSeqNum()), messageTime_(header.getTimeStamp()), reqID_(message.getReqID())
{
    auto symbols = message.numSymbols();

    for (std::size_t i = 0; i < symbols; ++i ) {
        auto& symbolUpdate = message.getFixMarketData(i);
        totEntries_ += symbolUpdate.size();
        auto remainSpace = ArrSize - loggedEntries_;
        unsigned int toLog = std::min(remainSpace, symbolUpdate.size());
        std::copy(symbolUpdate.begin(), symbolUpdate.begin() + toLog, marketData_.begin() + loggedEntries_);
        loggedEntries_ += toLog;
    }

}

using MarketDataLog = TemplateMarketDataLog<40>;

std::ostream& operator<<(std::ostream& os, const SessionCreated& msg);
std::ostream& operator<<(std::ostream& os, const SessionConnected& msg);
std::ostream& operator<<(std::ostream& os, const SessionConnecting& msg);
std::ostream& operator<<(std::ostream& os, const SessionDisconnected& msg);
std::ostream& operator<<(std::ostream& os, const OutgoingSlotUnavailable& msg);
std::ostream& operator<<(std::ostream& os, const MessageBuildingFailed& msg);
std::ostream& operator<<(std::ostream& os, const ImidiateSessionClosed& msg);
std::ostream& operator<<(std::ostream& os, const LogonSuccess& msg);
std::ostream& operator<<(std::ostream& os, const LogonFailed& msg);
std::ostream& operator<<(std::ostream& os, const LogonMessageSendingFailed& msg);
std::ostream& operator<<(std::ostream& os, const HeartBeatRecieved& msg);
std::ostream& operator<<(std::ostream& os, const HeartBeatSending& msg);
std::ostream& operator<<(std::ostream& os, const InputRingBufferOverflow& msg);
std::ostream& operator<<(std::ostream& os, const MessageParseError& msg);
std::ostream& operator<<(std::ostream& os, const HighMissingMessageCount& msg);
std::ostream& operator<<(std::ostream& os, const InputMessageDoesNotFitInGapBuffer& msg);
std::ostream& operator<<(std::ostream& os, const MarketDataRequestSendingFailed& msg);
std::ostream& operator<<(std::ostream& os, const StringLog& msg);
std::ostream& operator<<(std::ostream& os, const SnapshotLog& msg);
std::ostream& operator<<(std::ostream& os, const MarketDataLog& msg);

#endif