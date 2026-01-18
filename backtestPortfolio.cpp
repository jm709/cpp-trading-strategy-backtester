#include "backtestPortfolio.h"
#include "backtestTransaction.h"

#include <stdexcept>
#include <iostream>
#include <cmath>

//Create a new portfolio with settings based on the configs configuration
backtestPortfolio::backtestPortfolio(const backtestConfig& config) {
    capital_ = config.getInitialCapital();
    symbols_ = config.getSymbols();
    sizingPercent_ = config.getSizingPercent();
    slippage_ = config.getSlippage();
    commission_ = config.getCommision();
}

//performs a transaction and adds the resulting position to the portfolio
double backtestPortfolio::transaction(const std::string& symbol, double price,
                        bool isBuy) 
    {
        double quantity = calculatePositionSize(symbol, price);
        double cashflow = BacktestTransaction::executeTransaction(symbol, price, commission_,
        slippage_, isBuy, quantity);
        if (isBuy){
            std::cout << "Buying: "<< quantity<< " of " << symbol << " at " << price << "\n";
        }
        else {
            std::cout << "Selling: "<< quantity << " of " << symbol << " at " << price << "\n";
        }
        updateCapital(cashflow);

        double avgPrice;

        if (commission_ != 0){ avgPrice = price + (commission_ / quantity); }
        else { avgPrice = price; }
        
        if (isBuy) {
            addPosition(symbol, quantity, avgPrice);
        } else {
            addPosition(symbol, -quantity, avgPrice);
        }

        return cashflow;
    }

double backtestPortfolio::calculatePositionSize(const std::string& symbol, double price){
    double cashToUse = capital_ * sizingPercent_;
    
    // Account for commission in position sizing
    double quantity = (cashToUse - commission_) / (price * (1.0 + slippage_));
    
    // Make sure we have enough cash
    if (quantity < 0) {
        return 0.0;
    }
    
    return quantity;

}

void backtestPortfolio::addPosition(const std::string& symbol, double quantity, double avgPrice) {        
    try {
        // If a position already exists
        std::vector<double>& posData = positions_.at(symbol);
        double currentQuantity = posData[0];
        std::cout << "Old Position: "<< currentQuantity << "\n";
        double currentAvgPrice = posData[1];
        
        double newQuantity = currentQuantity + quantity;
        std::cout << "New Position: "<< newQuantity << "\n";
        
        if (newQuantity == 0) {
            // Position closed
            positions_.erase(symbol);
        } else if (newQuantity > 0) {
            // Adding to position or opening new long
            if (currentQuantity >= 0) {
                // Calculate new average price
                double newAvgPrice = ((currentAvgPrice * currentQuantity) + (avgPrice * quantity)) / newQuantity;
                positions_[symbol] = {newQuantity, newAvgPrice};
            } else {
                // Covering short then going long
                positions_[symbol] = {newQuantity, avgPrice};
            }
        } else {
            // Reducing position or going short
            positions_[symbol] = {newQuantity, avgPrice};
        }
    } 
    catch (const std::out_of_range& e) {
        // If there is no current position, create a new position
        positions_[symbol] = {quantity, avgPrice};
    }
}

std::optional<std::pair<double, double>> backtestPortfolio::getPosition(const std::string& symbol) const {
    auto it = positions_.find(symbol);
    if (it != positions_.end() && it->second.size() == 2) {
        return std::make_pair(it->second[0], it->second[1]);  // {quantity, avgPrice}
    }
    return std::nullopt;
}

void backtestPortfolio::updateCapital(double amount){
    capital_ = capital_ + amount;
}

double backtestPortfolio::getCapital() const{
    return capital_;
}

double backtestPortfolio::getTotalPositionsValue() const {
    double totalValue = 0.0;
    
    for (const auto& [symbol, posData] : positions_) {
        double quantity = posData[0];
        // Get current price
        auto priceIt = currentPrices_.find(symbol);
        if (priceIt != currentPrices_.end()) {
            totalValue += quantity * priceIt->second;
        }
    }
    
    return totalValue;
}

void backtestPortfolio::updatePositionValue(const std::string& symbol, double currentPrice) {
    currentPrices_[symbol] = currentPrice;
}

bool backtestPortfolio::closePosition(const std::string& symbol, double price) {
    // Get current position
    auto positionOpt = getPosition(symbol);
    
    if (!positionOpt.has_value()) {
        // No position to close
        return false;
    }
    
    double quantity = positionOpt->first;  // Current position quantity
    
    if (quantity == 0.0) {
        return false;
    }
    
    // Determine if we need to buy or sell to close
    bool isBuy = (quantity < 0);  // If short (negative), buy to close; if long (positive), sell to close
    double closeQuantity = std::abs(quantity);
    
    // Execute transaction with exact quantity to close position
    double cashflow = BacktestTransaction::executeTransaction(symbol, price, commission_,
                                                               slippage_, isBuy, closeQuantity);
    
    if (isBuy) {
        std::cout << "Closing short: Buying " << closeQuantity << " of " << symbol << " at " << price << "\n";
    } else {
        std::cout << "Closing long: Selling " << closeQuantity << " of " << symbol << " at " << price << "\n";
    }
    
    updateCapital(cashflow);
    
    // Update position (should remove it since we're closing)
    double avgPrice;
    if (commission_ != 0) { 
        avgPrice = price + (commission_ / closeQuantity); 
    } else { 
        avgPrice = price; 
    }
    
    if (isBuy) {
        addPosition(symbol, closeQuantity, avgPrice);
    } else {
        addPosition(symbol, -closeQuantity, avgPrice);
    }
    
    return true;
}

double backtestPortfolio::smartTransaction(const std::string& symbol, double price, bool isBuy) {
    // Check if we have an existing position
    auto positionOpt = getPosition(symbol);
    
    double totalCashflow = 0.0;
    
    if (positionOpt.has_value()) {
        double currentQuantity = positionOpt->first;
        
        // Check if position is in opposite direction
        bool isLong = (currentQuantity > 0);
        bool isShort = (currentQuantity < 0);
        
        if ((isBuy && isShort) || (!isBuy && isLong)) {
            // Opposite direction - close existing position first
            std::cout << "Opposite position detected. Closing existing position first.\n";
            closePosition(symbol, price);
        }
    }
    
    // Now execute the new transaction
    totalCashflow = transaction(symbol, price, isBuy);
    
    return totalCashflow;
}