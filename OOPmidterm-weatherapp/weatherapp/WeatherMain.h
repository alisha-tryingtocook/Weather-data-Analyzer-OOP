#pragma once

#include "Candlestick.h"
#include "WeatherEntries.h"
#include <numeric>
#include <algorithm>

//class file for initialization eg. for menu display and user options
//data read from CSV file is stored in class WeatherEntries as private member 
//public member functions displayed in the class file, display purposes
class WeatherMain
{
public:
    WeatherMain();
    void init();
    void printMenu();
    void handleCandlestick();
    void handlePrediction();
    void plotCandlesticks(const std::vector<Candlestick> &candlesticks);
    void predictAndPlotTemperature();

private:
    WeatherEntries weatherEntries;
};