#pragma once
#include <string>
#include <map>

enum class CountryCode
{
    AT,BE,BG,CH,CZ,DE,DK,EE,ES,FI,FR,GB,GR,HR,HU,IE,IT,LT,LU,LV,NL,NO,PL,PT,RO,SE,SI,SK,UNKNOWN
};

class WeatherEntry
{
public:
    std::string date;
    double temperature;
    std::string country;
    std::string utc_timestamp;
    std::map<CountryCode, double> tempMap;
    WeatherEntry(const std::string& date, double temperature, const std::string& country);
     std::string getDate() const;
    double getTemperature() const;
     std::string getCountry() const;

    WeatherEntry() {}
    WeatherEntry(std::string timestamp, std::map<CountryCode, double> temps)
        : utc_timestamp(timestamp), tempMap(temps) {}

  // private:
   
};
