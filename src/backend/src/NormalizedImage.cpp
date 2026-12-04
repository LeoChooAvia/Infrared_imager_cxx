#include "NormalizedImage.hpp"

#include <algorithm>

namespace LeoChoo
{
    float NormalizedImage::getMinTemperature() const
    {
        return min_temperature_;
    }

    float NormalizedImage::getMaxTemperature() const
    {
        return max_temperature_;
    }

    void NormalizedImage::normalize(float min_temperature, float max_temperature)
    {
        max_temperature_ = max_temperature;
        min_temperature_ = min_temperature;

        float a = 0.0, b = 1.0;
        const float range = max_temperature_ - min_temperature_;

        for(size_t i = 0; i < RAW_HEIGHT; i++)
            for(size_t j = 0; j < RAW_WIDTH; j++)
            {
                if (range <= 0.0f)
                    normalized_arr_[i][j] = 0.0f;
                else
                    normalized_arr_[i][j] = std::clamp(a + ( (raw_arr_[i][j] - min_temperature_)*(b - a) ) / range, a, b);
            }
    }

    void NormalizedImage::normalize()
    {
        max_temperature_ = raw_arr_[0][0];
        min_temperature_ = raw_arr_[0][0];
        for(size_t i = 0; i < RAW_HEIGHT; i++)
            for(size_t j = 0; j < RAW_WIDTH; j++)
            {
                max_temperature_ = std::max(max_temperature_, raw_arr_[i][j]);
                min_temperature_ = std::min(min_temperature_, raw_arr_[i][j]);
            }

        normalize(min_temperature_, max_temperature_);
    }
} // namespace LeoChoo
