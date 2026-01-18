#ifndef BACKTEST_TRANSACTION_H
#define BACKTEST_TRANSACTION_H

#include <string>

class BacktestTransaction {
public:
    // Static factory method - call this for quick cash flow calculation
    static double executeTransaction(const std::string& symbol, double price,
                                    double commission, double slippage,
                                    bool isBuy, double quantity);
    
    // Constructor - use this when you need the full transaction object
    BacktestTransaction(const std::string& symbol, double price,
                       double commission, double slippage,
                       bool isBuy, double quantity);
    
    // Getters
    const std::string& getSymbol() const { return symbol_; }
    double getPrice() const { return price_; }
    double getCommission() const { return commission_; }
    double getSlippage() const { return slippage_; }
    bool isBuy() const { return isBuy_; }
    double getQuantity() const { return quantity_; }
    
    // Calculated values
    double getEffectivePrice() const;
    double getGrossAmount() const;
    double getNetCashFlow() const;
    
    // Utility
    std::string toString() const;

private:
    std::string symbol_;
    double price_;
    double commission_;
    double slippage_;
    bool isBuy_;
    double quantity_;
};

#endif // BACKTEST_TRANSACTION_H