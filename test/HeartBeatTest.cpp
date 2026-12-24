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

class MarketDataServer : public FIX::Application
{
public:
    void onCreate(const FIX::SessionID& sessionID) override {}

    void onLogon(const FIX::SessionID& sessionID) override {}

    void onLogout(const FIX::SessionID& sessionID) override {}

    void toAdmin(FIX::Message&, const FIX::SessionID&) override {}
    void fromAdmin(const FIX::Message&, const FIX::SessionID&) override {}
    void toApp(FIX::Message&, const FIX::SessionID&) override {}

    void fromApp(const FIX::Message& message, const FIX::SessionID& sessionID) override {}
};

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

            MarketDataServer app;
            FIX::FileStoreFactory storeFactory(settings);
            FIX::ScreenLogFactory logFactory(true, true, true);
            FIX::SocketAcceptor acceptor(app, storeFactory, settings, logFactory);

            acceptor.start();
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
                        acceptor.stop();
                        return 1;
                    }

                } else if (bytes_read == 0) {
                        acceptor.stop();
                        return 1;
                } else {

                    if (stop == 1) {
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
        BinaryLogger binaryLoger(logConfig, "heart_beat");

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

        sleep(60);
        mdGateway.stop();
        stopChild(parentToChild[1]);
        binaryLoger.stop();
    
        auto fileReader = binaryLoger.getLogFileReader("heart_beat_1.bin");

        if (!fileReader)
            return 1;

        auto msgCount  = 0;

        auto typeMsgPair = fileReader->getNextMessage();
        
        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 0)
            return 1;
        
        typeMsgPair = fileReader->getNextMessage();
        
        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 2)
            return 1;
        
        typeMsgPair = fileReader->getNextMessage();
        
        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 1)
            return 1;

        typeMsgPair = fileReader->getNextMessage();
        
        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 7)
            return 1;

        typeMsgPair = fileReader->getNextMessage();
        
        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 11)
            return 1;

        typeMsgPair = fileReader->getNextMessage();
        
        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 10)
            return 1;

        typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 11)
            return 1;

        typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 10)
            return 1;

        typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 11)
            return 1;

        typeMsgPair = fileReader->getNextMessage();

        if (!typeMsgPair.first)
            return 1;

        if (static_cast<int>(typeMsgPair.second) != 10)
            return 1;
    }

    return 0;
}