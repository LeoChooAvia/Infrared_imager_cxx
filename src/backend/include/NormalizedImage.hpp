#pragma once

/**
 * @file NormalizedImage.hpp
 * @brief Raw matrix scaled to the [0, 1] range.
 */

#include "RawImage.hpp"

namespace LeoChoo
{
    /**
     * @struct NormalizedImage
     * @brief Raw matrix scaled to the [0, 1] range.
     */
    struct NormalizedImage : public virtual RawImage
    {
        public:
            NormalizedImage() = default;

            /**
             * @brief Returns the lowest temperature of the last normalization.
             * @return Temperature mapped to 0.0 (e.g. the cold end of a legend).
             * @note Valid after ThermalImage::render(); 0 before the first normalization.
             */
            float getMinTemperature() const;

            /**
             * @brief Returns the highest temperature of the last normalization.
             * @return Temperature mapped to 1.0 (e.g. the hot end of a legend).
             * @note Valid after ThermalImage::render(); 0 before the first normalization.
             */
            float getMaxTemperature() const;

        protected:
            /**
             * @brief Normalizes raw_arr_ into normalized_arr_ using a given temperature range.
             * @param min_temperature Temperature mapped to 0.0.
             * @param max_temperature Temperature mapped to 1.0.
             * @note Values outside the range are clamped to [0, 1]. If the range is
             *       empty or inverted (max <= min), every cell becomes 0.0.
             *       Stores the range in min_temperature_ / max_temperature_.
             */
            void normalize(float min_temperature, float max_temperature);

            /**
             * @brief Normalizes raw_arr_ using its own minimum and maximum.
             * @pre raw_arr_ is populated.
             */
            void normalize();

            /// Temperature range used by the last normalize() call.
            float min_temperature_{}, max_temperature_{};
            /// Normalized values in [0, 1], row-major [row][column].
            float normalized_arr_[RAW_HEIGHT][RAW_WIDTH] {};
    };
} // namespace LeoChoo
