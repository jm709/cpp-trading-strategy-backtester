#ifndef TRADING_STRATEGY_H
#define TRADING_STRATEGY_H

#include "data.h"
#include "indicators.h"
#include "strategy_types.h"
#include <string>
#include <vector>
#include <optional>
#include <memory>

// Abstract base class for all trading strategies
class TradingStrategy {
public:
    virtual ~TradingStrategy() = default;

    // Pure virtual - each strategy must implement
    virtual Signal evaluate(const MarketState& state) const = 0;

    // Common interface methods
    MarketState getMarketState(size_t index) const;
    std::optional<MarketState> getMarketState(const std::string& timestamp) const;
    std::vector<MarketState> getAllMarketStates() const;

protected:
    // Constructor for derived classes
    TradingStrategy(const data& d, const Indicators& ind);

    const data& data_;
    const Indicators& ind_;

    // Helper to populate base indicators (common across strategies)
    virtual void populateMarketState(MarketState& state, size_t index) const = 0;
};

// Derived class: SMA Crossover Strategy
class SMACrossoverStrategy : public TradingStrategy {
public:
    SMACrossoverStrategy(const data& d, const Indicators& ind,
                         int fastPeriod, int slowPeriod, int rsiPeriod,
                         int closePeriod = 20, double closeThreshold = 0.02);

    Signal evaluate(const MarketState& state) const override;

protected:
    void populateMarketState(MarketState& state, size_t index) const override;

private:
    int fastPeriod_;
    int slowPeriod_;
    int rsiPeriod_;
    int closePeriod_;      // Kept for consistency with StrategyParams
    double closeThreshold_; // Kept for consistency with StrategyParams

    std::vector<double> smaFast_;
    std::vector<double> smaSlow_;
    std::vector<double> rsi_;

    Signal evaluateSMACrossover(const MarketState& state) const;
    Signal evaluateRSI(const MarketState& state) const;
};

// Derived class: Bollinger Bands Strategy
class BollingerBandsStrategy : public TradingStrategy {
public:
    BollingerBandsStrategy(const data& d, const Indicators& ind,
                           int period, double numStdDev,
                           int closePeriod = 20, double closeThreshold = 0.02);

    Signal evaluate(const MarketState& state) const override;

protected:
    void populateMarketState(MarketState& state, size_t index) const override;

private:
    int bbPeriod_;
    double bbStdDev_;
    int closePeriod_;
    double closeThreshold_;

    std::vector<double> bollingerB_;
    std::vector<double> closeSignal_;
    
    Signal evaluateCloseSignal(const MarketState& state) const;
};

#endif // TRADING_STRATEGY_H
