#ifndef STRATEGY_TYPES_H
#define STRATEGY_TYPES_H

#include <optional>

#include "data.h"

enum class Signal {
    Buy = 1,
    Sell = -1,
    Hold = 0,
    CloseLong = 2,    // Close long position / Sell to exit
    CloseShort = -2,  // Close short position / Buy to cover
};

enum class StrategyType{
    SMACrossover,
    BollingerBands,
};

constexpr StrategyType ALL_STRATEGY_TYPES[] = {
    StrategyType::SMACrossover,
    StrategyType::BollingerBands
};
constexpr size_t STRATEGY_TYPE_COUNT = 2;

// Human-readable names
inline constexpr std::string_view strategyName(StrategyType type) {
    switch (type) {
    case StrategyType::SMACrossover: return "SMA Crossover";
    case StrategyType::BollingerBands: return "Bollinger Bands";
    }
    return "Unknown";
}

inline StrategyType getStratFromString(std::string strategy) {
    if (strategy == "SMA Crossover") {
        return StrategyType::SMACrossover;
    }
    else if(strategy == "Bollinger Bands") {
        return StrategyType::BollingerBands;
    }
    return {};  // Empty vector for unknown types
}

struct ParameterInfo {
    std::string name;
    std::string defaultValue;
};

inline std::vector<ParameterInfo> getParams(StrategyType type) {
    switch(type) {
    case StrategyType::SMACrossover:
        return {
            {"Fast Period", "10"},
            {"Slow Period", "50"},
            {"RSI Period", "14"}
        };
    case StrategyType::BollingerBands:
        return {
            {"BB Period", "20"},
            {"STD Dev.", "2.0"}
        };
    }
    return {};  // Empty vector for unknown types
}

struct MarketState {
    OHLC ohlc;  // Store by value
    size_t index;

    std::optional<double> smaFast;
    std::optional<double> smaSlow;
    std::optional<double> rsi;
    std::optional<double> bollingerB;
    std::optional<double> closeSignal;  // Close position signal

    std::optional<double> prevSmaFast;
    std::optional<double> prevSmaSlow;
};

struct StrategyParams{
    StrategyType type;

    int fastPeriod, slowPeriod, rsiPeriod;
    int bbPeriod;
    double bbStdDev;
    
    int closePeriod = 20;        // Period for close signal indicator
    double closeThreshold = 0.02; // Threshold for close signal (2% deviation)

    static StrategyParams smaCrossover(int fast, int slow, int rsi) {
        StrategyParams p;
        p.type = StrategyType::SMACrossover;
        p.fastPeriod = fast;
        p.slowPeriod = slow;
        p.rsiPeriod = rsi;
        return p;
    }

    static StrategyParams bollingerBands(int period, double stdDev) {
        StrategyParams p;
        p.type = StrategyType::BollingerBands;
        p.bbPeriod = period;
        p.bbStdDev = stdDev;
        return p;
    }
};

#endif // STRATEGY_TYPES_H
