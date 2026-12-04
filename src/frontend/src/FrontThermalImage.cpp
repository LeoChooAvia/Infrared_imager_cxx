#include "FrontThermalImage.hpp"

void FrontThermalImage::render_range(float min_value, float max_value) {
    normalize(min_value, max_value);
    interpolateNormalizedImage();
    interpolateRawImage();
    interpolateImage();
}
