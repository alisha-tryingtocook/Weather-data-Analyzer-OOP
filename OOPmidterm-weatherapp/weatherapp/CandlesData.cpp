#include "CandlesData.h"
#include "WeatherStats.h"
#include <algorithm>

//this class file is used for storing data in suppport for data ananlysing class databehave
//in order to display open high low close data values this class in used

CandlesData::CandlesData(const Date &date, double open, double high, double low, double close)
    : date(date), open(open), high(high), low(low), close(close) {}

Date CandlesData::getDate() const { return date; }
double CandlesData::getOpen() const { return open; }
double CandlesData::getHigh() const { return high; }
double CandlesData::getLow() const { return low; }
double CandlesData::getClose() const { return close; }

WeatherStats::WeatherStats(const Date &date, const std::vector<double> &temperatures)
    : date(date), temperatures(temperatures) {}

Date WeatherStats::getDate() const { return date; }

double WeatherStats::getTemperature(const std::string &country) const
{
    auto it = std::find(countryList.begin(), countryList.end(), country);
    if (it != countryList.end())
    {
        return temperatures[std::distance(countryList.begin(), it)];
    }
    return 0.0;
}