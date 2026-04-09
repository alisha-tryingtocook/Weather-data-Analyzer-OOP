#include "WeatherEntry.h"

WeatherEntry::WeatherEntry(const std::string& date, double temperature, const std::string& country)
    : date(date), temperature(temperature), country(country) {}

std::string WeatherEntry::getDate() const {
    return date;
}

double WeatherEntry::getTemperature() const {
    return temperature;
}

std::string WeatherEntry::getCountry() const {
    return country;
}
