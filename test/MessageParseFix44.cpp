#include <fcntl.h>
#include <vector>
#include <cstdio>
#include <cstring>
#include "StrategyEngine.h"
#include "BinaryLogger.h"
#include "FixMessageParser.h"
#include "FixMessageBuilder.h"
#include "Gateway.h"
#include "FeedHandler.h"
#include "Decimal.h"
#include "BrokerProfile.h"
#include "ExecutionEngine.h"
#include "MeanReversion.h"

int main() {

    TradeSymbols symbols;
    symbols.addSymbol("AAPL");

    Fix::FixMessageParser mdParser(symbols, {symbols.getSymbolID("AAPL")});

    {
        char logon[128] = "8=FIX.4.49=6735=A34=149=BROKER56=CLIENT52=20260318-10:15:23.45698=0108=3010=136";
        auto &hst = mdParser.parseHeader(logon, 0, 89, 127);

        if (hst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& hsuccess = static_cast<const ParseSuccess&>(hst);
        auto& msg = hsuccess.getMessage();
        auto& header = static_cast<const MessageHeader&>(msg);

        MessageHeader expectedHeader;
        expectedHeader.setProtocol(MessageProtocol::FIX44);
        expectedHeader.setMessageSeqNum(1);
        expectedHeader.getSenderCompID() = {"BROKER\0"};
        expectedHeader.getTargetCompID() = {"CLIENT\0"};
        expectedHeader.setTimeStamp(1773828923456000000);
        expectedHeader.setTotalMsgSize(89);
        expectedHeader.setBodyType(MessageType::LOGON);

        if (header != expectedHeader) {
            return 1;
        }
            
        auto& bst = mdParser.parseBody();

        if (bst.getType() != ParseStatus::Type::SUCCESS)
            return 1;
            
        auto& bsuccess = static_cast<const ParseSuccess&>(bst);
        auto& body = bsuccess.getMessage();
        auto& logonMsg = static_cast<const LogonMessage&>(body);

        LogonMessage expectedLogon;
        expectedLogon.setEncryptMethod(0);
        expectedLogon.setHeartBeatInterval(30);
        expectedLogon.setProtocol(MessageProtocol::FIX44);

        if (expectedLogon != logonMsg)
            return 1;
    }
    
    {
        char heartBeat[128] = "8=FIX.4.49=6435=034=249=BROKER56=CLIENT52=20260318-10:30:00.000112=TEST10=087";
        auto &hst = mdParser.parseHeader(heartBeat, 0, 86, 127);
        if (hst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& hsuccess = static_cast<const ParseSuccess&>(hst);
        auto& msg = hsuccess.getMessage();
        auto& header = static_cast<const MessageHeader&>(msg);

        MessageHeader expectedHeader;
        expectedHeader.setProtocol(MessageProtocol::FIX44);
        expectedHeader.setMessageSeqNum(2);
        expectedHeader.getSenderCompID() = {"BROKER\0"};
        expectedHeader.getTargetCompID() = {"CLIENT\0"};
        expectedHeader.setTimeStamp(1773829800000000000);
        expectedHeader.setTotalMsgSize(77);
        expectedHeader.setBodyType(MessageType::HEART_BEAT);
        
        if (header != expectedHeader) {
            return 1;
        }

        auto& bst = mdParser.parseBody();

        if (bst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& bsuccess = static_cast<const ParseSuccess&>(bst);
        auto& body = bsuccess.getMessage();
        auto& heartBeatMsg = static_cast<const HeartBeatMessage&>(body);

        HeartBeatMessage expectedHeartBeat;
        expectedHeartBeat.setProtocol(MessageProtocol::FIX44);
        expectedHeartBeat.getTestID() = {"TEST\0"};

        if (expectedHeartBeat != heartBeatMsg)
            return 1;

    }

    {
        char logout[128] = "8=FIX.4.49=7335=534=349=BROKER56=CLIENT52=20260318-10:45:00.00058=Logout message10=123";
        auto &hst = mdParser.parseHeader(logout, 0, 95, 127);

        if (hst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& hsuccess = static_cast<const ParseSuccess&>(hst);
        auto& msg = hsuccess.getMessage();
        auto& header = static_cast<const MessageHeader&>(msg);

        MessageHeader expectedHeader;
        expectedHeader.setProtocol(MessageProtocol::FIX44);
        expectedHeader.setMessageSeqNum(3);
        expectedHeader.getSenderCompID() = {"BROKER\0"};
        expectedHeader.getTargetCompID() = {"CLIENT\0"};
        expectedHeader.setTimeStamp(1773830700000000000);
        expectedHeader.setTotalMsgSize(96);
        expectedHeader.setBodyType(MessageType::LOGOUT);
        
        if (header != expectedHeader) {
            return 1;
        }

        auto& bst = mdParser.parseBody();

        if (bst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& bsuccess = static_cast<const ParseSuccess&>(bst);
        auto& body = bsuccess.getMessage();
        auto& logoutMsg = static_cast<const LogoutMessage&>(body);

        LogoutMessage expectedLogout;
        expectedLogout.setProtocol(MessageProtocol::FIX44);
        expectedLogout.getReason() = {"Logout message\0"};

        if (expectedLogout != logoutMsg)
            return 1;
    }

    {
        char marketData[256] = "8=FIX.4.49=14535=X34=10249=BROKER56=CLIENT52=20260310-09:30:15.123268=2279=0269=055=AAPL270=190.40271=500290=1279=0269=255=AAPL31=190.4032=10010=098";
        auto &hst = mdParser.parseHeader(marketData, 0, 168, 255);

        if (hst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& hsuccess = static_cast<const ParseSuccess&>(hst);
        auto& msg = hsuccess.getMessage();
        auto& header = static_cast<const MessageHeader&>(msg);

        MessageHeader expectedHeader;
        expectedHeader.setProtocol(MessageProtocol::FIX44);
        expectedHeader.setMessageSeqNum(102);
        expectedHeader.getSenderCompID() = {"BROKER\0"};
        expectedHeader.getTargetCompID() = {"CLIENT\0"};
        expectedHeader.setTimeStamp(1773580215123000000);
        expectedHeader.setTotalMsgSize(168);
        expectedHeader.setBodyType(MessageType::MARKET_DATA);

        if (header != expectedHeader) {
            return 1;
        }

        auto& bst = mdParser.parseBody();

        if (bst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& bsuccess = static_cast<const ParseSuccess&>(bst);
        auto& body = bsuccess.getMessage();
        auto& marketDataMsg = static_cast<const MarketDataMessage&>(body);

        MarketDataMessage expectedMarketData(symbols.getNumSymbols(), {symbols.getSymbolID("AAPL")});
        expectedMarketData.setProtocol(MessageProtocol::FIX44);

        MarketUpdate update1;
        update1.setSymbolID(symbols.getSymbolID("AAPL"));
        update1.setUpdateAction(UpdateAction::NEW);
        update1.setEntryType(EntryType::BID);
        update1.setPrice(1904000);
        update1.setVolume(500);
        update1.setPosition(1);
        update1.setTimestamp(header.getTimeStamp());
        update1.setUpdateSeqNum(102);
        expectedMarketData.addMarketData(update1);

        MarketUpdate update2;
        update2.setSymbolID(symbols.getSymbolID("AAPL"));
        update2.setUpdateAction(UpdateAction::NEW);
        update2.setEntryType(EntryType::TRADE);
        update2.setPrice(1904000);
        update2.setVolume(100);
        update2.setTimestamp(header.getTimeStamp());
        update2.setUpdateSeqNum(102);
        expectedMarketData.addMarketData(update2);

        if (expectedMarketData != marketDataMsg)
            return 1;

    }

    {
        char snapshot[256] = "8=FIX.4.49=21035=W49=BROKER56=CLIENT34=002352=20260621-12:30:01.10555=AAPL262=183=884320268=4269=0270=420.10271=50290=1269=0270=420.05271=120290=2269=1270=420.15271=80290=1269=1270=420.20271=210290=210=166";
        auto &hst = mdParser.parseHeader(snapshot, 0, 233, 255);

        if (hst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& hsuccess = static_cast<const ParseSuccess&>(hst);
        auto& msg = hsuccess.getMessage();
        auto& header = static_cast<const MessageHeader&>(msg);

        MessageHeader expectedHeader;
        expectedHeader.setProtocol(MessageProtocol::FIX44);
        expectedHeader.setMessageSeqNum(102);
        expectedHeader.getSenderCompID() = {"BROKER\0"};
        expectedHeader.getTargetCompID() = {"CLIENT\0"};
        expectedHeader.setTimeStamp(1782045001105000000);
        expectedHeader.setTotalMsgSize(233);
        expectedHeader.setBodyType(MessageType::SNAPSHOT);

        if (header != expectedHeader) {
            return 1;
        }

        auto& bst = mdParser.parseBody();
        
        if (bst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        SnapshotMessage expectedSnapShot;
        expectedSnapShot.setProtocol(MessageProtocol::FIX44);
        expectedSnapShot.setReqID(1);
        expectedSnapShot.setSymbolID(symbols.getSymbolID("AAPL"));

        MarketUpdate entry1;
        entry1.setEntryType(EntryType::BID);
        entry1.setPrice(4201000);
        entry1.setVolume(50);
        entry1.setPosition(1);
        entry1.setSymbolID(symbols.getSymbolID("AAPL"));
        entry1.setTimestamp(header.getTimeStamp());
        entry1.setRptSeq(884320);
        expectedSnapShot.addSnapshotEntry(entry1);

        MarketUpdate entry2;
        entry2.setEntryType(EntryType::BID);
        entry2.setPrice(4200500);
        entry2.setVolume(120);
        entry2.setPosition(2);
        entry2.setSymbolID(symbols.getSymbolID("AAPL"));
        entry2.setTimestamp(header.getTimeStamp());
        entry2.setRptSeq(884320);
        expectedSnapShot.addSnapshotEntry(entry2);

        MarketUpdate entry3;
        entry3.setEntryType(EntryType::OFFER);
        entry3.setPrice(4201500);
        entry3.setVolume(80);
        entry3.setPosition(1);
        entry3.setSymbolID(symbols.getSymbolID("AAPL"));
        entry3.setTimestamp(header.getTimeStamp());
        entry3.setRptSeq(884320);
        expectedSnapShot.addSnapshotEntry(entry3);

        MarketUpdate entry4;
        entry4.setEntryType(EntryType::OFFER);
        entry4.setPrice(4202000);
        entry4.setVolume(210);
        entry4.setPosition(2);
        entry4.setSymbolID(symbols.getSymbolID("AAPL"));
        entry4.setTimestamp(header.getTimeStamp());
        entry4.setRptSeq(884320);
        expectedSnapShot.addSnapshotEntry(entry4);

        auto& bsuccess = static_cast<const ParseSuccess&>(bst);
        auto& body = bsuccess.getMessage();
        auto& snapshotMsg = static_cast<const SnapshotMessage&>(body);

        if (expectedSnapShot != snapshotMsg)
            return 1;

    }

    {
        char executionReport[256] = "8=FIX.4.49=17335=849=BROKER56=CLIENT34=20152=20261026-06:40:14.10237=BROKER_ORD_998811=117=EXEC_20261026_001150=139=155=AAPL54=138=10014=40151=6031=10.000032=406=10.000010=015";
        auto &hst = mdParser.parseHeader(executionReport, 0, 196, 255);

        if (hst.getType() != ParseStatus::Type::SUCCESS)
            return 1;
        
        auto& hsuccess = static_cast<const ParseSuccess&>(hst);
        auto& msg = hsuccess.getMessage();
        auto& header = static_cast<const MessageHeader&>(msg);
        MessageHeader expectedHeader;
        expectedHeader.setProtocol(MessageProtocol::FIX44);
        expectedHeader.setMessageSeqNum(201);
        expectedHeader.getSenderCompID() = {"BROKER\0"};
        expectedHeader.getTargetCompID() = {"CLIENT\0"};
        expectedHeader.setTimeStamp(1773828923456000000);
        expectedHeader.setTotalMsgSize(196);
        expectedHeader.setBodyType(MessageType::EXECUTION_REPORT);

        if (header != expectedHeader) {
            return 1;
        }

        auto& bst = mdParser.parseBody();

        if (bst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& bsuccess = static_cast<const ParseSuccess&>(bst);
        auto& body = bsuccess.getMessage();
        auto& executionReportMsg = static_cast<const ExecutionReportMessage&>(body);

        ExecutionReportMessage expectedExecutionReport;
        expectedExecutionReport.setProtocol(MessageProtocol::FIX44);
        expectedExecutionReport.setClientOrderID(1);
        expectedExecutionReport.setOriginalClientOrderID(0);
        expectedExecutionReport.getBrokerOrderId() = {"BROKER_ORD_9988\0"};
        expectedExecutionReport.getExecId() = {"EXEC_20261026_001\0"};
        expectedExecutionReport.setExecType(ExecType::TRADE);
        expectedExecutionReport.setOrderStatus(OrderStatus::PARTIALLY_FILLED);
        expectedExecutionReport.setSymbolID(symbols.getSymbolID("AAPL"));
        expectedExecutionReport.setSide(OrderSide::BUY);
        expectedExecutionReport.setVolume(100);
        expectedExecutionReport.setCumVolume(40);
        expectedExecutionReport.setRemainingVolume(60);
        expectedExecutionReport.setLastQuantity(40);
        expectedExecutionReport.setLastPrice(100000);
        expectedExecutionReport.setAvgPrice(100000);

        if (expectedExecutionReport != executionReportMsg)
            return 1;
        

    }

    {
        char orderCancelReject[256] = "8=FIX.4.49=012935=949=BROKER56=CLIENT34=001352=20261101-08:00:00.11037=BRKR_9911=241=139=0434=2102=058=Too late to cancel or replace10=158";
        auto &hst = mdParser.parseHeader(orderCancelReject, 0, 153, 255);

        if (hst.getType() != ParseStatus::Type::SUCCESS)
            return 1;

        auto& hsuccess = static_cast<const ParseSuccess&>(hst);
        auto& msg = hsuccess.getMessage();
        auto& header = static_cast<const MessageHeader&>(msg);

        MessageHeader expectedHeader;
        expectedHeader.setProtocol(MessageProtocol::FIX44);
        expectedHeader.setMessageSeqNum(13);
        expectedHeader.getSenderCompID() = {"BROKER\0"};
        expectedHeader.getTargetCompID() = {"CLIENT\0"};
        expectedHeader.setTimeStamp(1793520000110000000);
        expectedHeader.setTotalMsgSize(196);
        expectedHeader.setBodyType(MessageType::ORDER_CANCEL_REJECT);

        if (header != expectedHeader) {
            return 1;
        }

        auto& bst = mdParser.parseBody();

        if (bst.getType() != ParseStatus::Type::SUCCESS)
            return 1;
        
        auto& bsuccess = static_cast<const ParseSuccess&>(bst);
        auto& body = bsuccess.getMessage();
        auto& orderCancelRejectMsg = static_cast<const OrderCancelRejectMessage&>(body);

        OrderCancelRejectMessage expectedOrderCancelReject;
        expectedOrderCancelReject.setProtocol(MessageProtocol::FIX44);
        expectedOrderCancelReject.setClientOrderID(2);
        expectedOrderCancelReject.setOriginalClientOrderID(1);
        expectedOrderCancelReject.getOriginalBrokerOrderID() = {"BRKR_99\0"};
        expectedOrderCancelReject.setOrderStatus(OrderStatus::NEW);
        expectedOrderCancelReject.setResponseTo(CxlRejResponseTo::ORDER_REPLACE);
        expectedOrderCancelReject.setReason(CxlRejReason::TOO_LATE);
        expectedOrderCancelReject.getText() = {"Too late to cancel or replace\0"};

        if (orderCancelRejectMsg != expectedOrderCancelReject)
            return 1;

    }

    return 0;
}