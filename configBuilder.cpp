#include "configBuilder.h"
#include "data.h"
#include <stdexcept>
#include <vector>
#include <iostream>

configBuilder& configBuilder::setInitialCapital(double capital) {
    config->initialCapital = capital;
    return *this;
}

configBuilder& configBuilder::setSizingPercent(double percent) {
    config->sizingPercent = percent;
    return *this;
}

configBuilder& configBuilder::setCommision(double constant){
    config->commission = constant;
    return *this;
}

configBuilder& configBuilder::setSlippage(double slippage){
    config->slippage = slippage;
    return *this;
}

configBuilder& configBuilder::setRiskTolerance(double tolerance){
    config->riskTolerance = tolerance;
    return *this;
}


configBuilder& configBuilder::setStartTime(const std::string& startT) {
    config->startTime = startT;
    return *this;
}

configBuilder& configBuilder::setEndTime(const std::string& end) {
    config->endTime = end;
    return *this;
}

configBuilder& configBuilder::addSymbol(const std::string& symbol) {
    config->symbols.push_back(symbol);
    std::string filepath = "../../backtestData/"+symbol+".csv";
    try {
        auto datapair = std::make_shared<data>(filepath);
        config->dataObjects.push_back(datapair);
    } catch (const std::exception& e) {
        std::cerr << "Error loading data for " << symbol << ": " << e.what() << "\n";
        throw;
    }

    return *this;
}
configBuilder& configBuilder::setSymbols(const std::vector<std::string>& symbols) {
    config->symbols.clear();
    config->dataObjects.clear();

    for (const auto& symbol : symbols){
        addSymbol(symbol);
    }

    return *this;
}

backtestConfig configBuilder::build() {
    // Validation
    if (config->symbols.empty()) {
        throw std::invalid_argument("At least one symbol must be specified");
    }
    if (config->initialCapital <= 0.0) {
        throw std::invalid_argument("Initial capital must be positive");
    }
    if (config->startTime > config->endTime) {
        throw std::invalid_argument("Start time must be after end time");
    }
    if (config->dataObjects.size() != config->symbols.size()) {
        throw std::invalid_argument("Data loading failed for one or more symbols");
    }
    return *config;
}
