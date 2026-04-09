#include "CandlestickData.h"
#include "CSVReader.h"
#include "WeatherEntry.h"
#include <fstream>
#include <sstream>
#include <map>
#include <algorithm>
#include <iostream>

CandlestickData::CandlestickData(const std::string& date, double open, double high, double low, double close)
    : date(date), open(open), high(high), low(low), close(close) {}

std::vector<CandlestickData> computeCandlestickData(const std::string& filePath, const std::string& country, const std::string& timeframe) {
    CSVReader reader(filePath);
    auto data = reader.readCSV();
    std::vector<WeatherEntry> entries;

    for (const auto& [countryCode, temps] : data) {
        for (const auto& [date, temp] : temps) {
            if (countryCode == country) {
                entries.emplace_back(date, temp, countryCode);
            }
        }
    }

    std::cout << "Loaded " << entries.size() << " entries for country " << country << " from CSV file.\n";

    std::map<int, std::vector<double>> timeframeData;

    for (const auto& entry : entries) {
        std::string date = entry.getDate();
        double temperature = entry.getTemperature();

        if (timeframe.length() == 4) { // Yearly
            int year = std::stoi(date.substr(0, 4));
            if (year == std::stoi(timeframe)) {
                timeframeData[year].push_back(temperature);
            }
        } else if (timeframe.length() == 7) { // Monthly
            int year = std::stoi(date.substr(0, 4));
            int month = std::stoi(date.substr(5, 2));
            int yearMonth = year * 100 + month;
            int specifiedYear = std::stoi(timeframe.substr(0, 4));
            int specifiedMonth = std::stoi(timeframe.substr(5, 2));
            int specifiedYearMonth = specifiedYear * 100 + specifiedMonth;

            if (yearMonth == specifiedYearMonth) {
                timeframeData[yearMonth].push_back(temperature);
            }
        }
    }

    std::vector<CandlestickData> candlestickData;

    for (const auto& entry : timeframeData) {
        int timeKey = entry.first;
        const auto& temperatures = entry.second;

        if (!temperatures.empty()) {
            double open = temperatures.front();
            double close = temperatures.back();
            double high = *std::max_element(temperatures.begin(), temperatures.end());
            double low = *std::min_element(temperatures.begin(), temperatures.end());

            std::string date;
            if (timeframe.length() == 4) { // Yearly
                date = std::to_string(timeKey);
            } else if (timeframe.length() == 7) { // Monthly
                int year = timeKey / 100;
                int month = timeKey % 100;
                date = std::to_string(year) + "-" + (month < 10 ? "0" : "") + std::to_string(month);
            }

            candlestickData.emplace_back(date, open, high, low, close);
        }
    }

    std::cout << "Candlestick data:\n";
    for (const auto& candlestick : candlestickData) {
        std::cout << "Date: " << candlestick.date
                  << ", Open: " << candlestick.open
                  << ", High: " << candlestick.high
                  << ", Low: " << candlestick.low
                  << ", Close: " << candlestick.close << "\n";
    }

    return candlestickData;
}
