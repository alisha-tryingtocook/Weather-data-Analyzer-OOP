#pragma once
#include <vector>
#include <string>
#include "CandlestickData.h"



//class file used for plottiog functionality
class TextPlotter {
public:
    static std::string plotCandlestick(const std::vector<CandlestickData>& data);
};