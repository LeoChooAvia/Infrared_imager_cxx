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
} // namespace LeoChoo
