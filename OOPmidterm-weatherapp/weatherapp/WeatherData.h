#pragma once


#include <vector>
#include <string>
#include "WeatherEntry.h"
#include "CandlestickData.h"

//class file which includes vector of entries and computing candlestickdata, retrieve known countries and entries 

class WeatherData {
public:
    WeatherData(const std::string& filename);
    std::vector<std::string> getKnownCountries() const;
    std::vector<WeatherEntry> getEntries(const std::string& country, const std::string& startDate, const std::string& endDate) const;
    std::vector<CandlestickData> computeCandlestickData(const std::string& country, const std::string& startDate, const std::string& endDate) const;
    std::vector<CandlestickData> computeCandlestickData3(const std::string& country, const std::string& timeframe) const; //filtered candlestick by date range - task3

private:
    std::vector<WeatherEntry> entries;
};

