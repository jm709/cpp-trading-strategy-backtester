#ifndef STRATEGY_FACTORY_H
#define STRATEGY_FACTORY_H

#include "trading_strategy.h"
#include "strategy_types.h"
#include "data.h"
#include "indicators.h"
#include <memory>

class StrategyFactory {
public:
    virtual std::unique_ptr<TradingStrategy> create(const StrategyParams& params,
                                             const data& d,
                                            const Indicators& ind) = 0;
    virtual StrategyParams collectParams(std::istream& in, std::ostream& out) = 0;
    virtual ~StrategyFactory() {}
};

class BollingerBandsFactory : public StrategyFactory {
public:
    std::unique_ptr<TradingStrategy> create(const StrategyParams& params,
                                             const data& d,
                                              const Indicators& ind) override;
    StrategyParams collectParams(std::istream& in, std::ostream& out) override;
};

class SMACrossoverFactory : public StrategyFactory {
public:
    std::unique_ptr<TradingStrategy> create(const StrategyParams& params,
                                              const data& d,
                                              const Indicators& ind) override;
    StrategyParams collectParams(std::istream& in, std::ostream& out) override;
};

#endif // STRATEGY_FACTORY_H
