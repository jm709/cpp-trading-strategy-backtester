#ifndef BACKTEST_ENGINE_H
#define BACKTEST_ENGINE_H

#include "backtestConfig.h"
#include "backtestPortfolio.h"
#include "trading_strategy.h"
#include "strategy_types.h"

#include <string>

class backtestEngine {
public:
    backtestEngine();
    
    // Run backtest with a specific strategy
    std::vector<double> runBacktest(const StrategyParams& params, const backtestConfig& config);
    
    
    void setConfig(const backtestConfig& config);
    void setPortfolio(const backtestConfig& config);
    // Get results
    double getTotalReturn() const;
    std::vector<double> printResults() const;

    void saveResults(const std::string& csvFile, const StrategyParams& params);

private:
    std::optional<backtestConfig> config_;
    std::optional<backtestPortfolio> portfolio_;
    
    
    // Execute a trade based on signal
    void executeTrade(const MarketState& state, Signal signal, const std::string& symbol);
};

#endif // BACKTEST_ENGINE_H
