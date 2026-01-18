#include "indicators.h"
#include "data.h"

#include <stdexcept>
#include <cmath>

Indicators::Indicators(const data& d)
    : ohlcs_(d.get_ohlcs())
{
}

std::vector<double> Indicators::getClosePrices() const
{
    std::vector<double> closes;
    closes.reserve(ohlcs_.size());

    for (const auto &r : ohlcs_) {
        closes.push_back(r.close);
    }

    return closes;
}

std::vector<double> Indicators::SMA(int period) const {
    const std::vector<double> data = getClosePrices();
    std::vector<double> sma(data.size(), 0.0);

    if (period <= 0 || period > static_cast<int>(data.size())) {
        throw std::invalid_argument("Invalid period for SMA");
    }

    double sum = 0.0;

    // Calculate first SMA value
    for (int i = 0; i < period; i++) {
        sum += data[i];
    }
    sma[period - 1] = sum / period;

    // Rolling calculation for remaining values
    for (size_t i = period; i < data.size(); i++) {
        sum -= data[i - period];
        sum += data[i];
        sma[i] = sum / period;
    }

    return sma;
}

std::vector<double> Indicators::RSI(int period) const {
    const std::vector<double> data = getClosePrices();
    std::vector<double> rsi(data.size(), 0.0);

    if (period <= 0 || period >= static_cast<int>(data.size())) {
        throw std::invalid_argument("Invalid period for RSI");
    }

    std::vector<double> gains(data.size(), 0.0);
    std::vector<double> losses(data.size(), 0.0);

    // Calculate price changes
    for (size_t i = 1; i < data.size(); i++) {
        double change = data[i] - data[i - 1];
        if (change > 0) {
            gains[i] = change;
            losses[i] = 0.0;
        } else {
            gains[i] = 0.0;
            losses[i] = -change;  // Store as positive value
        }
    }

    // Calculate initial average gain/loss
    double avgGain = 0.0;
    double avgLoss = 0.0;

    for (int i = 1; i <= period; i++) {
        avgGain += gains[i];
        avgLoss += losses[i];
    }
    avgGain /= period;
    avgLoss /= period;

    // Calculate RSI using smoothed averages (Wilder's smoothing)
    for (size_t i = period; i < data.size(); i++) {
        if (i == static_cast<size_t>(period)) {
            // First RSI value
            if (avgLoss == 0.0) {
                rsi[i] = 100.0;
            } else {
                double rs = avgGain / avgLoss;
                rsi[i] = 100.0 - (100.0 / (1.0 + rs));
            }
        } else {
            // Smoothed averages
            avgGain = ((avgGain * (period - 1)) + gains[i]) / period;
            avgLoss = ((avgLoss * (period - 1)) + losses[i]) / period;

            if (avgLoss == 0.0) {
                rsi[i] = 100.0;
            } else {
                double rs = avgGain / avgLoss;
                rsi[i] = 100.0 - (100.0 / (1.0 + rs));
            }
        }
    }

    return rsi;
}

std::vector<double> Indicators::BOLLINGER(int period, double numStdDev) const {
    const std::vector<double> data = getClosePrices();
    std::vector<double> bollingerB(data.size(), 0.0);

    if (period <= 0 || period > static_cast<int>(data.size())) {
        throw std::invalid_argument("Invalid period for Bollinger Bands");
    }

    std::vector<double> sma = SMA(period);
    std::vector<double> stdDev(data.size(), 0.0);

    // Calculate standard deviation for each point
    for (size_t i = period - 1; i < data.size(); i++) {
        double sumSquares = 0.0;
        for (size_t j = i - period + 1; j <= i; j++) {
            double diff = data[j] - sma[i];
            sumSquares += diff * diff;
        }
        stdDev[i] = std::sqrt(sumSquares / period);
    }

    // Calculate %B (percentage position within bands)
    // %B = (Price - Lower Band) / (Upper Band - Lower Band)
    // Where: Lower Band = SMA - (stdDev * numStdDev)
    //        Upper Band = SMA + (stdDev * numStdDev)
    for (size_t i = period - 1; i < data.size(); i++) {
        double bandWidth = 2.0 * numStdDev * stdDev[i];
        if (bandWidth == 0.0) {
            bollingerB[i] = 0.5;  // Price at middle when no volatility
        } else {
            bollingerB[i] = (data[i] - (sma[i] - numStdDev * stdDev[i])) / bandWidth;
        }
    }

    return bollingerB;
}

std::vector<double> Indicators::CLOSE_SIGNAL(int period, double threshold) const {
    const std::vector<double> data = getClosePrices();
    std::vector<double> closeSignal(data.size(), 0.0);

    if (period <= 0 || period > static_cast<int>(data.size())) {
        throw std::invalid_argument("Invalid period for CLOSE_SIGNAL");
    }

    std::vector<double> sma = SMA(period);

    // Calculate close signal based on price deviation from SMA
    // Positive signal: price is above SMA by threshold (close long)
    // Negative signal: price is below SMA by threshold (close short)
    for (size_t i = period - 1; i < data.size(); i++) {
        double deviation = (data[i] - sma[i]) / sma[i];
        
        if (std::abs(deviation) >= threshold) {
            // Normalize signal to range [-1, 1]
            closeSignal[i] = deviation / threshold;
            // Cap at ±1
            if (closeSignal[i] > 1.0) closeSignal[i] = 1.0;
            if (closeSignal[i] < -1.0) closeSignal[i] = -1.0;
        } else {
            closeSignal[i] = 0.0;
        }
    }

    return closeSignal;
}
