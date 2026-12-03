#include <iostream>

#include "ThermalImage.hpp"

using namespace LeoChoo;

int main(/*args*/) try
{

    // LeoChoo::RawImage raw_image("../test_csvs/00005.CSV");
    // NormalizedImage normalized_image{raw_image};
    // TerminalGraphic terminal_graphic{raw_image, normalized_image};

    // terminal_graphic.printNormalized(std::cout);
    // terminal_graphic.printASCII(std::cout);
    // terminal_graphic.printUNICODE(std::cout);

    ThermalImage ti{"../test_csvs/00005.CSV"};

    ti.printASCII(std::cout);
}

catch(const std::exception& e)
{
    std::cerr << e.what() << '\n';
}

catch(...)
{
    std::cerr << "Ooops! Something has been broken!\n";
}