#ifndef LOG_MESSAGE_H
#define LOG_MESSAGE_H

#include <string>
#include <cstring>
#include <cstdint>
#include <memory>
#include <chrono>
#include "TypeDef.h"
 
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
    FILE_END,
    COUNT
};

using MessageLengthType = std::size_t;

class SessionCreated
{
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

class MessageParseError
{
public:
    MessageParseError() = default;
    MessageParseError(SessionIDType id, std::chrono::system_clock::time_point time = std::chrono::system_clock::now()) : time_(std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count()), id_(id) {}
    bool operator==(const MessageParseError& other) const = default;
    LogMessageType getType() const { return type_; }
    TimeStamp getTimeStamp() const { return time_; }
    SessionIDType getSessionID() const { return id_; }
private:
    LogMessageType type_ = LogMessageType::MESSAGE_PARSE_ERROR;
    TimeStamp time_ = 0;
    SessionIDType id_ = 0;
};

class HighMissingMessageCount
{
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
public:
    FileEndLog() = default;
    bool operator==(const FileEndLog& other) const = default;
    LogMessageType getType() const { return type_; }
private:
    LogMessageType type_ = LogMessageType::FILE_END;
};

template<typename T> class BinaryMessageReaderImpl;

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

#endif