#pragma once

#include "ColorPalette.hpp"
#include "InterpolationBase.hpp"

// Разбор пользовательского ввода и перевод индексов списков в значения бэкенда.
bool parse_float(const char* text, float& out);
LeoChoo::InterpolationMethods method_from_index(int index);
LeoChoo::PaletteType palette_from_index(int index);
