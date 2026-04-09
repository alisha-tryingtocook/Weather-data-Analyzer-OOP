#include "WeatherApp.h"
#include <iostream>
#include "WeatherApp.h"
#include "Utility.h"
#include <iostream>
#include <vector>
#include <map>
#include "TextPlotter.h"

WeatherApp::WeatherApp() : weatherData("data.csv") {}

void WeatherApp::init() {
    while (true) {
        printMenu();
        int option = getUserOption();
        processUserOption(option);
    }
}

void WeatherApp::printMenu() {
    std::cout << "1. Compute candlestick data\n";
    std::cout << "2. Create text-based plot\n";
    std::cout << "3. Filter and plot data\n";
    std::cout << "4. Predict and plot data\n";
    std::cout << "5. Exit\n";
}

int WeatherApp::getUserOption() {
    int option;
    std::cin >> option;
    return option;
}

void WeatherApp::processUserOption(int userOption) {
    switch (userOption) {
        case 1: computeCandlestickData(); break;
        case 2: createTextPlot(); break;
        case 3: filterAndPlotData(); break;
        case 4: predictAndPlotData(); break;
        case 5: exit(0);
        default: std::cout << "Invalid option\n";
    }
}

//based on user input displaying data on terminal according to countrycode start date and end date
void WeatherApp::computeCandlestickData() {
    std::string country, startDate, endDate;
    std::cout << "Enter country code (AT,BE,BG,CH,CZ,DE,DK,EE,ES,FI,FR,GB,GR,HR,HU,IE,IT,LT,LU,LV,NL,NO,PL,PT,RO,SE,SI,SK): ";
    std::cin >> country;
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
        country = "GB_temperature";
     } else if (country == "DK") {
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
        country = "GB_temperature";
     } else if (country == "GR") {
        country = "GR_temperature";
    } else if (country == "HR") {
        country = "HR_temperature";
    } else if (country == "HU") {
        country = "HU_temperature";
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

  

    std::cout << "Enter start date (YYYY-MM-DD): ";
    std::cin >> startDate;

    std::cout << "Enter end date (YYYY-MM-DD): ";
    std::cin >> endDate;

    //std::vector<CandlestickData> candlestickData = weatherData.computeCandlestickData(country, timeframe);
    std::vector<CandlestickData> candlestickData = weatherData.computeCandlestickData(country, startDate, endDate);

    if (candlestickData.empty()) {
        std::cout << "No data available for the specified country and timeframe.\n";
    } else {
    
    }
    }
  

void WeatherApp::createTextPlot() {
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

    std::cout << "Enter timeframe (year for yearly or year-month for monthly, e.g., 2000 or 2000-05): ";
    std::cin >> timeframe;

    std::vector<CandlestickData> candlestickData = weatherData.computeCandlestickData3(country, timeframe);

    if (candlestickData.empty()) {
        std::cout << "No data available for the specified country and timeframe.\n";
    } else {
        // Use TextPlotter to plot candlestick data
         std::cout << "Calling text-plot ";
        std::string plot = TextPlotter::plotCandlestick(candlestickData);
        std::cout << plot;
    }
}

void WeatherApp::filterAndPlotData() {

    
}

//based on statistics , future temperature data can be predicted
//data is used to plot on the terminal 
void WeatherApp::predictAndPlotData() {
    // Implementation for Task 4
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
        //sub string used to display data year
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