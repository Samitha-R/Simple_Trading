#ifndef MESSAGE_PARSER_H
#define MESSAGE_PARSER_H

#include "Message.h"

class ParseStatus
{
public:
    enum class Type {SUCCESS, PARSE_ERROR, TAG_READ_ERROR, TAG_VALUE_READ_ERROR, MESSAGE_NOT_COMPLETE, INCORRECT_TAG_VALUE};
protected:
    ParseStatus (Type type) : type_(type) {}
public:
    Type getType() const { return type_; }
private:
    Type type_;
};

class MesssageNotComplete : public ParseStatus
{
public:
    MesssageNotComplete() : ParseStatus(Type::MESSAGE_NOT_COMPLETE) {}
};

class ParseError : public ParseStatus
{
public:
    enum class ErrorType { TAG_READ, TAG_VALUE_READ, INCORRECT_TAG_VALUE, UNKNOWN };
public:
    ParseError() : ParseStatus(Type::PARSE_ERROR) {}
    void setErrorType(ErrorType type) { errortype_ = type; }
    void setTag(int tag) { tag_ = tag; }
    void setReadPosition(std::size_t pos) { readPos_ = pos; }
    ErrorType getErrorType() const { return errortype_; }
    int getTag() const { return tag_; }
    std::size_t getReadPosition() const { return readPos_; }
private:
    ErrorType errortype_ = ErrorType::UNKNOWN;
    int tag_ = -1;
    std::size_t readPos_ = -1;
};

class ParseSuccess : public ParseStatus
{
public:
    ParseSuccess() : ParseStatus(Type::SUCCESS) {}
    void setMessage(const MsgBase *message) { message_ = message; }
    const MsgBase&  getMessage() const { return *message_; }
private:
    const MsgBase* message_ = nullptr;
};

#endif