#pragma once

/**
 * @file InterpolatedRawImage.hpp
 * @brief Interpolated temperature matrix.
 */

#include "Interpolation.hpp"
#include "RawImage.hpp"

#include <vector>

namespace LeoChoo
{
    /**
     * @struct InterpolatedRawImage
     * @brief Interpolated temperature matrix (flat, row-major).
     */
    struct InterpolatedRawImage : public virtual InterpolationBase, public Interpolation<float>, public virtual RawImage
    {
        public:
            /**
             * @brief Returns the interpolated temperatures.
             * @return Pointer to INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH floats, row-major.
             * @note The pointer stays valid for the lifetime of the object.
             */
            const float* getRawBuf() const;

        protected:
            /// Interpolated temperatures, flat row-major (INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH).
            std::vector<float> interp_raw_arr_ = std::vector<float>(INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH);
    };
} // namespace LeoChoo
