#ifndef BACKTESTPORTFOLIO_H
#define BACKTESTPORTFOLIO_H

#include "backtestConfig.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <optional>

class backtestPortfolio {
private:
    double capital_;
    double sizingPercent_;
    double commission_;
    double slippage_;
    std::vector<std::string> symbols_;

    void addPosition(const std::string& symbol, double quantity, double avgPrice);
    
    void updateCapital(double amount);
    
    // Map: symbol -> {quantity, avgPrice}
    std::unordered_map<std::string, std::vector<double>> positions_;

    // Current market prices (for valuation)
    std::unordered_map<std::string, double> currentPrices_;

public:
    backtestPortfolio(const backtestConfig& config);

    double getPortfolioValue();

    double transaction(const std::string& symbol, double price, bool isBuy);

    bool closePosition(const std::string& symbol, double price);

    double smartTransaction(const std::string& symbol, double price, bool isBuy);

    void sellAll();

    double getCapital() const;
    
    double getTotalPositionsValue() const;

    double calculatePositionSize(const std::string& symbol, double price);
    
    void updatePositionValue(const std::string& symbol, double currentPrice);

    std::optional<std::pair<double, double>> getPosition(const std::string& symbol) const;
};

#endif
