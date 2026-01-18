#include "trading_strategy.h"
#include <cmath>

SMACrossoverStrategy::SMACrossoverStrategy(const data& d, const Indicators& ind,
                                           int fastPeriod, int slowPeriod, int rsiPeriod,
                                           int closePeriod, double closeThreshold)
    : TradingStrategy(d, ind),
    fastPeriod_(fastPeriod), slowPeriod_(slowPeriod), rsiPeriod_(rsiPeriod),
    closePeriod_(closePeriod), closeThreshold_(closeThreshold)
{
    // Pre-calculate indicators
    try {
        smaFast_ = ind_.SMA(fastPeriod_);
    } catch (...) {
        smaFast_.clear();
    }

    try {
        smaSlow_ = ind_.SMA(slowPeriod_);
    } catch (...) {
        smaSlow_.clear();
    }

    try {
        rsi_ = ind_.RSI(rsiPeriod_);
    } catch (...) {
        rsi_.clear();
    }

    // Note: For SMA Crossover, we don't use the generic CLOSE_SIGNAL indicator
    // Instead, we use the crossover logic itself to determine position exits
}

void SMACrossoverStrategy::populateMarketState(MarketState& state, size_t index) const {
    // Add SMA and RSI indicators
    if (index < smaFast_.size() && smaFast_[index] != 0.0) {
        state.smaFast = smaFast_[index];
    }
    if (index < smaSlow_.size() && smaSlow_[index] != 0.0) {
        state.smaSlow = smaSlow_[index];
    }
    if (index < rsi_.size() && rsi_[index] != 0.0 && !std::isnan(rsi_[index])) {
        state.rsi = rsi_[index];
    }

    // Add previous indicators for crossover detection
    if (index > 0) {
        if (index < smaFast_.size() && smaFast_[index-1] != 0.0) {
            state.prevSmaFast = smaFast_[index-1];
        }
        if (index < smaSlow_.size() && smaSlow_[index-1] != 0.0) {
            state.prevSmaSlow = smaSlow_[index-1];
        }
    }
}

Signal SMACrossoverStrategy::evaluate(const MarketState& state) const {
    // Try SMA crossover
    Signal sig = evaluateSMACrossover(state);
    if (sig != Signal::Hold) return sig;

    // Fall back to RSI
    return evaluateRSI(state);
}

Signal SMACrossoverStrategy::evaluateSMACrossover(const MarketState& state) const {
    if (!state.smaFast.has_value() || !state.smaSlow.has_value() ||
        !state.prevSmaFast.has_value() || !state.prevSmaSlow.has_value()) {
        return Signal::Hold;
    }

    double f = state.smaFast.value();
    double s = state.smaSlow.value();
    double fprev = state.prevSmaFast.value();
    double sprev = state.prevSmaSlow.value();

    // Golden cross
    if (fprev <= sprev && f > s) return Signal::Buy;

    // Death cross
    if (fprev >= sprev && f < s) return Signal::Sell;

    return Signal::Hold;
}

Signal SMACrossoverStrategy::evaluateRSI(const MarketState& state) const {
    if (!state.rsi.has_value()) return Signal::Hold;

    double val = state.rsi.value();
    if (val < 30.0) return Signal::Buy;
    if (val > 70.0) return Signal::Sell;

    return Signal::Hold;
}
