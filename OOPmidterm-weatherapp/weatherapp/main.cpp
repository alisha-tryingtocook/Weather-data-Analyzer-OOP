#include "WeatherApp.h"
#include <iostream>
#include "WeatherMain.h"


//entry point program 
//try and catch is used for excution and exception handling
int main() {
    try 
    {
    
       WeatherMain WeatherMain;
       WeatherMain.init();

    }
    catch ( const std::exception& e)
    {
        std::cerr << "An error occured:" << e.what() << std::endl;
    }
    
    return 0;
}