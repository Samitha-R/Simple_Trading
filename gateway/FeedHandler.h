#ifndef FEED_HANDLER_H
#define FEED_HANDLER_H

#include <map>
#include "Session.h"
#include "MarketState.h"
#include "FeedHandlerEvents.h"
#include "FeedHandlerWrapper.h"

class FeedHandlerConfig :  public SessionConfig
{
public:
    FeedHandlerConfig(std::string_view id, std::string_view targetId, std::string_view host, int port) : SessionConfig(id, targetId, host, port) {}
    void addInterestedSymbol(SymbolID symbolId) { interestedSymbols_[symbolId] = SymbolMarketStateConfig(); }
    void addInterestedSymbol(SymbolID symbolId, const SymbolMarketStateConfig& config) { interestedSymbols_[symbolId] = config; }
    const std::map<SymbolID, SymbolMarketStateConfig>& getInterestedSymbolConfig() const { return interestedSymbols_; }
    inline std::vector<SymbolID> getInterestedSymbols() const;
private:
   std::map<SymbolID, SymbolMarketStateConfig> interestedSymbols_;
};

std::vector<SymbolID> FeedHandlerConfig::getInterestedSymbols() const
{
    std::vector<SymbolID> symbols;
    symbols.reserve(interestedSymbols_.size());

    for (auto& symbolConfig : interestedSymbols_) {
        symbols.push_back(symbolConfig.first);
    }
    return symbols;
}

template<typename MsgParser, typename MsgBuilder, typename Logger> class FeedHandler : public Session<MsgParser, MsgBuilder, Logger>
{
    using Wrapper = FeedHandlerWrapper;
public:
    FeedHandler(const FeedHandlerConfig& config, MsgParser messageParser, MsgBuilder messageBuilder, Logger& logger, const TradeSymbols &symbols);
public:
    void setBrokerID(BrokerID id) { brokerId_ = id; }
    BrokerID getBrokerID() { return brokerId_; }
    void registerForMarketEvents(Subscriber subscriber);
    SymbolMarketState* getSymbolMarketState(SymbolID symbolId) { return symbolMarketStates_[symbolId].get(); }
    void notify(const EventBase& event);
    bool addMessageToSend(const MarketDataRequestMessage& msg) { return this->addMessageToSendTmp(msg);}

private:
    BrokerID brokerId_ = NoBrokerID;
    std::size_t mdReqID_ = 0;
    std::vector<SymbolID> interestedSymbols_;
    std::vector<std::unique_ptr<SymbolMarketState>> symbolMarketStates_;
};

template<typename MsgParser, typename MsgBuilder, typename Logger> FeedHandler<MsgParser, MsgBuilder, Logger>::FeedHandler(const FeedHandlerConfig& config, MsgParser messageParser, MsgBuilder messageBuilder, Logger& logger, const TradeSymbols &symbols) : Session<MsgParser, MsgBuilder, Logger>(config, messageParser, messageBuilder, logger),
                                                                                                  interestedSymbols_(config.getInterestedSymbols()),
                                                                                                  symbolMarketStates_(symbols.getNumSymbols()) 
{
    auto& symbolConfigs = config.getInterestedSymbolConfig();

    for (auto& symbolConfig : symbolConfigs) {
        symbolMarketStates_[symbolConfig.first] = std::make_unique<SymbolMarketState>(symbolConfig.second, brokerId_, symbolConfig.first);
    }

    this->registerForSessionEvents(this);
}

template<typename MsgParser, typename MsgBuilder, typename Logger> void FeedHandler<MsgParser, MsgBuilder, Logger>::notify(const EventBase& event)
{
    if (event.getEventType() == EventType::NEW_FIX_MESSAGE) {
        auto& messageEvent = static_cast<const NewFixMessageEvent&>(event);
        auto &msg = messageEvent.getMessage();
        auto type = msg.getMessageType();

        if (type == MessageType::MARKET_DATA) {

            auto &marketDataMsg = static_cast<const MarketDataMessage&>(msg);

            if (this->getLogger().getLogConfig().isLogSeverity(LogConfig::LogScope::FEEDHANDLER, LogConfig::Severity::INFO)) {
                MarketDataLog log(this->getSessionID(), messageEvent.getHeader(),  marketDataMsg);
                this->getLogger().logMessage(log);
            }

            for (int i = 0; i < symbolMarketStates_.size(); ++i) {

                if (!symbolMarketStates_[i])
                    continue;

                auto& symbolMarketData = marketDataMsg.getFixMarketData(i);

                if (symbolMarketData.empty())
                    continue;

                auto status = symbolMarketStates_[i]->addUpdate(symbolMarketData);
                
                if (status == LiquidityUpdateStatus::MISSING_UPDATE) {

                    symbolMarketStates_[i]->clear();
                    MarketDataRequestMessage marketDataRequest(1);

                    marketDataRequest.addSymbol(i);
                    marketDataRequest.setRequestID(++mdReqID_);
                    marketDataRequest.addEntryType(EntryType::BID);
                    marketDataRequest.addEntryType(EntryType::OFFER);
                    marketDataRequest.setSubscriptionType(SubscriptionRequestType::SNAPSHOT);
        
                    if (!this->addMessageToSend(marketDataRequest)) {
                        MarketDataRequestSendingFailed log(this->getSessionID());
                        this->getLogger().logMessage(log);
                        return;
                    }

                }
            }

        } else if (type == MessageType::SNAPSHOT) {

            const auto &snapshotMsg = static_cast<const SnapshotMessage&>(msg);

            if (this->getLogger().getLogConfig().isLogSeverity(LogConfig::LogScope::FEEDHANDLER, LogConfig::Severity::INFO)) {
                SnapshotLog log(this->getSessionID(), messageEvent.getHeader(), snapshotMsg);
                this->getLogger().logMessage(log);
            }

            const auto& entries = snapshotMsg.getSnapshotEntries();
            auto symbolId = snapshotMsg.getSymbolID();
            symbolMarketStates_[symbolId]->addSnapshot(entries);

        }
    } else if (event.getEventType() == EventType::LOGON_SUCCESS) {
        MarketDataRequestMessage marketDataRequest(interestedSymbols_.size());

        for (auto symbol : interestedSymbols_) {
            marketDataRequest.addSymbol(symbol);
        }

        marketDataRequest.setRequestID(++mdReqID_);
        marketDataRequest.addEntryType(EntryType::BID);
        marketDataRequest.addEntryType(EntryType::OFFER);
        marketDataRequest.addEntryType(EntryType::TRADE);
        marketDataRequest.setSubscriptionType(SubscriptionRequestType::SNAPSHOT_AND_UPDATE);
        marketDataRequest.setUpdateType(UpdateType::INCREMENTAL_REFRESH);
        
        if (!this->addMessageToSend(marketDataRequest)) {
            MarketDataRequestSendingFailed log(this->getSessionID());
            this->getLogger().logMessage(log);
            return;
        }
    }
}

template<typename MsgParser, typename MsgBuilder, typename Logger> void FeedHandler<MsgParser, MsgBuilder, Logger>:: registerForMarketEvents(Subscriber subscriber)
{
    for (auto& symbolState : symbolMarketStates_) {

        if (symbolState) 
            symbolState->registerForMarketEvents(subscriber);
    }
}

#endif