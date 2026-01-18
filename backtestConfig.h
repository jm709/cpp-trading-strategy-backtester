#ifndef BACKTESTCONFIG_H
#define BACKTESTCONFIG_H

#include <string>
#include <vector>
#include <memory>

class data;
class configBulder;

class backtestConfig {
public:
    
    double getInitialCapital() const; 
    double getSizingPercent() const;
    double getSlippage() const;
    double getCommision() const;
    double getRiskTolerance() const;
    const std::string& getStartTime() const;
    const std::string& getEndTime() const;
    const std::vector<std::string>& getSymbols() const;
    const std::vector<std::shared_ptr<data>>& getDataObjects() const;
    std::shared_ptr<data> getDataForSymbol(const std::string& symbol) const;

    double initialCapital;
    std::string startTime;
    std::string endTime;
    std::vector<std::string> symbols;
    double sizingPercent;
    double riskTolerance;
    double commission;
    double slippage;
    std::vector<std::shared_ptr<data>> dataObjects;


private:

    friend class configBuilder;
};

#endif // CONFIG_H

