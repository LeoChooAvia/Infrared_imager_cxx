#pragma once

#include "ColorPalette.hpp"
#include "InterpolationBase.hpp"

#include <string>

// Перевод индексов списков в значения бэкенда.
LeoChoo::InterpolationMethods method_from_index(int index);
LeoChoo::PaletteType palette_from_index(int index);

// Форматирует температуру с двумя знаками после запятой ("%.2f").
std::string format_temperature(float value);
