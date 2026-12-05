#include "Parsers.hpp"

#include "consts.hpp"

#include <iomanip>
#include <sstream>


// ? убрать нереализованное?
LeoChoo::InterpolationMethods methodFromIndex(int index) {
    switch (index) { // переводим индекс в enum
        case Consts::INTERP_LINEAR_INDEX:     // linear
        case Consts::INTERP_BILINEAR_INDEX:   // bilinear
        case Consts::INTERP_ANTIALIAS_INDEX:  // antialias
            return LeoChoo::InterpolationMethods::BILINEAR;
        default:
            return LeoChoo::InterpolationMethods::NEAREST;
    }
}

LeoChoo::PaletteType paletteFromIndex(int index) {
    return index == Consts::PALETTE_IRON_INDEX ? LeoChoo::PaletteType::IRON
                                               : LeoChoo::PaletteType::BLACK_AND_WHITE;
}

std::string formatTemperature(float value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}
