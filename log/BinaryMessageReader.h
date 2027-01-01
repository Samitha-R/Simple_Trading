#ifndef BINARY_MESSAGE_READER_H
#define BINARY_MESSAGE_READER_H

#include "LogMessage.h"

struct BinaryLogMessage
{
    constexpr static MessageLengthType maxDataSize_ = 1024;
    MessageLengthType dataSize_ = 0;
    char data_[maxDataSize_];

};

template<typename T> concept ValidLogMessage = requires {
    validateMessage(std::declval<T>());
};

template<typename T> constexpr bool validateMessage(const T &t)
{
   return (sizeof(T) <= BinaryLogMessage::maxDataSize_ &&
    std::is_trivially_copyable_v<T> &&
    std::is_standard_layout_v<T> &&
    offsetof(T, type_) == 0 &&
    std::is_same_v<decltype(t.type_), LogMessageType>);
}

class BinaryMessageReader 
{
protected:
    BinaryMessageReader() {}
    BinaryMessageReader(const BinaryMessageReader&) = delete;
    BinaryMessageReader& operator=(const BinaryMessageReader&) = delete;
public: 
    virtual ~BinaryMessageReader(){}
public:
    virtual void* getMesssage(char *memory, MessageLengthType length) const = 0;
    virtual std::unique_ptr<BinaryMessageReader> clone() const = 0;
};

template<typename T> class BinaryMessageReaderImpl : public BinaryMessageReader
{
public:
    BinaryMessageReaderImpl() : message_(new T()) { }
    BinaryMessageReaderImpl(const BinaryMessageReaderImpl&) = delete;
    BinaryMessageReaderImpl& operator=(const BinaryMessageReaderImpl&) = delete;
public:
    virtual ~BinaryMessageReaderImpl(){}

    virtual std::unique_ptr<BinaryMessageReader> clone() const override 
    {

        return std::unique_ptr<BinaryMessageReader>(new  BinaryMessageReaderImpl<T>());
    }

    virtual void* getMesssage(char *memory, MessageLengthType length) const override {
        std::memcpy(message_.get(), memory, length);
        return message_.get();
    }
private:
    std::unique_ptr<T> message_;
};

template<> class BinaryMessageReaderImpl<StringLog> : public BinaryMessageReader
{
public:
    BinaryMessageReaderImpl() : message_(new StringLog()) { }
    BinaryMessageReaderImpl(const BinaryMessageReaderImpl&) = delete;
    BinaryMessageReaderImpl& operator=(const BinaryMessageReaderImpl&) = delete;
public:
    virtual ~BinaryMessageReaderImpl(){}

    virtual std::unique_ptr<BinaryMessageReader> clone() const override 
    {

        return std::unique_ptr<BinaryMessageReader>(new  BinaryMessageReaderImpl<StringLog>());
    }

    virtual void* getMesssage(char *memory, MessageLengthType length) const override
    {
        std::memcpy(&message_->type_ , memory, sizeof(message_->type_));
        memory += sizeof(message_->type_);
        std::memcpy(&message_->time_ , memory, sizeof(message_->time_));
        memory += sizeof(message_->time_);
        std::memcpy(&message_->msgSize_ , memory, sizeof(message_->msgSize_));
        memory += sizeof(message_->msgSize_);
        std::memcpy(message_->message_, memory, message_->msgSize_);
        return message_.get();
    }
private:
    std::unique_ptr<StringLog> message_;
};

template<> class BinaryMessageReaderImpl<SnapshotLog> : public BinaryMessageReader
{
public:
    BinaryMessageReaderImpl() : message_(new SnapshotLog()) { }
    BinaryMessageReaderImpl(const BinaryMessageReaderImpl&) = delete;
    BinaryMessageReaderImpl& operator=(const BinaryMessageReaderImpl&) = delete;
public:
    virtual ~BinaryMessageReaderImpl(){}

    virtual std::unique_ptr<BinaryMessageReader> clone() const override
    {
        return std::unique_ptr<BinaryMessageReader>(new BinaryMessageReaderImpl<SnapshotLog>());
    }

    virtual void* getMesssage(char *memory, MessageLengthType length) const override
    {
        std::memcpy(&message_->type_, memory, sizeof(message_->type_));
        memory += sizeof(message_->type_);
        std::memcpy(&message_->time_, memory, sizeof(message_->time_));
        memory += sizeof(message_->time_);
        std::memcpy(&message_->id_, memory, sizeof(message_->id_));
        memory += sizeof(message_->id_);
        std::memcpy(&message_->msgSeqNum_, memory, sizeof(message_->msgSeqNum_));
        memory += sizeof(message_->msgSeqNum_);
        std::memcpy(&message_->messageTime_, memory, sizeof(message_->messageTime_));
        memory += sizeof(message_->messageTime_);
        std::memcpy(&message_->reqID_, memory, sizeof(message_->reqID_));
        memory += sizeof(message_->reqID_);
        std::memcpy(&message_->totEntries_, memory, sizeof(message_->totEntries_));
        memory += sizeof(message_->totEntries_);
        std::memcpy(&message_->loggedEntries_, memory, sizeof(message_->loggedEntries_));
        memory += sizeof(message_->loggedEntries_);
        std::memcpy(message_->marketData_.data(), memory, sizeof(MarketUpdate) * message_->loggedEntries_);
        return message_.get();
    }
private:
    std::unique_ptr<SnapshotLog> message_;
};

