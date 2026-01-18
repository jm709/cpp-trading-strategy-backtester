#include "backtestEngine.h"
#include "strategyfactory.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <map>
#include <fstream>

backtestEngine::backtestEngine() {}

std::vector<double> backtestEngine::runBacktest(const StrategyParams& params, const backtestConfig& config) {
    config_ = config;
    portfolio_ = backtestPortfolio(config);

    const auto& symbols = config_->getSymbols();

    std::cout << "Starting backtest...\n";
    std::cout << "Initial capital: $" << config_->getInitialCapital() << "\n";
    std::cout << "Trading symbols: ";
    for (const auto& sym : symbols) {
        std::cout << sym << " ";
    }
    std::cout << "\n\n";

    // Step 1: Create strategies for each symbol
    StrategyFactory* factory = nullptr;
    std::map<std::string, std::unique_ptr<TradingStrategy>> strategies;

    switch (params.type) {
    case StrategyType::BollingerBands:
        factory = new BollingerBandsFactory();
        break;
    case StrategyType::SMACrossover:
        factory = new SMACrossoverFactory();
        break;
    }

    for (const auto& sym : symbols) {
        auto data = config_->getDataForSymbol(sym);
        if (!data) {
            std::cerr << "Warning: No data found for symbol " << sym << "\n";
            continue;
        }
        Indicators ind(*data);
        strategies[sym] = factory->create(params, *data, ind);
    }

    // Step 2: Build map: timestamp -> (symbol -> MarketState)
    std::map<std::string, std::map<std::string, MarketState>> statesByTimestamp;

    for (const auto& [sym, strategy] : strategies) {
        auto states = strategy->getAllMarketStates();

        for (const auto& state : states) {
            const std::string& timestamp = state.ohlc.time;

            // Filter by date range
            if (!config_->getStartTime().empty() && timestamp < config_->getStartTime()) {
                continue;
            }
            if (!config_->getEndTime().empty() && timestamp > config_->getEndTime()) {
                break;
            }

            // Store state for this symbol at this timestamp
            statesByTimestamp[timestamp][sym] = state;
        }
    }

    std::cout << "Backtesting " << symbols.size() << " symbols over "
              << statesByTimestamp.size() << " timesteps\n\n";

    // Step 3: Iterate through each timestamp in chronological order
    for (const auto& [timestamp, symbolStates] : statesByTimestamp) {
        // For each symbol that has data at this timestamp
        for (const auto& [sym, state] : symbolStates) {
            // Update position value with current price
            portfolio_->updatePositionValue(sym, state.ohlc.close);

            // Evaluate strategy for this symbol
            Signal signal = strategies[sym]->evaluate(state);

            // Execute trade if we have a signal
            if (signal != Signal::Hold) {
                executeTrade(state, signal, sym);
            }
        }
    }

    std::cout << "\nBacktest complete!\n";
    std::vector<double> results = printResults();

    delete factory;
    return results;
}

void backtestEngine::executeTrade(const MarketState& state, Signal signal, const std::string& symbol) {
    if (!portfolio_.has_value()) {
        throw std::runtime_error("Cannot execute trade: portfolio not initialized");
    }

    double price = state.ohlc.close;
    
    if (signal == Signal::Buy) {
        // Use smart transaction to handle opposite positions
        portfolio_->smartTransaction(symbol, price, true);
    } 
    else if (signal == Signal::Sell) {
        // Use smart transaction to handle opposite positions
        portfolio_->smartTransaction(symbol, price, false);
    }
    else if (signal == Signal::CloseLong) {
        // Explicitly close long position only (don't open opposite)
        auto position = portfolio_->getPosition(symbol);
        if (position.has_value() && position->first > 0) {
            portfolio_->closePosition(symbol, price);
        }
    }
    else if (signal == Signal::CloseShort) {
        // Explicitly close short position only (don't open opposite)
        auto position = portfolio_->getPosition(symbol);
        if (position.has_value() && position->first < 0) {
            portfolio_->closePosition(symbol, price);
        }
    }
}

double backtestEngine::getTotalReturn() const {
    if (!config_.has_value() || !portfolio_.has_value()) {
        throw std::runtime_error("Cannot calculate return: no backtest has been run");
    }

    double initial = config_->getInitialCapital();
    double final = portfolio_->getCapital();
    
    // Add value of open positions
    double positionsValue = portfolio_->getTotalPositionsValue();
    final += positionsValue;
    
    return ((final - initial) / initial) * 100.0;
}

std::vector<double> backtestEngine::printResults() const {
    if (!config_.has_value() || !portfolio_.has_value()) {
        throw std::runtime_error("Cannot print results: no backtest has been run");
    }
    std::vector<double> results;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=== BACKTEST RESULTS ===\n";
    std::cout << "Initial Capital: $" << config_->getInitialCapital() << "\n";
    std::cout << "Final Cash: $" << portfolio_->getCapital() << "\n";
    std::cout << "Open Positions Value: $" << portfolio_->getTotalPositionsValue() << "\n";
    std::cout << "Total Portfolio Value: $" << (portfolio_->getCapital() + portfolio_->getTotalPositionsValue()) << "\n";
    std::cout << "Total Return: " << getTotalReturn() << "%\n";
    results.push_back( config_->getInitialCapital());
    results.push_back(portfolio_->getCapital());
    results.push_back(portfolio_->getTotalPositionsValue());
    results.push_back(portfolio_->getCapital() + portfolio_->getTotalPositionsValue());
    results.push_back(getTotalReturn());
    std::cout << "========================\n";
    return results;
}

void backtestEngine::saveResults(const std::string& csvFile, const StrategyParams& params){
    if (!config_.has_value() || !portfolio_.has_value()) {
        throw std::runtime_error("Cannot print results: no backtest has been run");
    }
    const std::string filepath = "../../savedResults/";
    const std::string filetype = ".csv";

    std::ofstream summary(filepath+csvFile+filetype);
    summary << "Strategy Type,Param 1,Param 2,Param 3,Initial Capital,Final Value,Return %,Start Date,End Date,Slippage,Commision\n";
    if (params.type == StrategyType::BollingerBands){
        summary << "Bollinger Bands" << ",";
        summary <<params.bbPeriod << ",";
        summary <<params.bbStdDev << ",";
        summary <<"-,";
    }
    else if (params.type == StrategyType::SMACrossover){
        summary << "SMA Crossover" << ",";
        // int fast, int slow, int rsi
        summary << params.fastPeriod << ",";
        summary << params.slowPeriod << ",";
        summary << params.fastPeriod << ",";
    }
    else {
        //error
    }
    summary << config_->getInitialCapital() << ",";
    summary << (portfolio_->getCapital() + portfolio_->getTotalPositionsValue()) << ",";
    summary << getTotalReturn() << ",";
    summary << config_->getStartTime() << ",";
    summary << config_->getEndTime() << ",";
    summary << config_->getSlippage() << ",";
    summary << config_->getCommision();

    summary.close();
}
