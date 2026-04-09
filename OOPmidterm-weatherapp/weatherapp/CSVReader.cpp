#include "CSVReader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

CSVReader::CSVReader(const std::string& filename) : filename(filename) {}

std::map<std::string, std::vector<std::pair<std::string, double>>> CSVReader::readCSV() {
    std::map<std::string, std::vector<std::pair<std::string, double>>> data;
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open file");
    }

    std::string line;
    // Read the header
    std::getline(file, line);
    std::stringstream ss(line);
    std::string dateHeader;
    std::getline(ss, dateHeader, ',');  // Skipping the date column header
    std::vector<std::string> countries;
    std::string country;
    while (std::getline(ss, country, ',')) {
        countries.push_back(country);
        data[country] = std::vector<std::pair<std::string, double>>();
    }


    // Read the data
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string date;
        std::getline(ss, date, ',');

        for (const auto& country : countries) {
            std::string tempStr;
            if (std::getline(ss, tempStr, ',')) {
                double temperature = std::stod(tempStr);
                data[country].emplace_back(date, temperature);
            }
        }
    }

    file.close();
    return data;
}
