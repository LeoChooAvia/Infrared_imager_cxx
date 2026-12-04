#pragma once

#include "ThermalImage.hpp"

// Обёртка над ThermalImage для перерисовки с заданным диапазоном температур.
class FrontThermalImage : public LeoChoo::ThermalImage {
public:
    using LeoChoo::ThermalImage::ThermalImage;

    void render_range(float min_value, float max_value);
};
