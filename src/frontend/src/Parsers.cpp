#include "Parsers.hpp"

#include "consts.hpp"

#include <iomanip>
#include <sstream>


// ? Убрать нереализованное?
LeoChoo::InterpolationMethods method_from_index(int index) {
    switch (index) { // переводим индекс в enum
        case Consts::INTERP_LINEAR_INDEX:     // LINEAR
        case Consts::INTERP_BILINEAR_INDEX:   // BILINEAR
        case Consts::INTERP_ANTIALIAS_INDEX:  // ANTIALIAS
            return LeoChoo::InterpolationMethods::BILINEAR;
        default:
            return LeoChoo::InterpolationMethods::NEAREST;
    }
}

LeoChoo::PaletteType palette_from_index(int index) {
    return index == Consts::PALETTE_IRON_INDEX ? LeoChoo::PaletteType::IRON
                                               : LeoChoo::PaletteType::BLACK_AND_WHITE;
}

std::string format_temperature(float value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}
