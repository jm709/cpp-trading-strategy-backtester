#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>

// Typed OHLC row with timestamp and price fields.
struct OHLC {
    std::string time; // ISO8601 timestamp, e.g. 2025-10-15T00:00:00.000Z
    double open{0.0};
    double high{0.0};
    double low{0.0};
    double close{0.0};
};

// Container of OHLC rows
using OpenHighLowCloses = std::vector<OHLC>;

class data {
public:
    // Load CSV-like file in constructor (throws no exceptions; on error ohlcs_ is empty)
    explicit data(const std::string &filename);

    // Return read-only reference to internal OHLCs
    const OpenHighLowCloses& get_ohlcs() const noexcept;

    const OHLC* getOHLCAtTime(const std::string& timestamp) const;

private:
    OpenHighLowCloses ohlcs_;
    OpenHighLowCloses tokendata(const std::string &filename);
};

#endif // DATA_H
