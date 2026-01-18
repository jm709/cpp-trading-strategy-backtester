#include "trading_strategy.h"
#include <cmath>

TradingStrategy::TradingStrategy(const data& d, const Indicators& ind)
    : data_(d), ind_(ind) {}

MarketState TradingStrategy::getMarketState(size_t index) const {
    const auto& ohlcs = data_.get_ohlcs();

    MarketState state{ohlcs[index], index};

    // Let derived class populate its specific indicators
    populateMarketState(state, index);

    return state;
}

std::optional<MarketState> TradingStrategy::getMarketState(const std::string& timestamp) const {
    const auto& ohlcs = data_.get_ohlcs();
    for (size_t i = 0; i < ohlcs.size(); ++i) {
        if (ohlcs[i].time == timestamp) {
            return getMarketState(i);
        }
    }
    return std::nullopt;
}

std::vector<MarketState> TradingStrategy::getAllMarketStates() const {
    const auto& ohlcs = data_.get_ohlcs();
    std::vector<MarketState> states;
    states.reserve(ohlcs.size());

    for (size_t i = 0; i < ohlcs.size(); ++i) {
        states.push_back(getMarketState(i));
    }

    return states;
}
