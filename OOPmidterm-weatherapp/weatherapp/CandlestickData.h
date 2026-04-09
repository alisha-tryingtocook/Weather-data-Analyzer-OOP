#pragma once
#include <string>
#include <vector>

class CandlestickData {
public:
    CandlestickData(const std::string& date, double open, double high, double low, double close);
    std::string date;
    double open;
    double high;
    double low;
    double close;
};

std::vector<CandlestickData> computeCandlestickData(const std::string& filePath, const std::string& country, const std::string& timeframe);