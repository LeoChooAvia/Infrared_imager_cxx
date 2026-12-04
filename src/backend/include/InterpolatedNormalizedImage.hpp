#pragma once

/**
 * @file InterpolatedNormalizedImage.hpp
 * @brief Interpolated normalized matrix.
 */

#include "Interpolation.hpp"
#include "NormalizedImage.hpp"

#include <vector>

namespace LeoChoo
{
    /**
     * @struct InterpolatedNormalizedImage
     * @brief Interpolated normalized matrix (flat, row-major).
     */
    struct InterpolatedNormalizedImage : public virtual InterpolationBase, public Interpolation<float>, public virtual NormalizedImage
    {
        protected:
            /// Interpolated values in [0, 1], flat row-major (INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH).
            std::vector<float> interp_normalized_arr_ = std::vector<float>(INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH);
    };
} // namespace LeoChoo
