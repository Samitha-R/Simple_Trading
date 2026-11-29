#ifndef STRATEGY_ENGINE_H
#define STRATEGY_ENGINE_H

#include <vector>
#include <thread>
#include "TypeDef.h"
#include "Strategy.h"

class StrategyExecutor
{
public:
    StrategyExecutor()  { strategies_.reserve(3); }
public:
    void addStrategy(StrategyWrapper* strategy) { strategies_.push_back(strategy);}
    void stop();
    bool start();
    void exec();
private:
    std::atomic<bool> running_ = false;
    std::jthread thread_;
    std::vector<StrategyWrapper*> strategies_;
};

class StrategyEngine
{
public:
    StrategyEngine(std::size_t numSymbols, std::size_t numBrokers, std::size_t numThreads, std::size_t numStrategies);
    template<typename T> StrategyID addStrategy(std::unique_ptr<T> StrategyPtr, std::size_t threadID, const std::initializer_list<SymbolID>& symbols, const std::initializer_list<BrokerID>& brokers);
    void notify(const EventBase& event);
    bool start();
    void stop();
    void registerForOrderEvents(Subscriber subscriber);
private:
    std::atomic<bool> running_ = false;
    std::vector<StrategyWrapper> strategies_;
    std::vector<std::vector<StrategyWrapper*>> symbolvsStrategies_;
    std::vector<std::vector<StrategyWrapper*>> brokervsStrategies_;
    std::vector<StrategyExecutor> threadExecutors_;
    StrategyID nextTStrategyID_ = 0;
};

template<typename T> StrategyID StrategyEngine::addStrategy(std::unique_ptr<T> strategyPtr, std::size_t threadID, const std::initializer_list<SymbolID>& symbols, const std::initializer_list<BrokerID>& brokers)
{
    auto strategyID = strategies_.size();

    if (strategyID >= strategies_.capacity() || threadID >= threadExecutors_.size()){
        return NoStrategyID;
    }

    strategyPtr->setStrategyID(strategyID);
    strategies_.push_back(StrategyWrapper(std::move(strategyPtr)));
    threadExecutors_[threadID].addStrategy(&strategies_[strategyID]);

    for (auto symbolId : symbols) {
        symbolvsStrategies_[symbolId].push_back(&strategies_[strategyID]);
    }

    for (auto brokerID : brokers) {
        brokervsStrategies_[brokerID].push_back(&strategies_[strategyID]);
    }
    
    return strategyID;
}


#endif