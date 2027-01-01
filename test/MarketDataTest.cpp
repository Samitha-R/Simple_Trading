#include <quickfix/Application.h>
#include <quickfix/Session.h>
#include <quickfix/SessionSettings.h>
#include <quickfix/FileStore.h>
#include <quickfix/FileLog.h>
#include <quickfix/Log.h>
#include <quickfix/SocketAcceptor.h>
#include <quickfix/fix44/MarketDataSnapshotFullRefresh.h>
#include <quickfix/fix44/MarketDataRequest.h>
#include <quickfix/fix44/MarketDataIncrementalRefresh.h>
#include <quickfix/MessageCracker.h>
#include <quickfix/FixValues.h>

#include <atomic>
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <sys/wait.h>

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

#include <cstdint>
#include <vector>

enum class MarketDataType : std::uint8_t {
    Buy,   // Bid level
    Ask,   // Ask level
    Trade  // Print / execution
};

enum class UpdateAct : std::uint8_t {
    New,     // Insert new price level or trade print
    Change,  // Modify quantity at existing price level
    Delete   // Remove price level
};

struct MarketData {
    std::string symbol_;
    std::int64_t price_cents{0}; // e.g., 599 == 5.99
    std::uint32_t quantity{0};
    MarketDataType type{MarketDataType::Buy};
    UpdateAct action{UpdateAct::New};
};

struct Message {
    std::size_t updateSeq_ = 0;
    std::uint64_t timestamp_ns{0};
    std::vector<MarketData> entries;
};

class Recipient
{
public:
    Recipient(const std::set<std::string>& sym, const FIX::SessionID& session, const FIX::MDReqID& reqId)
        : symbols(sym), activeSession(session), reqId(reqId) {}
    const std::set<std::string>& getSymbols() const { return symbols; }
    const FIX::SessionID& getSession() const { return activeSession; }
    FIX::MDReqID getReqId() const { return reqId; }
    void invalidateSession() { activeSession = FIX::SessionID(); }
    bool isSessoinValid() {  return activeSession != FIX::SessionID(); }
private:
    std::set<std::string> symbols;
    FIX::SessionID activeSession;
    FIX::MDReqID reqId;
public:
    int nextId = 0;
};

class MarketDataApp : public FIX::Application , public FIX::MessageCracker
{
public:
    MarketDataApp()  { recipients_.reserve(20); }
    void sendUpdate();
    bool getSymbolList(std::set<std::string>& list,  const FIX44::MarketDataRequest& msg);
    void sendSnapShot(const std::set<std::string> &symbols, const FIX::SessionID& sessionID, FIX::MDReqID reqId);

    void onCreate(const FIX::SessionID& sessionID) override {
        std::cout << "Session created: " << sessionID << "\n";
    }

    void onLogon(const FIX::SessionID& sessionID) override {
        std::cout << "Client logged on: " << sessionID << "\n";
    }

    void onLogout(const FIX::SessionID& sessionID) override {
        std::unique_lock l(mutex_);
        for (auto& r : recipients_) {
            if (r.getSession() == sessionID) {
                r.invalidateSession();
            }
        }
        std::cout << "Client logged out: " << sessionID << "\n";
    }

    void toAdmin(FIX::Message&, const FIX::SessionID&) override {}
    void fromAdmin(const FIX::Message&, const FIX::SessionID&) override {}
    void toApp(FIX::Message&, const FIX::SessionID&) override {}

    void fromApp(const FIX::Message& message, const FIX::SessionID& sessionID) override {
        crack(message, sessionID);
    }

    void onMessage(const FIX44::MarketDataRequest& msg, const FIX::SessionID& sessionID) override;

    void startUpdate() {

        if (sendUpdate_)
            return;

        sendUpdate_ = true;
        updateThread_ = std::jthread(&MarketDataApp::sendUpdate, this);

    }

