#include "data.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>

data::data(const std::string &filename)
{
    ohlcs_ = tokendata(filename);
}

const OpenHighLowCloses& data::get_ohlcs() const noexcept
{
    return ohlcs_;
}

OpenHighLowCloses data::tokendata(const std::string &filename)
{
    OpenHighLowCloses ohlcs;

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return ohlcs; // empty
    }

    std::string line;

    // If the CSV has a header, skip it. If not, the first getline will be first data row.
    if (!std::getline(file, line)) return ohlcs; // empty file

    const int start_reading_col = 5; // inclusive (0-based index)
    const int end_reading_col = 8;   // inclusive
    const char delimiter = ';';

    while (std::getline(file, line)) {
        std::vector<std::string> fields;
        std::string field;
        std::stringstream ss(line);
        while (std::getline(ss, field, delimiter)) {
            fields.push_back(field);
        }

        if (fields.size() <= static_cast<size_t>(end_reading_col)) continue; // not enough columns

        // First field should be timestamp (e.g. 2025-10-15T00:00:00.000Z)
        auto trim = [](std::string s) {
            // remove surrounding spaces
            while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) s.erase(s.begin());
            while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
            // remove surrounding double quotes
            if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
                s = s.substr(1, s.size() - 2);
            }
            return s;
        };

        std::string ts = trim(fields[0]);

        try {
            std::string sOpen = trim(fields[start_reading_col]);
            std::string sHigh = trim(fields[start_reading_col + 1]);
            std::string sLow  = trim(fields[start_reading_col + 2]);
            std::string sClose= trim(fields[start_reading_col + 3]);

            double open  = std::stod(sOpen);
            double high  = std::stod(sHigh);
            double low   = std::stod(sLow);
            double close = std::stod(sClose);

            OHLC row;
            row.time = ts;
            row.open = open;
            row.high = high;
            row.low = low;
            row.close = close;

            ohlcs.push_back(std::move(row));
        } catch (...) {
            // skip malformed numeric lines
            continue;
        }
    }

    file.close();

    // CSV files are provided most-recent-first (newest row first).
    // reverse the vector to normalize the data for downstream code.
    std::reverse(ohlcs.begin(), ohlcs.end());
    return ohlcs;
}

const OHLC* data::getOHLCAtTime(const std::string& timestamp) const {
    for (const auto& ohlc : ohlcs_) {
        if (ohlc.time == timestamp) {
            return &ohlc;
        }
    }
    return nullptr;
}
