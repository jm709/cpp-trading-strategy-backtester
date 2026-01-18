#include "backtestTransaction.h"

// Static factory method implementation
double BacktestTransaction::executeTransaction(const std::string& symbol, double price,
                                              double commission, double slippage,
                                              bool isBuy, double quantity) {
    // Create temporary transaction object
    BacktestTransaction tx(symbol, price, commission, slippage, isBuy, quantity);
    // Return the calculated cash flow (object destroyed when function returns)
    return tx.getNetCashFlow();
}

// Constructor implementation
BacktestTransaction::BacktestTransaction(const std::string& symbol, double price,
                                        double commission, double slippage,
                                        bool isBuy, double quantity)
    : symbol_(symbol), price_(price), commission_(commission),
      slippage_(slippage), isBuy_(isBuy), quantity_(quantity) {}

// Calculate price with slippage applied
double BacktestTransaction::getEffectivePrice() const {
    if (isBuy_) {
        return price_ * (1.0 + slippage_);  // Buys get worse (higher price)
    } else {
        return price_ * (1.0 - slippage_);  // Sells get worse (lower price)
    }
}

// Calculate gross amount (before commission)
double BacktestTransaction::getGrossAmount() const {
    return getEffectivePrice() * quantity_;
}

// Calculate net cash flow (negative = money out, positive = money in)
double BacktestTransaction::getNetCashFlow() const {
    if (isBuy_) {
        return -(getGrossAmount() + commission_);  // Money out
    } else {
        return getGrossAmount() - commission_;      // Money in
    }
}

