#include <vector>
#include <string>
#include "CandlesData.h"

class WeatherBehave
{
public:
    WeatherBehave(const std::string &filename);
    std::vector<CandlesData> computeCandlesticks(const std::string &country, const std::string &timeframe);
    void plotCandlesticks(const std::vector<CandlesData> &candlesticks);
    std::vector<WeatherStats> filterData(const Date &startDate, const Date &endDate, const std::string &country, double minTemp, double maxTemp);

    std::vector<std::pair<int, double>> predictTemperature(const std::string &country, const Date &startDate, int yearsAhead);
    void plotTemperatureLineChart(const std::string& country, int forecastYears);
    void init();
    void printMenu();
private:
    std::vector<WeatherStats> data;
};