    void stopUpdate() {
        sendUpdate_ = false;

        if (updateThread_.joinable())
            updateThread_.join();
    }

private:
    std::mutex mutex_;
    std::vector<Recipient> recipients_;
    std::set<std::string> symbols_ = {"AAPL"};
    std::jthread updateThread_;
    std::atomic<bool> sendUpdate_ = false;
    Message snapshot_ =         {1, 1'000'000'000ULL, {
            {"AAPL", 599, 40, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 598, 35, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 597, 30, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 596, 20, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 600, 34, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 601, 30, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 602, 27, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 603, 26, MarketDataType::Ask,   UpdateAct::New},
        }};

        std::vector<Message> data_ =  {

        // 2: Mild drift down
        {2, 1'000'100'000ULL, {
            {"AAPL", 595, 42, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 599, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 598, 25, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 597, 31, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 600, 20, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 3: Pullback toward 5.90
        {3, 1'000'200'000ULL, {
            {"AAPL", 590, 50, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 598, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 595, 38, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 592, 28, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 597, 22, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 4: Selling pressure (5.82)
        {4, 1'000'300'000ULL, {
            {"AAPL", 582, 55, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 595, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 590, 40, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 585, 22, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 592, 18, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 5: Oversold setup (5.72)
        {5, 1'000'400'000ULL, {
            {"AAPL", 572, 65, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 590, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 582, 45, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 576, 18, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 585, 15, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 6: Capitulation / buy zone (5.64)
        {6, 1'000'500'000ULL, {
            {"AAPL", 564, 80, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 582, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 572, 50, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 568, 15, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 576, 14, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 7: Local trough / entry signal (5.60)
        {7, 1'000'600'000ULL, {
            {"AAPL", 560, 95, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 572, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 564, 60, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 565, 14, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 568, 0,  MarketDataType::Ask,   UpdateAct::Delete},
        }},
        // 8: Bid absorption (5.61 takes over best bid)
        {8, 1'000'700'000ULL, {
            {"AAPL", 561, 85, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 560, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 564, 48, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 566, 20, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 565, 12, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 9: Reversion starts (5.74)
        {9, 1'000'800'000ULL, {
            {"AAPL", 574, 60, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 564, 38, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 578, 26, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 566, 18, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 10: Reversion / exit zone (5.88)
        {10, 1'000'900'000ULL, {
            {"AAPL", 588, 48, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 574, 40, MarketDataType::Buy,   UpdateAct::Change},
            {"AAPL", 592, 32, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 578, 24, MarketDataType::Ask,   UpdateAct::Change},
        }},
        // 11: Reset back to baseline (clears cycle 1, seeds 5.99 / 6.00)
        {11, 1'001'000'000ULL, {
            {"AAPL", 588, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 574, 0,  MarketDataType::Buy,   UpdateAct::Delete},
            {"AAPL", 592, 0,  MarketDataType::Ask,   UpdateAct::Delete},
            {"AAPL", 578, 0,  MarketDataType::Ask,   UpdateAct::Delete},
            {"AAPL", 599, 40, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 598, 35, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 597, 30, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 596, 20, MarketDataType::Buy,   UpdateAct::New},
            {"AAPL", 600, 34, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 601, 30, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 602, 27, MarketDataType::Ask,   UpdateAct::New},
            {"AAPL", 603, 26, MarketDataType::Ask,   UpdateAct::New},
        }},
    };
};

void MarketDataApp::sendUpdate()
{
    while (sendUpdate_) {

        int size = 0;
        {
            std::unique_lock l(mutex_);
            size = recipients_.size();
        }
        for (int i = 0; i < size ; ++i) {

            auto& recipient = recipients_[i];

            if (!recipient.isSessoinValid() || recipient.nextId == 0)
                continue;

            auto index = (recipient.nextId - 1) % 10;

            auto& msg = data_[index];
            ++recipient.nextId;
            FIX::SessionID session = recipient.getSession();
            FIX44::MarketDataIncrementalRefresh fixMsg;
            auto& recSymbols = recipient.getSymbols();

            for (auto& marketData : msg.entries) {

                if (recSymbols.find(marketData.symbol_) == recSymbols.end())
                    continue;

                FIX44::MarketDataIncrementalRefresh::NoMDEntries entry;

                entry.setField(FIX::Symbol(marketData.symbol_));
                entry.setField(FIX::MDEntryPx((double)marketData.price_cents / 100));
                entry.setField(FIX::MDEntrySize(marketData.quantity));

                if (marketData.type == MarketDataType::Buy) {
                    entry.setField(FIX::MDEntryType(FIX::MDEntryType_BID));
                } else if (marketData.type == MarketDataType::Ask) {
                    entry.setField(FIX::MDEntryType(FIX::MDEntryType_OFFER));
                } else {
                    entry.setField(FIX::MDEntryType(FIX::MDEntryType_TRADE));
                }

                if (marketData.action == UpdateAct::New) {
                    entry.setField(FIX::MDUpdateAction(FIX::MDUpdateAction_NEW));
                } else if (marketData.action == UpdateAct::Change) {
                    entry.setField(FIX::MDUpdateAction(FIX::MDUpdateAction_CHANGE));
                } else {
                    entry.setField(FIX::MDUpdateAction(FIX::MDUpdateAction_DELETE));
                }
                entry.setField(FIX::RptSeq(recipient.nextId));
                fixMsg.addGroup(entry);

            }
             fixMsg.setField(recipient.getReqId());
            try {
                FIX::Session::sendToTarget(fixMsg, recipient.getSession());
            } catch (const FIX::SessionNotFound& e) {
                std::cerr << "Session not found: " << e.what() << "\n";
            }
            std::this_thread::sleep_for(std::chrono::microseconds(10));

        }
    }
}

bool MarketDataApp::getSymbolList(std::set<std::string>& list,  const FIX44::MarketDataRequest& msg)
{
    FIX::NoRelatedSym noRelatedSym;

    // Check if the repeating group count field (Tag 146) exists
    if (!msg.isSetField(noRelatedSym)) {
        std::cout << "No symbols in request" << std::endl;
        return true;
    }

    // Retrieve the total number of groups
    msg.get(noRelatedSym);
    int groupCount = noRelatedSym.getValue();

    // Instantiate the specific group object for your message type
    FIX44::MarketDataRequest::NoRelatedSym group;
    FIX::Symbol symbol;

    for (int i = 1; i <= groupCount; ++i) {
        msg.getGroup(i, group);

        if (group.isSetField(symbol)) {
            group.get(symbol);
            if (symbols_.find(symbol.getValue()) != symbols_.end())
                list.insert(symbol.getValue());
        }

    }

    return true;
}

void MarketDataApp::sendSnapShot(const std::set<std::string> &symbols, const FIX::SessionID& sessionID, FIX::MDReqID reqId)
{
    auto& msg =  snapshot_;


    for (auto symbol : symbols) {
        FIX44::MarketDataSnapshotFullRefresh fixMsg;

        for (auto& marketData : msg.entries) {

            FIX44::MarketDataIncrementalRefresh::NoMDEntries entry;
            entry.setField(FIX::MDEntryPx((double)marketData.price_cents / 100));
            entry.setField(FIX::MDEntrySize(marketData.quantity));

            if (marketData.type == MarketDataType::Buy) {
                entry.setField(FIX::MDEntryType(FIX::MDEntryType_BID));
            } else if (marketData.type == MarketDataType::Ask) {
                entry.setField(FIX::MDEntryType(FIX::MDEntryType_OFFER));
            } else {
                entry.setField(FIX::MDEntryType(FIX::MDEntryType_TRADE));
            }
            fixMsg.addGroup(entry);
        }
        fixMsg.setField(reqId);
        fixMsg.setField(FIX::RptSeq(msg.updateSeq_));
        fixMsg.setField(FIX::Symbol(symbol));
        try {
            FIX::Session::sendToTarget(fixMsg, sessionID);
        } catch (const FIX::SessionNotFound& e) {
            std::cerr << "Session not found: " << e.what() << "\n";
        }
    }
}
        // Handles incoming Market Data Request (MsgType 35 = V)
void MarketDataApp::onMessage(const FIX44::MarketDataRequest& msg, const FIX::SessionID& sessionID)
{
    FIX::MDReqID reqId;
    msg.getField(reqId);

    FIX::SubscriptionRequestType subType;
    msg.getField(subType);

    if (subType.getValue() == FIX::SubscriptionRequestType_SNAPSHOT) {
        std::set<std::string> symbols;

        if (getSymbolList(symbols, msg)) {
            if (symbols.empty()) {
                symbols = symbols_;
            }
        }
        sendSnapShot(symbols, sessionID, reqId);
    } else if (subType.getValue() == FIX::SubscriptionRequestType_SNAPSHOT_AND_UPDATES ) {
        std::set<std::string> symbols;

        if (getSymbolList(symbols, msg)) {
            if (symbols.empty()) {
                 symbols = symbols_;
            }
        }
        sendSnapShot(symbols, sessionID, reqId);
        Recipient r(symbols, sessionID, reqId);
        r.nextId = 1;
        std::unique_lock l(mutex_);
        recipients_.push_back(r);

    } else if (subType.getValue() == FIX::SubscriptionRequestType_DISABLE_PREVIOUS_SNAPSHOT) {

    }
}

class FDRAI {
public:
    FDRAI(int fd) : fd_(fd) {}
    ~FDRAI() { close(fd_); }
 private:
    int fd_;
};

void stopChild(int fd)
{
    int stop = 1;
    write(fd, &stop, sizeof(stop));
    wait(NULL);
}

int main() {

    int childToParent[2];
    int parentToChild[2];

    if (pipe( childToParent) == -1) {
        perror("pipe");
        return 1;
    }

    if (pipe(parentToChild) == -1) {
        perror("pipe");
        return 1;
    }

    FDRAI cp0(childToParent[0]), cp1(childToParent[1]), pc0(parentToChild[0]), pc1(parentToChild[1]);

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    }


    if (pid == 0) {

        try {
            FIX::SessionSettings settings;

            FIX::Dictionary defaults;
            defaults.setString(FIX::CONNECTION_TYPE, "acceptor");
            defaults.setInt(FIX::SOCKET_ACCEPT_PORT, 9876);
            defaults.setString(FIX::START_TIME, "00:00:00");
            defaults.setString(FIX::END_TIME, "23:59:59");
            defaults.setInt(FIX::HEARTBTINT, 30);
            defaults.setInt(FIX::RECONNECT_INTERVAL, 5);
            defaults.setString(FIX::FILE_STORE_PATH, "store");
            defaults.setString(FIX::FILE_LOG_PATH, "log");
            defaults.setBool(FIX::USE_DATA_DICTIONARY, true);
            defaults.setString(FIX::DATA_DICTIONARY, FIX44_DICTIONARY);
            settings.set(defaults);

            FIX::SessionID sessionID("FIX.4.4", "MDSERVER", "MDCLIENT");
            FIX::Dictionary sessionDict;
            sessionDict.setString(FIX::BEGINSTRING, "FIX.4.4");
            sessionDict.setString(FIX::SENDERCOMPID, "MDSERVER");
            sessionDict.setString(FIX::TARGETCOMPID, "MDCLIENT");
            settings.set(sessionID, sessionDict);

            MarketDataApp app;
            FIX::MemoryStoreFactory storeFactory;
            FIX::SocketAcceptor acceptor(app, storeFactory, settings);

            acceptor.start();
            app.startUpdate();
            std::cout << "Market data server started\n";

            int started = 1;
            write(childToParent[1], &started , sizeof(started));
            int stop = 0;

            while (true) {
                ssize_t bytes_read = read(parentToChild[0], &stop, sizeof(stop));

                if (bytes_read == -1) {

                    if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
                        sleep(5);
                     } else {
                        app.stopUpdate();
                        acceptor.stop();
                        return 1;
                    }

                } else if (bytes_read == 0) {
                        app.stopUpdate();
                        acceptor.stop();
                        return 1;
                } else {

                    if (stop == 1) {
                        app.stopUpdate();
                        acceptor.stop();
                        break;
                    } else {
                        sleep(5);
                    }
                }
            }
            return 0;

        } catch (const FIX::ConfigError& e) {
            int started = -1;
            write(childToParent[1], &started , sizeof(started));
            std::cerr << "Configuration error: " << e.what() << "\n";
            return 1;
        } catch (const std::exception& e) {
            int started = -1;
            write(childToParent[1], &started , sizeof(started));
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }

    } else {

        int strated = 0;

        while (true) {
            ssize_t bytes_read = read(childToParent[0], &strated, sizeof(strated));

            if (bytes_read == -1) {

                if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
                    sleep(5);
                } else {
                    return 1;
                }

            } else if (bytes_read == 0) {
                return 1;
            } else {
                if (strated == 1) {
                    break;
                } else if (strated == -1) {
                    return 1;
                }
            }
        }

        auto numBrokers = 1;

        LogConfig logConfig;
        logConfig.addSeverity(LogConfig::LogScope::SESSION, LogConfig::Severity::INFO);
        logConfig.addSeverity(LogConfig::LogScope::FEEDHANDLER, LogConfig::Severity::INFO);
        BinaryLogger binaryLoger(logConfig, "market_data",1024 * 4, 1024 * 1024 * 24);

        if (!binaryLoger.start()) {
            stopChild(parentToChild[1]);    
            return 1;
        }

        TradeSymbols symbols;
        symbols.addSymbol("AAPL");

        FeedHandlerConfig mdConfig("MDCLIENT", "MDSERVER", "localhost", 9876);
        mdConfig.setHeartBeatInterval(15);
        mdConfig.addInterestedSymbol(symbols.getSymbolID("AAPL"));
        Fix::MessageBuilder mdBuilder(symbols);
        Fix::FixMessageParser mdParser(symbols, mdConfig.getInterestedSymbols());
        MarketGateway mdGateway(numBrokers, 1);
        auto brokerFeedHandlerID = mdGateway.addSession(0, mdConfig, std::move(mdParser), std::move(mdBuilder), binaryLoger, symbols);
        
        if (!mdGateway.start()) {
            stopChild(parentToChild[1]);
            return 1;
        }

        sleep(5);
        mdGateway.stop();
        stopChild(parentToChild[1]);
        binaryLoger.stop();

        auto fileReader = binaryLoger.getLogFileReader("market_data_1.bin");

        if (!fileReader)
            return 1;

        auto msgCount  = 0;

        auto typeMsgPair = fileReader->getNextMessage();
        
        if (!typeMsgPair.first)
            return 1;
        
        auto marketDataMsgNo = 0;

        while (typeMsgPair.first) {

            if (typeMsgPair.second == LogMessageType::SNAPSHOT) {
                SnapshotLog* snapshot = static_cast<SnapshotLog*>(typeMsgPair.first);
                
                if (snapshot->getSessionID() != 1 || snapshot->getMsgSeqNum() != 2 || snapshot->getReqID() != 1 || snapshot->getReqID() != 1 || snapshot->getLoggedEntries() != 8)
                    return 1;

                auto& marketData = snapshot->getMarketData();

                if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID ||  marketData[0].getPrice() != Price(59900) ||
                    marketData[0].getVolume() != 40)
                        return 1;

                if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(59800) ||
                    marketData[1].getVolume() != 35)
                        return 1;

                if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(59700) ||
                    marketData[2].getVolume() != 30)
                        return 1;

                if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::BID || marketData[3].getPrice() != Price(59600) ||
                    marketData[3].getVolume() != 20)
                        return 1;

                if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(60000) ||
                    marketData[4].getVolume() != 34)
                        return 1;

                if (marketData[5].getSymbolID() != 0 || marketData[5].getEntryType() != EntryType::OFFER || marketData[5].getPrice() != Price(60100) ||
                    marketData[5].getVolume() != 30)
                        return 1;

                if (marketData[6].getSymbolID() != 0 || marketData[6].getEntryType() != EntryType::OFFER || marketData[6].getPrice() != Price(60200) ||
                    marketData[6].getVolume() != 27)
                        return 1;

                if (marketData[7].getSymbolID() != 0 || marketData[7].getEntryType() != EntryType::OFFER || marketData[7].getPrice() != Price(60300) ||
                    marketData[7].getVolume() != 26)
                        return 1;

            } else if (typeMsgPair.second == LogMessageType::MARKET_DATA) {

                MarketDataLog* mdLog = static_cast<MarketDataLog*>(typeMsgPair.first);
                auto mod = marketDataMsgNo % 10;

                if ( mod == 0 ) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getReqID() != 1 || mdLog->getLoggedEntries() != 5)
                        return 1;
                    
                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID ||  marketData[0].getPrice() != Price(59500) ||
                        marketData[0].getVolume() != 42 || marketData[0].getUpdateAction()  != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(59900) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(59800) ||
                        marketData[2].getVolume() != 25 || marketData[2].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(59700) ||
                        marketData[3].getVolume() != 31 || marketData[3].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(60000) ||
                        marketData[4].getVolume() != 20 || marketData[4].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;
                    
                } else if (mod == 1) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 5 || mdLog->getLoggedEntries() != 5)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(59000) ||
                        marketData[0].getVolume() != 50 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(59800) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(59500) ||
                        marketData[2].getVolume() != 38 || marketData[2].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(59200) ||
                        marketData[3].getVolume() != 28 || marketData[3].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(59700) ||
                        marketData[4].getVolume() != 22 || marketData[4].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                } else if (mod == 2) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 5 || mdLog->getLoggedEntries() != 5)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(58200) ||
                        marketData[0].getVolume() != 55 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(59500) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(59000) ||
                        marketData[2].getVolume() != 40 || marketData[2].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(58500) ||
                        marketData[3].getVolume() != 22 || marketData[3].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(59200) ||
                        marketData[4].getVolume() != 18 || marketData[4].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                } else if (mod == 3) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 5 || mdLog->getLoggedEntries() != 5)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(57200) ||
                        marketData[0].getVolume() != 65 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(59000) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(58200) ||
                        marketData[2].getVolume() != 45 || marketData[2].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(57600) ||
                        marketData[3].getVolume() != 18 || marketData[3].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(58500) ||
                        marketData[4].getVolume() != 15 || marketData[4].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                } else if (mod == 4) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 5 || mdLog->getLoggedEntries() != 5)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(56400) ||
                        marketData[0].getVolume() != 80 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(58200) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(57200) ||
                        marketData[2].getVolume() != 50 || marketData[2].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(56800) ||
                        marketData[3].getVolume() != 15 || marketData[3].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(57600) ||
                        marketData[4].getVolume() != 14 || marketData[4].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                } else if (mod == 5) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 5 || mdLog->getLoggedEntries() != 5)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(56000) ||
                        marketData[0].getVolume() != 95 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(57200) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(56400) ||
                        marketData[2].getVolume() != 60 || marketData[2].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(56500) ||
                        marketData[3].getVolume() != 14 || marketData[3].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(56800) ||
                        marketData[4].getVolume() != 0 || marketData[4].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                } else if (mod == 6) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 5 || mdLog->getLoggedEntries() != 5)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(56100) ||
                        marketData[0].getVolume() != 85 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(56000) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::BID || marketData[2].getPrice() != Price(56400) ||
                        marketData[2].getVolume() != 48 || marketData[2].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(56600) ||
                        marketData[3].getVolume() != 20 || marketData[3].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::OFFER || marketData[4].getPrice() != Price(56500) ||
                        marketData[4].getVolume() != 12 || marketData[4].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                } else if (mod == 7) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 4 || mdLog->getLoggedEntries() != 4)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(57400) ||
                        marketData[0].getVolume() != 60 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(56400) ||
                        marketData[1].getVolume() != 38 || marketData[1].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::OFFER || marketData[2].getPrice() != Price(57800) ||
                        marketData[2].getVolume() != 26 || marketData[2].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(56600) ||
                        marketData[3].getVolume() != 18 || marketData[3].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                } else if (mod == 8) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 4 || mdLog->getLoggedEntries() != 4)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(58800) ||
                        marketData[0].getVolume() != 48 || marketData[0].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(57400) ||
                        marketData[1].getVolume() != 40 || marketData[1].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::OFFER || marketData[2].getPrice() != Price(59200) ||
                        marketData[2].getVolume() != 32 || marketData[2].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(57800) ||
                        marketData[3].getVolume() != 24 || marketData[3].getUpdateAction() != UpdateAction::CHANGE)
                        return 1;

                } else if (mod == 9) {

                    if (mdLog->getSessionID() != 1 || mdLog->getMsgSeqNum() != marketDataMsgNo + 3 || mdLog->getReqID() != 1 || mdLog->getTotalEntries() != 12 || mdLog->getLoggedEntries() != 12)
                        return 1;

                    auto& marketData = mdLog->getMarketData();

                    if (marketData[0].getSymbolID() != 0 || marketData[0].getEntryType() != EntryType::BID || marketData[0].getPrice() != Price(58800) ||
                        marketData[0].getVolume() != 0 || marketData[0].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[1].getSymbolID() != 0 || marketData[1].getEntryType() != EntryType::BID || marketData[1].getPrice() != Price(57400) ||
                        marketData[1].getVolume() != 0 || marketData[1].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[2].getSymbolID() != 0 || marketData[2].getEntryType() != EntryType::OFFER || marketData[2].getPrice() != Price(59200) ||
                        marketData[2].getVolume() != 0 || marketData[2].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[3].getSymbolID() != 0 || marketData[3].getEntryType() != EntryType::OFFER || marketData[3].getPrice() != Price(57800) ||
                        marketData[3].getVolume() != 0 || marketData[3].getUpdateAction() != UpdateAction::DELETE)
                        return 1;

                    if (marketData[4].getSymbolID() != 0 || marketData[4].getEntryType() != EntryType::BID || marketData[4].getPrice() != Price(59900) ||
                        marketData[4].getVolume() != 40 || marketData[4].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[5].getSymbolID() != 0 || marketData[5].getEntryType() != EntryType::BID || marketData[5].getPrice() != Price(59800) ||
                        marketData[5].getVolume() != 35 || marketData[5].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[6].getSymbolID() != 0 || marketData[6].getEntryType() != EntryType::BID || marketData[6].getPrice() != Price(59700) ||
                        marketData[6].getVolume() != 30 || marketData[6].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[7].getSymbolID() != 0 || marketData[7].getEntryType() != EntryType::BID || marketData[7].getPrice() != Price(59600) ||
                        marketData[7].getVolume() != 20 || marketData[7].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[8].getSymbolID() != 0 || marketData[8].getEntryType() != EntryType::OFFER || marketData[8].getPrice() != Price(60000) ||
                        marketData[8].getVolume() != 34 || marketData[8].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[9].getSymbolID() != 0 || marketData[9].getEntryType() != EntryType::OFFER || marketData[9].getPrice() != Price(60100) ||
                        marketData[9].getVolume() != 30 || marketData[9].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[10].getSymbolID() != 0 || marketData[10].getEntryType() != EntryType::OFFER || marketData[10].getPrice() != Price(60200) ||
                        marketData[10].getVolume() != 27 || marketData[10].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                    if (marketData[11].getSymbolID() != 0 || marketData[11].getEntryType() != EntryType::OFFER || marketData[11].getPrice() != Price(60300) ||
                        marketData[11].getVolume() != 26 || marketData[11].getUpdateAction() != UpdateAction::NEW)
                        return 1;

                }
                ++marketDataMsgNo;

            }
            typeMsgPair = fileReader->getNextMessage();
  
        }

        std::cout << marketDataMsgNo << std::endl;

        if (marketDataMsgNo < 20000)
            return 1;
    }

    return 0;
}
