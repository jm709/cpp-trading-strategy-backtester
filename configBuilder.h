#ifndef CONFIGBUILDER_H
#define CONFIGBUILDER_H

#include "backtestConfig.h"
#include "data.h"
#include <vector>
#include <string>
#include <memory>

class configBuilder{
public:
    configBuilder () {
        config = new backtestConfig();
    }

    configBuilder& setInitialCapital(double capital);

    configBuilder& setStartTime(const std::string& start);

    configBuilder& setEndTime(const std::string& end);

    configBuilder& setSizingPercent(double percent);

    configBuilder& setCommision(double percent);

    configBuilder& setSlippage(double slippage);

    configBuilder& setRiskTolerance(double riskTolerance);

    configBuilder& addSymbol(const std::string& symbol);

    configBuilder& setSymbols(const std::vector<std::string>& symbols);

    backtestConfig build();

private:
    backtestConfig* config;
};

#endif
