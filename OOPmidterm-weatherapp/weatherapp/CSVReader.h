
#pragma once

#include <vector>
#include <string>
#include <map>

//class is used for reading the data.csv
//csv data is read to produce output data for mapping 
//map library used c++

class CSVReader {
public:
    CSVReader(const std::string& filename);
    std::map<std::string, std::vector<std::pair<std::string, double>>> readCSV();

private:
    std::string filename;
};

