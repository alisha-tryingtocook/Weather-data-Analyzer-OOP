#pragma once
#include "WeatherEntry.h"
#include <vector>

//vector class for vector array of entries 

class WeatherEntries
{
public:
    WeatherEntries() {}
    WeatherEntries(std::vector<WeatherEntry> entries) : entries(entries) {}
    std::vector<WeatherEntry> entries;
};