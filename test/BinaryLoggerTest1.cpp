#include "BinaryLogger.h"
#include "LogMessage.h"

int main()
{
    auto tm = std::chrono::system_clock::time_point(std::chrono::nanoseconds(1796889330688378363));
    BinaryLogger logger(LogConfig(), "system", 8);
    
    if (!logger.start())
        return 1;

    SessionCreated sessoinCreatedMsg(1, 4000, "localhost", tm);

    while (!logger.logMessage(sessoinCreatedMsg));

    SessionConnected sessionConnectedMsg(1, tm);

    while (!logger.logMessage(sessionConnectedMsg));

    SessionConnecting sessionConnectingMsg(1, tm);

    while (!logger.logMessage(sessionConnectingMsg));

    SessionDisconnected sessionDisconnectedMsg(1, tm);

    while (!logger.logMessage(sessionDisconnectedMsg));

    OutgoingSlotUnavailable outgoingSlotUnavailableMsg(1, tm);

    while (!logger.logMessage(outgoingSlotUnavailableMsg));

    MessageBuildingFailed messageBuildingFailedMsg(1, tm);

    while (!logger.logMessage(messageBuildingFailedMsg));

    ImidiateSessionClosed imidiateSessionClosedMsg(1, tm);

    while (!logger.logMessage(imidiateSessionClosedMsg));

    LogonSuccess logonSuccessMsg(1, tm);

    while (!logger.logMessage(logonSuccessMsg));

    LogonFailed logonFailedMsg(1, tm);

    while (!logger.logMessage(logonFailedMsg));

    LogonMessageSendingFailed logonMessageSendingFailedMsg(1, tm);

    while (!logger.logMessage(logonMessageSendingFailedMsg));

    InputRingBufferOverflow inputRingBufferOverflowMsg(1, tm);

    while (!logger.logMessage(inputRingBufferOverflowMsg));

    ParseError error;
    error.setErrorType(ParseError::ErrorType::TAG_READ);
    error.setTag(10);
    error.setReadPosition(10);
    MessageParseError messageParseErrorMsg(1, error, tm);

    while (!logger.logMessage(messageParseErrorMsg));

    HighMissingMessageCount highMissingMessageCountMsg(1, tm);

    while (!logger.logMessage(highMissingMessageCountMsg));

    InputMessageDoesNotFitInGapBuffer inputMessageDoesNotFitInGapBufferMsg(1, tm);

    while (!logger.logMessage(inputMessageDoesNotFitInGapBufferMsg));

    MarketDataRequestSendingFailed marketDataRequestSendingFailedMsg(1, tm);

    while (!logger.logMessage(marketDataRequestSendingFailedMsg));

    StringLog stringLogMsg("test log message", tm);

    while (!logger.logMessage(stringLogMsg));

    logger.stop();

    auto fileReader = logger.getLogFileReader("system_1.bin");

    if (!fileReader)
        return 1;

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;
    
        if (typeMsgPair.second != LogMessageType::SESSIION_CREATED)
            return 1;
    
        auto msg = static_cast<SessionCreated*>(typeMsgPair.first);

        if (*msg != sessoinCreatedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::SESSION_CONNECTED)
            return 1;

        auto msg = static_cast<SessionConnected*>(typeMsgPair.first);

        if (*msg != sessionConnectedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::SESSION_CONNECTING)
            return 1;

        auto msg = static_cast<SessionConnecting*>(typeMsgPair.first);

        if (*msg != sessionConnectingMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::SESSION_DISCONNECTED)
            return 1;

        auto msg = static_cast<SessionDisconnected*>(typeMsgPair.first);

        if (*msg != sessionDisconnectedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::OUTGOING_SLOT_UNAVAILABLE)
            return 1;

        auto msg = static_cast<OutgoingSlotUnavailable*>(typeMsgPair.first);

        if (*msg != outgoingSlotUnavailableMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::MESSAGE_BUILDING_FAILED)
            return 1;

        auto msg = static_cast<MessageBuildingFailed*>(typeMsgPair.first);

        if (*msg != messageBuildingFailedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::IMIDIATE_SESSION_CLOSED)
            return 1;

        auto msg = static_cast<ImidiateSessionClosed*>(typeMsgPair.first);

        if (*msg != imidiateSessionClosedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::LOGON_SUCCESS)
            return 1;

        auto msg = static_cast<LogonSuccess*>(typeMsgPair.first);

        if (*msg != logonSuccessMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::LOGON_FAILED)
            return 1;

        auto msg = static_cast<LogonFailed*>(typeMsgPair.first);

        if (*msg != logonFailedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::LOGON_MESSAGE_SENDING_FAILED)
            return 1;

        auto msg = static_cast<LogonMessageSendingFailed*>(typeMsgPair.first);

        if (*msg != logonMessageSendingFailedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::INPUT_RING_BUFFER_OVERFLOW)
            return 1;

        auto msg = static_cast<InputRingBufferOverflow*>(typeMsgPair.first);

        if (*msg != inputRingBufferOverflowMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::MESSAGE_PARSE_ERROR)
            return 1;

        auto msg = static_cast<MessageParseError*>(typeMsgPair.first);

        if (*msg != messageParseErrorMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::HIGH_MISSING_MESSAGE_COUNT)
            return 1;

        auto msg = static_cast<HighMissingMessageCount*>(typeMsgPair.first);

        if (*msg != highMissingMessageCountMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::INPUT_MESSAGE_DOES_NOT_FIT_IN_GAP_BUFFER)
            return 1;

        auto msg = static_cast<InputMessageDoesNotFitInGapBuffer*>(typeMsgPair.first);

        if (*msg != inputMessageDoesNotFitInGapBufferMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::MARKET_DATA_REUEST_SENDING_FAILED)
            return 1;

        auto msg = static_cast<MarketDataRequestSendingFailed*>(typeMsgPair.first);

        if (*msg != marketDataRequestSendingFailedMsg)
            return 1;
    }

    {
        auto typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (typeMsgPair.second != LogMessageType::STRING_MESSAGE)
            return 1;

        auto msg = static_cast<StringLog*>(typeMsgPair.first);

        if (*msg != stringLogMsg)
            return 1;
    }

    
    return 0;
}