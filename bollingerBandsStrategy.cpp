#include "trading_strategy.h"
#include <cmath>

BollingerBandsStrategy::BollingerBandsStrategy(const data& d, const Indicators& ind,
                                               int period, double numStdDev,
                                               int closePeriod, double closeThreshold)
    : TradingStrategy(d, ind),
    bbPeriod_(period), bbStdDev_(numStdDev),
    closePeriod_(closePeriod), closeThreshold_(closeThreshold)
{
    try {
        bollingerB_ = ind_.BOLLINGER(period, numStdDev);
    } catch (...) {
        bollingerB_.clear();
    }
    
    try {
        closeSignal_ = ind_.CLOSE_SIGNAL(closePeriod_, closeThreshold_);
    } catch (...) {
        closeSignal_.clear();
    }
}

void BollingerBandsStrategy::populateMarketState(MarketState& state, size_t index) const {
    if (index < bollingerB_.size() && bollingerB_[index] != 0.0 &&
        !std::isnan(bollingerB_[index])) {
        state.bollingerB = bollingerB_[index];
    }
    if (index < closeSignal_.size() && closeSignal_[index] != 0.0 &&
        !std::isnan(closeSignal_[index])) {
        state.closeSignal = closeSignal_[index];
    }
}

Signal BollingerBandsStrategy::evaluate(const MarketState& state) const {
    // Check for close signals first (highest priority)
    Signal closeSig = evaluateCloseSignal(state);
    if (closeSig != Signal::Hold) return closeSig;

    if (!state.bollingerB.has_value()) return Signal::Hold;

    double percentB = state.bollingerB.value();

    if (percentB < 0.0) return Signal::Buy;
    if (percentB > 1.0) return Signal::Sell;

    return Signal::Hold;
}

Signal BollingerBandsStrategy::evaluateCloseSignal(const MarketState& state) const {
    if (!state.closeSignal.has_value()) return Signal::Hold;

    double signal = state.closeSignal.value();
    
    // Positive signal means price is above MA (close long positions)
    if (signal > 0.5) return Signal::CloseLong;
    
    // Negative signal means price is below MA (close short positions)
    if (signal < -0.5) return Signal::CloseShort;

    return Signal::Hold;
}
