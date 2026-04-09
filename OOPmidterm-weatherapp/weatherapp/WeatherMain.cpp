#include "WeatherMain.h"
#include "Utility.h"
#include <iostream>
#include <vector>
#include <map>
#include "WeatherApp.h"
#include "WeatherStats.h"
#include "WeatherBehave.h"
#include "TextPlotter.h"
#include "WeatherData.h"

WeatherMain::WeatherMain() {}

void WeatherMain::init()
{
   //first step, read data.csv file and load into memory using class file weatherentries (stored as vector)
    std::cout << "Loading Data from CSV File, please wait  ....: " << std::endl; 
    weatherEntries = Utility::readCSV("data.csv");
    if (weatherEntries.entries.empty())
    {
        std::cerr << "Error: No data read from CSV file." << std::endl;
        return;
    }

    std::cout << "Successfully read " << weatherEntries.entries.size() << " entries from CSV file." << std::endl;

    while (true)
    {
        printMenu();

        int choice;
        std::cin >> choice;

        switch (choice)
        {
         case 1:
        {           //takes time to load data and to be read
            // std::cout << "1. Compute candlestick data\n";
              std::cout << "Loading Data from CSV File, please wait  ....: " << std::endl;
             WeatherApp app;
            app.computeCandlestickData();
            break;
        }
         case 2:
        {          //plotting candlesticks data with country code and year
            // std::cout << "2. Create text-based plot\n";
            std::cout << "Loading Data from CSV File, please wait  ....: "<< std::endl; 
            WeatherBehave analyzer("data.csv");
            std::string countryCode;
             std::cout << "Enter country code (AT,BE,BG,CH,CZ,DE,DK,EE,ES,FI,FR,GB,GR,HR,HU,IE,IT,LT,LU,LV,NL,NO,PL,PT,RO,SE,SI,SK): ";
            std::cin >> countryCode;
            std::string yearsAhead;
            std::cout << "Enter number of years: ";
            std::cin >> yearsAhead;
            auto candlesticks =analyzer.computeCandlesticks(countryCode, yearsAhead);
            analyzer.plotCandlesticks(candlesticks);
            break;
        }
        case 3:
        {
       std::cout << "Loading Data from CSV File, please wait  ....: "<< std::endl; 
     WeatherData weatherData("data.csv");
    std::string country, timeframe;
    std::cout << "Enter country code (AT,BE,BG,CH,CZ,DE,DK,EE,ES,FI,FR,GB,GR,HR,HU,IE,IT,LT,LU,LV,NL,NO,PL,PT,RO,SE,SI,SK): ";
    std::cin >> country;


    // Convert country code to corresponding CSV header
    
    if (country == "AT") {
        country = "AT_temperature";
    } else if (country == "BE") {
        country = "BE_temperature";
    } else if (country == "BG") {
        country = "BG_temperature";
    } else if (country == "CH") {
        country = "CH_temperature";
    } else if (country == "CZ") {
        country = "CZ_temperature";
    } else if (country == "DE") {
        country = "DE_temperature";
    } else if (country == "DK") {
        country = "DK_temperature";
    } else if (country == "EE") {
        country = "EE_temperature";
    } else if (country == "ES") {
        country = "ES_temperature";
    } else if (country == "FI") {
        country = "FI_temperature";
    } else if (country == "FR") {
        country = "FR_temperature";
    } else if (country == "GB") {
        country = "GB_temperature";
    } else if (country == "GR") {
        country = "GR_temperature";
    } else if (country == "HR") {
        country = "HR_temperature";
    } else if (country == "HU") {
        country = "HU_temperature";
    } else if (country == "IE") {
        country = "IE_temperature";
    } else if (country == "IT") {
        country = "IT_temperature";
    } else if (country == "LT") {
        country = "LT_temperature";
    } else if (country == "LU") {
        country = "LU_temperature";
    } else if (country == "LV") {
        country = "LV_temperature";
    } else if (country == "NL") {
        country = "NL_temperature";
    } else if (country == "NO") {
        country = "NO_temperature";
    } else if (country == "PL") {
        country = "PL_temperature";
    } else if (country == "PT") {
        country = "PT_temperature";
    } else if (country == "RO") {
        country = "RO_temperature";
    } else if (country == "SE") {
        country = "SE_temperature";
    } else if (country == "SI") {
        country = "SI_temperature";
    } else if (country == "SK") {
        country = "SK_temperature";
    } else {
        std::cout << "Invalid country code\n";
        return;
    }

    std::cout << "Enter timeframe (year for yearly or year-month for monthly,1980 to 2019): ";
    std::cin >> timeframe;
    //std::vector<CandlestickData> candlestickData = weatherData.computeCandlestickData(country, startDate, endDate);
   
    std::vector<CandlestickData> candlestickData = weatherData.computeCandlestickData3(country, timeframe);
    
    if (candlestickData.empty()) {
        std::cout << "No data available for the specified country and timeframe.\n";
    } else {
        // Use TextPlotter to plot candlestick data
         std::cout << "Calling text-plot ";
        std::string plot = TextPlotter::plotCandlestick(candlestickData);
        std::cout << plot;
    }
            
     // handleCandlestick();
            break;
        }
        case 4:
        {
            handlePrediction();
            break;
        }
        case 5:
        {
            std::cout << "Exiting program." << std::endl;
            return;
        }
        default:
        {
            std::cout << "Invalid choice. Please try again." << std::endl;
            break;
        }
        }
    }
}

