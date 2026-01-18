#include "backtestConfig.h"


double backtestConfig::getInitialCapital() const {
    return initialCapital;
}

double backtestConfig::getSizingPercent() const {
    return sizingPercent;
}

double backtestConfig::getSlippage() const{
    return slippage;
}

double backtestConfig::getCommision() const{
    return commission;
}

double backtestConfig::getRiskTolerance() const {
    return riskTolerance;
}

const std::string& backtestConfig::getStartTime() const {
    return startTime;
}

const std::string& backtestConfig::getEndTime() const {
    return endTime;
}

const std::vector<std::string>& backtestConfig::getSymbols() const {
    return symbols;
}

const std::vector<std::shared_ptr<data>>& backtestConfig::getDataObjects() const {
    return dataObjects;
}

std::shared_ptr<data> backtestConfig::getDataForSymbol(const std::string& symbol) const {
    // Find the index of the symbol
    for (size_t i = 0; i < symbols.size(); ++i) {
        if (symbols[i] == symbol) {
            return dataObjects[i];
        }
    }
    return nullptr;  // Symbol not found
}
