#include "FixMessageBuilder.h"
#include "Message.h"
#include "FixTags.h"

int main()
{
    TradeSymbols symbols;
    symbols.addSymbol("AAPL");
    auto tm = std::chrono::system_clock::time_point(std::chrono::nanoseconds(1796889330688378363));
    Fix::MessageBuilder mdBuilder(symbols, 2048, 1000000000, Fix::TimeStampAccuracy::MICRO);
    mdBuilder.setTestModeTime(tm);

    {
        LogonMessage logon;
        logon.setUserName("USERNAME");
        logon.setPassWord("PASSWORD");
        logon.setHeartBeatInterval(15);
        logon.setResetSeqNumFlag(ResetSeqNumFlag::NO);
        OutMessage outMessage;
        mdBuilder.addDataToOutMsg(logon, outMessage, "CLIENT", "BROKER");
        mdBuilder.finalizeOutMessage(outMessage, 1);
        char expectedFixMessage[] = "8=FIX.4.49=011135=A49=CLIENT56=BROKER34=000000000152=20261210-07:55:30.688378553=USERNAME554=PASSWORD141=N98=0108=1510=230";

        if(strcmp(outMessage.buffer_.data(), expectedFixMessage))
            return 1;
    }

    {
        HeartBeatMessage heartBeat;
        heartBeat.getTestID() = {"TESTID\0"};
        OutMessage outMessage;
        mdBuilder.addDataToOutMsg(heartBeat, outMessage, "CLIENT", "BROKER");
        mdBuilder.finalizeOutMessage(outMessage, 2);

        char expectedFixMessage[] = "8=FIX.4.49=007835=049=CLIENT56=BROKER34=000000000252=20261210-07:55:30.688378112=TESTID10=185";

        if(strcmp(outMessage.buffer_.data(), expectedFixMessage))
            return 1;
    }

    {
        MarketDataRequestMessage marketDataRequest;
        marketDataRequest.setRequestID(1);
        marketDataRequest.addSymbol(symbols.getSymbolID("AAPL"));
        marketDataRequest.addEntryType(EntryType::BID);
        marketDataRequest.addEntryType(EntryType::OFFER);
        marketDataRequest.addEntryType(EntryType::TRADE);
        marketDataRequest.setSubscriptionType(SubscriptionRequestType::SNAPSHOT_AND_UPDATE);
        marketDataRequest.setUpdateType(UpdateType::INCREMENTAL_REFRESH);

        OutMessage outMessage;
        mdBuilder.addDataToOutMsg(marketDataRequest, outMessage, "CLIENT", "BROKER");
        mdBuilder.finalizeOutMessage(outMessage, 2);

        char expectedFixMessage[] = "8=FIX.4.49=012935=V49=CLIENT56=BROKER34=000000000252=20261210-07:55:30.688378262=1263=1264=0265=1146=155=AAPL267=3269=0269=1269=210=118";

        if(strcmp(outMessage.buffer_.data(), expectedFixMessage))
            return 1;

    }

    {
        NewOrderSingleMessage order(1, 0, OrderSide::BUY, tm, 1, Price(100000), OrderType::LIMIT, TimeInForce::GOOD_TILL_CANCEL);
        OutMessage outMessage;
        mdBuilder.addDataToOutMsg(order, outMessage, "CLIENT", "BROKER");
        mdBuilder.finalizeOutMessage(outMessage, 1);
        char expectedFixMessage[] = "8=FIX.4.49=013935=D49=CLIENT56=BROKER34=000000000152=20261210-07:55:30.68837811=155=AAPL54=160=20261210-07:55:30.68837838=144=10.000040=259=110=151";

        if(strcmp(outMessage.buffer_.data(), expectedFixMessage))
            return 1;
    }

    {
        OrderReplaceMessage order(2, 1, "order1", 0, OrderSide::BUY, tm, 1, 1000000, OrderType::LIMIT, TimeInForce::GOOD_TILL_CANCEL);
        OutMessage outMessage;
        mdBuilder.addDataToOutMsg(order, outMessage, "CLIENT", "BROKER");
        mdBuilder.finalizeOutMessage(outMessage, 1);
        char expectedFixMessage[] = "8=FIX.4.49=015035=G49=CLIENT56=BROKER34=000000000152=20261210-07:55:30.68837811=241=137=order155=AAPL54=160=20261210-07:55:30.68837838=144=100.000059=110=185";

        if (strcmp(outMessage.buffer_.data(), expectedFixMessage))
            return 1;
    }

    {
        OrderCancelMessage order(2, 1, "order1", 0, OrderSide::BUY, 1, tm);
        OutMessage outMessage;
        mdBuilder.addDataToOutMsg(order, outMessage, "CLIENT", "BROKER");
        mdBuilder.finalizeOutMessage(outMessage, 1);
        char expectedFixMessage[] = "8=FIX.4.49=013335=F49=CLIENT56=BROKER34=000000000152=20261210-07:55:30.68837811=241=137=order155=AAPL54=160=20261210-07:55:30.68837838=110=183";

        if (strcmp(outMessage.buffer_.data(), expectedFixMessage))
            return 1;
    }

    {
        LogoutMessage logout;
        logout.getReason() = {"INTERNAL ERROR\0"};
        OutMessage outMessage;
        mdBuilder.addDataToOutMsg(logout, outMessage, "CLIENT", "BROKER");
        mdBuilder.finalizeOutMessage(outMessage, 2);
        char expectedFixMessage[] = "8=FIX.4.49=008535=549=CLIENT56=BROKER34=000000000252=20261210-07:55:30.68837858=INTERNAL ERROR10=207";

        if (strcmp(outMessage.buffer_.data(), expectedFixMessage))
            return 1;
            
    }

    return 0;
}