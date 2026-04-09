#include "Candlestick.h"
#include <numeric>

//capture data in a pair with vector storing double type values

Candlestick::Candlestick(std::pair<std::string, std::vector<double>> data, double open) : open(open)
{
    const std::vector<double> &v = data.second;
    if (!v.empty())
    {
        date = data.first;
        close = std::accumulate(v.begin(), v.end(), 0.0) / v.size();
        high = *std::max(v.begin(), v.end());
        low = *std::min(v.begin(), v.end());
    }
}