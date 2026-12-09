#include "Parsers.hpp"

#include "consts.hpp"

#include <iomanip>
#include <sstream>


LeoChoo::InterpolationMethods methodFromIndex(int index) {
    switch (index) {
        case Consts::INTERP_BOX_INDEX:
            return LeoChoo::InterpolationMethods::NEAREST;
        case Consts::INTERP_BILINEAR_INDEX:
            return LeoChoo::InterpolationMethods::BILINEAR;
        default:
            return LeoChoo::InterpolationMethods::NEAREST;
    }
}

LeoChoo::PaletteType paletteFromIndex(int index) {
    switch (index) {
        case Consts::PALETTE_IRON_INDEX:
            return LeoChoo::PaletteType::IRON;
        case Consts::PALETTE_BLACK_AND_WHITE_INDEX:
            return LeoChoo::PaletteType::BLACK_AND_WHITE;
        case Consts::PALETTE_HIGH_CONTRAST_INDEX:
            return LeoChoo::PaletteType::HIGH_CONTRAST;
        default:
            return LeoChoo::PaletteType::BLACK_AND_WHITE;
    }
}

std::string formatTemperature(float value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}
