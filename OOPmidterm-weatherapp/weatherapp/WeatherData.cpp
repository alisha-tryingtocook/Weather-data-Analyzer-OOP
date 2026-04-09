#include "WeatherData.h"
#include "CSVReader.h"
#include <algorithm>
#include <iostream> //Debugging

WeatherData::WeatherData(const std::string& filename) {
    CSVReader reader(filename);
    auto data = reader.readCSV();

    for (const auto& [country, temps] : data) {
        for (const auto& [date, temp] : temps) {
            entries.emplace_back(date, temp, country);
        }
    }

    std::cout << "Loaded " << entries.size() << " entries from CSV file.\n";
}

std::vector<std::string> WeatherData::getKnownCountries() const {
    std::vector<std::string> countries;
    for (const auto& entry : entries) {
        if (std::find(countries.begin(), countries.end(), entry.getCountry()) == countries.end()) {
            countries.push_back(entry.getCountry());
        }
    }
    return countries;
}

std::vector<WeatherEntry> WeatherData::getEntries(const std::string& country, const std::string& startDate, const std::string& endDate) const {
    std::vector<WeatherEntry> filteredEntries;
    for (const auto& entry : entries) {
        if (entry.getCountry() == country && entry.getDate() >= startDate && entry.getDate() <= endDate) {
            filteredEntries.push_back(entry);
        }
    }
    return filteredEntries;
}

std::vector<CandlestickData> WeatherData::computeCandlestickData(const std::string& country, const std::string& startDate, const std::string& endDate) const {
    std::map<int, std::vector<std::pair<std::string, double>>> timeframeData;
    std::vector<WeatherEntry> countryEntries = getEntries(country, startDate, endDate);

    for (const auto& entry : countryEntries) {
        std::string date = entry.getDate();
        double temperature = entry.getTemperature();

        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int yearMonth = year * 100 + month;

        timeframeData[yearMonth].emplace_back(date, temperature);
    }

    std::vector<CandlestickData> candlestickData;

    for (const auto& entry : timeframeData) {
        int timeKey = entry.first;
        const auto& temperatures = entry.second;

        if (!temperatures.empty()) {
            double open = temperatures.front().second;
            double close = temperatures.back().second;
            double high = std::max_element(temperatures.begin(), temperatures.end(),
                                           [](const auto& lhs, const auto& rhs) {
                                               return lhs.second < rhs.second;
                                           })->second;
            double low = std::min_element(temperatures.begin(), temperatures.end(),
                                          [](const auto& lhs, const auto& rhs) {
                                              return lhs.second < rhs.second;
                                          })->second;

            std::string startDate = temperatures.front().first;
            std::string endDate = temperatures.back().first;

            std::string dateRange = startDate.substr(0,10) + " to " + endDate.substr(0,10);

            candlestickData.emplace_back(dateRange, open, high, low, close);
        }
    }

    std::cout << "Candlestick data:\n";
    for (const auto& candlestick : candlestickData) {
        std::cout << "Date Range: " << candlestick.date
                  << ", Open: " << candlestick.open
                  << ", High: " << candlestick.high
                  << ", Low: " << candlestick.low
                  << ", Close: " << candlestick.close << "\n";
    }

    return candlestickData;
}


//Single record
std::vector<CandlestickData> WeatherData::computeCandlestickData3(const std::string& country, const std::string& timeframe) const {
    std::map<int, std::vector<double>> timeframeData;
    std::vector<WeatherEntry> countryEntries = getEntries(country, "1980-01-01", "2019-12-31");

    for (const auto& entry : countryEntries) {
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
