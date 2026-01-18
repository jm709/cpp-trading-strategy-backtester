#include "strategyfactory.h"
#include <stdexcept>
#include <iostream>
#include <string>

std::unique_ptr<TradingStrategy> SMACrossoverFactory::create(
    const StrategyParams& params,
    const data& d,
    const Indicators& ind)
{
    return std::make_unique<SMACrossoverStrategy>(
        d, ind, params.fastPeriod, params.slowPeriod, params.rsiPeriod,
        params.closePeriod, params.closeThreshold);
}

StrategyParams SMACrossoverFactory::collectParams(std::istream& in, std::ostream& out) {
    int fast, slow, rsi, closePeriod;
    double closeThreshold;
    
    out << "\n=== SMA Crossover Parameters ===\n";
    out << "Fast Period: ";
    in >> fast;
    out << "Slow Period: ";
    in >> slow;
    out << "RSI Period: ";
    in >> rsi;
    out << "Close Signal Period (default 20): ";
    in >> closePeriod;
    out << "Close Signal Threshold (default 0.02): ";
    in >> closeThreshold;
    
    auto params = StrategyParams::smaCrossover(fast, slow, rsi);
    params.closePeriod = closePeriod;
    params.closeThreshold = closeThreshold;
    return params;
}

std::unique_ptr<TradingStrategy> BollingerBandsFactory::create(
    const StrategyParams& params,
    const data& d,
    const Indicators& ind)
{
    return std::make_unique<BollingerBandsStrategy>(
        d, ind, params.bbPeriod, params.bbStdDev,
        params.closePeriod, params.closeThreshold);
}

StrategyParams BollingerBandsFactory::collectParams(std::istream& in, std::ostream& out) {
    int period, closePeriod;
    double stdDev, closeThreshold;
    
    out << "\n=== Bollinger Bands Parameters ===\n";
    out << "BB Period: ";
    in >> period;
    out << "Standard Deviation: ";
    in >> stdDev;
    out << "Close Signal Period (default 20): ";
    in >> closePeriod;
    out << "Close Signal Threshold (default 0.02): ";
    in >> closeThreshold;
    
    auto params = StrategyParams::bollingerBands(period, stdDev);
    params.closePeriod = closePeriod;
    params.closeThreshold = closeThreshold;
    return params;
}