void WeatherMain::handleCandlestick()
{
    std::string countryCode;
    std::cout << "Enter country code for candlestick plot: ";
    std::cin >> countryCode;

    auto candlesticks = Utility::computeCandlestick(weatherEntries);
    std::cout << "Computed " << candlesticks.size() << " total candlesticks." << std::endl;

    auto countryCandlesticks = std::vector<Candlestick>();

    for (const auto &c : candlesticks)
    {
        if (Utility::ccToString(c.cc) == countryCode)
        {
            countryCandlesticks.push_back(c);
        }
    }

    std::cout << "Found " << countryCandlesticks.size() << " candlesticks for " << countryCode << std::endl;

    if (countryCandlesticks.empty())
    {
        std::cout << "No data available for the specified country code." << std::endl;
    }
    else
    {
        plotCandlesticks(countryCandlesticks);
    }
}

void WeatherMain::handlePrediction()
{
    std::string countryCode;
    std::cout << "Enter country code for temperature prediction: ";
    std::cin >> countryCode;

    int yearsAhead;
    std::cout << "Enter number of years to predict: ";
    std::cin >> yearsAhead;

    // Compute historical average temperatures
    std::map<int, double> yearlyAvg;
    std::map<int, int> yearlyCount;
    for (const auto &entry : weatherEntries.entries)
    {
        int year = std::stoi(entry.utc_timestamp.substr(0, 4));
        double temp = entry.tempMap.at(Utility::stringToCC(countryCode));
        yearlyAvg[year] += temp;
        yearlyCount[year]++;
    }

    std::vector<std::pair<int, double>> historicalData;
    for (const auto &[year, sum] : yearlyAvg)
    {
        historicalData.emplace_back(year, sum / yearlyCount[year]);
    }
    std::sort(historicalData.begin(), historicalData.end());

    // Predict future temperatures
    auto predictedData = Utility::predictTemperature(weatherEntries, countryCode, yearsAhead);

    // Plot the data
    Utility::plotTemperatureLineChart(historicalData, predictedData);
}

