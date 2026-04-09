
#pragma once

#include "WeatherData.h"
#include "Candlestick.h"
#include "WeatherEntries.h"
#include <numeric>
#include <algorithm>
#include "TextPlotter.h"


class WeatherApp {
public:
    WeatherApp();
    void init();

//private:
    void printMenu();
    int getUserOption();
    void processUserOption(int userOption);
    void computeCandlestickData();
    void createTextPlot();
    void filterAndPlotData();
    void predictAndPlotData();

    WeatherData weatherData;
    WeatherEntries weatherEntries;
};

