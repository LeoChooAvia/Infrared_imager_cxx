#pragma once

#include <string>

#include "ColorPalette.hpp"
#include "InterpolationBase.hpp"

// перевод индексов списков в значения бэкенда
LeoChoo::InterpolationMethods methodFromIndex(int index);
LeoChoo::PaletteType paletteFromIndex(int index);

// форматирует температуру с двумя знаками после запятой
std::string formatTemperature(float value);
