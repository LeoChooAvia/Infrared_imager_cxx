#include <iostream>

#include "Parser.hpp"

int main(/*args*/) try
{

    LeoChoo::ThermalImage image("../test_csvs/00001.CSV");


}

catch(const std::exception& e)
{
    std::cerr << e.what() << '\n';
}

catch(...)
{
    std::cerr << "Ooops! Something has been broken!\n";
}