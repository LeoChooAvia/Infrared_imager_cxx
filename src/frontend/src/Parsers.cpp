#include "Parsers.hpp"

#include "consts.hpp"

#include <cctype>
#include <cmath>
#include <cstdlib>

bool parse_float(const char* text, float& out) {
    if (!text || !*text) return false;

    char* end = nullptr;
    const float value = std::strtof(text, &end);
    if (end == text) return false;

    while (end && *end && std::isspace(static_cast<unsigned char>(*end))) ++end;
    if (!end || *end != '\0' || !std::isfinite(value)) return false;

    out = value;
    return true;
}

LeoChoo::InterpolationMethods method_from_index(int index) {
    switch (index) {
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
