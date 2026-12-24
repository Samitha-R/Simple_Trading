#include "BinaryLogger.h"
#include "LogMessage.h"


int main()
{
    auto tm = std::chrono::system_clock::time_point(std::chrono::nanoseconds(1796889330688378363));
    BinaryLogger logger(LogConfig(), "test2", 8, 2048, 2048);
    
    if (!logger.start())
        return 1;

    StringLog stringLogMsg("test log message", tm);

    for (int i = 0; i < 100; ) {
        
        if(!logger.logMessage(stringLogMsg))
            continue;

        ++i;
    }

    logger.stop();

    {
        auto fileReader = logger.getLogFileReader("test2_1.bin");

        if (!fileReader)
            return 1;

        auto msgCount  = 0;

        auto typeMsgPair = fileReader->getNextMessage();

        while (typeMsgPair.first) {

            if (typeMsgPair.second != LogMessageType::STRING_MESSAGE)
                return 1;

            auto msg = static_cast<StringLog*>(typeMsgPair.first);

            if (*msg != stringLogMsg)
                return 1;

            ++msgCount;
            typeMsgPair = fileReader->getNextMessage();
        }

        if (msgCount != 45)
            return 1;
    }


    {
        auto fileReader = logger.getLogFileReader("test2_2.bin");

        if (!fileReader)
            return 1;

        auto msgCount  = 0;

        auto typeMsgPair = fileReader->getNextMessage();

        while (typeMsgPair.first) {

            if (typeMsgPair.second != LogMessageType::STRING_MESSAGE)
                return 1;

            auto msg = static_cast<StringLog*>(typeMsgPair.first);

            if (*msg != stringLogMsg)
                return 1;

            ++msgCount;
            typeMsgPair = fileReader->getNextMessage();
        }

        if (msgCount != 45)
            return 1;
    }


    {
        auto fileReader = logger.getLogFileReader("test2_3.bin");

        if (!fileReader)
            return 1;

        auto msgCount  = 0;

        auto typeMsgPair = fileReader->getNextMessage();

        while (typeMsgPair.first) {

            if (typeMsgPair.second != LogMessageType::STRING_MESSAGE)
                return 1;

            auto msg = static_cast<StringLog*>(typeMsgPair.first);

            if (*msg != stringLogMsg)
                return 1;

            ++msgCount;
            typeMsgPair = fileReader->getNextMessage();
        }

        if (msgCount != 10)
            return 1;
    }

    return 0;
}