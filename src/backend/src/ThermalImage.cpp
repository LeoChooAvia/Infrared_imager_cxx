#include "ThermalImage.hpp"

namespace LeoChoo
{
    ThermalImage::ThermalImage(const std::string& path_to_csv)
    {
        readFromFile(path_to_csv);
        render();
    }

    void ThermalImage::render()
    {
        normalize();

        interpolateNormalizedImage();
        interpolateRawImage();
        interpolateImage();
    }

    void ThermalImage::render(float min_temperature, float max_temperature)
    {
        normalize(min_temperature, max_temperature);

        interpolateNormalizedImage();
        interpolateRawImage();
        interpolateImage();
    }

} // namespace LeoChoo