//
void WeatherMain::printMenu()
{
    try
    {
    std::cout << "\nWeather App v1.0" << std::endl;
    std::cout << "1. Task 1-Compute candlestick data" << std::endl;
    std::cout << "2. Task 2-Create text-based plot" << std::endl;
    std::cout << "3: Task 3-Filter and plot" << std::endl;
    std::cout << "4: Task 4-Predict and plot temperature" << std::endl;
    std::cout << "5: Exit" << std::endl;
    std::cout << "Enter your choice: ";
       
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}

void WeatherMain::plotCandlesticks(const std::vector<Candlestick> &candlesticks)
{
    const int plotHeight = 20;
    const int plotWidth = candlesticks.size() * 4;

    double minTemp = candlesticks[0].low;
    double maxTemp = candlesticks[0].high;
    for (const auto &c : candlesticks)
    {
        minTemp = std::min(minTemp, c.low);
        maxTemp = std::max(maxTemp, c.high);
    }

    std::vector<std::string> plot(plotHeight + 1, std::string(plotWidth + 6, ' '));

    for (int i = 0; i < candlesticks.size(); ++i)
    {
        const auto &c = candlesticks[i];
        int x = i * 4 + 6;
        int openY = plotHeight - 1 - (c.open - minTemp) / (maxTemp - minTemp) * (plotHeight - 1);
        int closeY = plotHeight - 1 - (c.close - minTemp) / (maxTemp - minTemp) * (plotHeight - 1);
        int highY = plotHeight - 1 - (c.high - minTemp) / (maxTemp - minTemp) * (plotHeight - 1);
        int lowY = plotHeight - 1 - (c.low - minTemp) / (maxTemp - minTemp) * (plotHeight - 1);

        for (int y = highY; y <= lowY; ++y)
        {
            plot[y][x + 1] = '|';
        }

        char bodyChar = (c.open > c.close) ? '-' : '+';
        int startY = std::min(openY, closeY);
        int endY = std::max(openY, closeY);
        for (int y = startY; y <= endY; ++y)
        {
            plot[y][x] = bodyChar;
            plot[y][x + 1] = bodyChar;
            plot[y][x + 2] = bodyChar;
        }
    }

    // Add Y-axis
    for (int y = 0; y < plotHeight; ++y)
    {
        plot[y][5] = '|';
        if (y % 5 == 0)
        {
            double temp = maxTemp - (y * (maxTemp - minTemp) / (plotHeight - 1));
            std::string tempStr = std::to_string(static_cast<int>(temp));
            for (size_t i = 0; i < tempStr.length(); ++i)
            {
                plot[y][4 - i] = tempStr[tempStr.length() - 1 - i];
            }
        }
    }

    // Add X-axis
    for (int x = 6; x < plotWidth + 6; ++x)
    {
        plot[plotHeight][x] = '-';
    }
    for (int i = 0; i < candlesticks.size(); i += 5)
    {
        int x = i * 4 + 6;
        std::string yearStr = candlesticks[i].date;
        for (size_t j = 0; j < yearStr.length(); ++j)
        {
            plot[plotHeight][x + j] = yearStr[j];
        }
    }

    for (const auto &row : plot)
    {
        std::cout << row << std::endl;
    }
}

void WeatherMain::predictAndPlotTemperature()
{
    std::string countryCode;
    std::cout << "Enter country code: ";
    std::cin >> countryCode;

    int yearsAhead;
    std::cout << "Enter number of years to predict: ";
    std::cin >> yearsAhead;

    // Compute historical average temperatures
    std::map<int, double> yearlyAvg;
    std::map<int, int> yearlyCount;
    for (const auto &entry : weatherEntries.entries)
    {
        int year = std::stoi(entry.utc_timestamp.substr(0, 4));
        double temp = entry.tempMap.at(Utility::stringToCC(countryCode));
        yearlyAvg[year] += temp;
        yearlyCount[year]++;
    }

    std::vector<std::pair<int, double>> historicalData;
    for (const auto &[year, sum] : yearlyAvg)
    {
        historicalData.emplace_back(year, sum / yearlyCount[year]);
    }
    std::sort(historicalData.begin(), historicalData.end());

    // Predict future temperatures
    auto predictedData = Utility::predictTemperature(weatherEntries, countryCode, yearsAhead);

    // Plot the data
    Utility::plotTemperatureLineChart(historicalData, predictedData);
}