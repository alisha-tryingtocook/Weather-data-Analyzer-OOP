#include "TextPlotter.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include "CandlestickData.h"

//plotting filter candlestick
//this class used for plotting candlestick data for a filtered single candlestick

std::string TextPlotter::plotCandlestick(const std::vector<CandlestickData>& data) {
    // TODO: Implement candlestick plot
     if (data.empty()) {
        return "No data to plot.\n";
    }

    std::ostringstream oss;

    // Determine the plot range
    double minY = std::min_element(data.begin(), data.end(), [](const CandlestickData& a, const CandlestickData& b) { return a.low < b.low; })->low;
    double maxY = std::max_element(data.begin(), data.end(), [](const CandlestickData& a, const CandlestickData& b) { return a.high > b.high; })->high;

    int plotHeight = 20; // Number of rows for the plot
    int plotWidth = data.size(); // Number of columns for the plot

    // Create a 2D grid for the plot
    std::vector<std::vector<char>> grid(plotHeight, std::vector<char>(plotWidth, ' '));

    // Map values to grid
    for (size_t i = 0; i < data.size(); ++i) {
        const auto& candle = data[i];
        int openY = static_cast<int>((candle.open - minY) / (maxY - minY) * (plotHeight - 1));
        int closeY = static_cast<int>((candle.close - minY) / (maxY - minY) * (plotHeight - 1));
        int highY = static_cast<int>((candle.high - minY) / (maxY - minY) * (plotHeight - 1));
        int lowY = static_cast<int>((candle.low - minY) / (maxY - minY) * (plotHeight - 1));

        // Ensure highY is the highest and lowY is the lowest
        if (highY < lowY) std::swap(highY, lowY);

        // Plot high-low line
        for (int y = lowY; y <= highY; ++y) {
            grid[plotHeight - 1 - y][i] = '|';
        }

        // Plot open and close lines
        grid[plotHeight - 1 - openY][i] = (candle.open < candle.close) ? '_' : '-';
        grid[plotHeight - 1 - closeY][i] = (candle.open < candle.close) ? '-' : '_';
    }

    // Render the grid to the output string stream
    for (const auto& row : grid) {
        for (char cell : row) {
            oss << cell;
        }
        oss << '\n';
    }

    // Print x-axis labels
    oss << std::string(plotWidth, '-') << '\n';
    for (size_t i = 0; i < data.size(); ++i) {
        oss << data[i].date.substr(2, 3); // Print abbreviated date
    }
    oss << '\n';

    return oss.str();
    
}

// std::string TextPlotter::plotLine(const std::vector<std::pair<std::string, double>>& data) {
//     // TODO: Implement line plot
//     return "";
// }