template<> class BinaryMessageReaderImpl<MarketDataLog> : public BinaryMessageReader
{
public:
    BinaryMessageReaderImpl() : message_(new MarketDataLog()) { }
    BinaryMessageReaderImpl(const BinaryMessageReaderImpl&) = delete;
    BinaryMessageReaderImpl& operator=(const BinaryMessageReaderImpl&) = delete;
public:
    virtual ~BinaryMessageReaderImpl(){}

    virtual std::unique_ptr<BinaryMessageReader> clone() const override
    {
        return std::unique_ptr<BinaryMessageReader>(new BinaryMessageReaderImpl<MarketDataLog>());
    }

    virtual void* getMesssage(char *memory, MessageLengthType length) const override
    {
        std::memcpy(&message_->type_, memory, sizeof(message_->type_));
        memory += sizeof(message_->type_);
        std::memcpy(&message_->time_, memory, sizeof(message_->time_));
        memory += sizeof(message_->time_);
        std::memcpy(&message_->id_, memory, sizeof(message_->id_));
        memory += sizeof(message_->id_);
        std::memcpy(&message_->msgSeqNum_, memory, sizeof(message_->msgSeqNum_));
        memory += sizeof(message_->msgSeqNum_);
        std::memcpy(&message_->messageTime_, memory, sizeof(message_->messageTime_));
        memory += sizeof(message_->messageTime_);
        std::memcpy(&message_->reqID_, memory, sizeof(message_->reqID_));
        memory += sizeof(message_->reqID_);
        std::memcpy(&message_->totEntries_, memory, sizeof(message_->totEntries_));
        memory += sizeof(message_->totEntries_);
        std::memcpy(&message_->loggedEntries_, memory, sizeof(message_->loggedEntries_));
        memory += sizeof(message_->loggedEntries_);
        std::memcpy(message_->marketData_.data(), memory, sizeof(MarketUpdate) * message_->loggedEntries_);
        return message_.get();
    }
private:
    std::unique_ptr<MarketDataLog> message_;
};

template<> class BinaryMessageReaderImpl<MessageParseError> : public BinaryMessageReader
{
public:
    BinaryMessageReaderImpl() : message_(new MessageParseError()) { }
    BinaryMessageReaderImpl(const BinaryMessageReaderImpl&) = delete;
    BinaryMessageReaderImpl& operator=(const BinaryMessageReaderImpl&) = delete;
public:
    virtual ~BinaryMessageReaderImpl(){}

    virtual std::unique_ptr<BinaryMessageReader> clone() const override
    {
        return std::unique_ptr<BinaryMessageReader>(new BinaryMessageReaderImpl<MessageParseError>());
    }

    virtual void* getMesssage(char *memory, MessageLengthType length) const override
    {
        std::memcpy(&message_->type_, memory, sizeof(message_->type_));
        memory += sizeof(message_->type_);
        std::memcpy(&message_->time_, memory, sizeof(message_->time_));
        memory += sizeof(message_->time_);
        std::memcpy(&message_->id_, memory, sizeof(message_->id_));
        memory += sizeof(message_->id_);
        std::memcpy(&message_->errorType_, memory, sizeof(message_->errorType_));
        memory += sizeof(message_->errorType_);
        std::memcpy(&message_->errorPosition_, memory, sizeof(message_->errorPosition_));
        memory += sizeof(message_->errorPosition_);
        std::memcpy(&message_->messageSize_, memory, sizeof(message_->messageSize_));
        memory += sizeof(message_->messageSize_);
        std::memcpy(message_->message_.data(), memory, message_->messageSize_);
        return message_.get();
    }
private:
    std::unique_ptr<MessageParseError> message_;
};

#endif