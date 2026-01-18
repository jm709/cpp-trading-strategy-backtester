#ifndef INDICATORS_H
#define INDICATORS_H

#include "data.h"
#include <vector>

class Indicators {
private:
    // store a reference to the OHLC container owned by data
    const OpenHighLowCloses& ohlcs_;

public:
    // Constructor takes a data instance and stores a reference to its OHLCs
    explicit Indicators(const data& d);

    // Simple Moving Average on close prices
    std::vector<double> SMA(int period) const;

    // SMA computed over a date window (inclusive). Returns SMA values for the
    // windowed data (one value per input row in the window) in chronological order.
    std::vector<double> SMA(int period, const std::string& start, const std::string& end) const;

    // Relative Strength Index
    std::vector<double> RSI(int period) const;

    // RSI over a date window (inclusive)
    std::vector<double> RSI(int period, const std::string& start, const std::string& end) const;

    // Bollinger Band %B (position within bands)
    std::vector<double> BOLLINGER(int period, double numStdDev = 2.0) const;

    // Bollinger over date window (inclusive)
    std::vector<double> BOLLINGER(int period, const std::string& start, const std::string& end, double numStdDev = 2.0) const;

    // Close Signal Indicator - Returns values indicating position exit strength
    // Positive values suggest closing long positions, negative values suggest closing short positions
    // Based on mean reversion principle using price distance from moving average
    std::vector<double> CLOSE_SIGNAL(int period, double threshold = 0.02) const;

    // Close Signal over date window (inclusive)
    std::vector<double> CLOSE_SIGNAL(int period, const std::string& start, const std::string& end, double threshold = 0.02) const;

    // Helper: Get close prices from OHLC data (assumes each row is [o,h,l,c])
    std::vector<double> getClosePrices() const;
};

#endif // INDICATORS_H
