#pragma once

/**
 * @file InterpolationBase.hpp
 * @brief Dimensions, constants and method list shared by the interpolation classes.
 */

#include "ImageBase.hpp"

#include <cstdint>

namespace LeoChoo
{
    /// Upscaling factor per axis (32 -> 1024x768).
    inline constexpr uint8_t INTERPOLATION_K = 32;

    /// Width of the interpolated image in pixels.
    inline constexpr uint32_t INTERPOLATION_WIDTH = RAW_WIDTH * INTERPOLATION_K;
    /// Height of the interpolated image in pixels.
    inline constexpr uint32_t INTERPOLATION_HEIGHT = RAW_HEIGHT * INTERPOLATION_K;

    /// Bytes per pixel in the fltk buffer (RGB).
    inline constexpr uint32_t IMAGE_CHANNELS = 3;

    /**
     * @class InterpolationBase
     * @brief Base class that carries the dimensions of the interpolated image.
     */
    class InterpolationBase
    {
        public:
            InterpolationBase() = default;

            /// Interpolated image width in pixels (== INTERPOLATION_WIDTH).
            const uint32_t interpolation_width = INTERPOLATION_WIDTH;
            /// Interpolated image height in pixels (== INTERPOLATION_HEIGHT).
            const uint32_t interpolation_height = INTERPOLATION_HEIGHT;
    };

    /// Available interpolation algorithms.
    enum class InterpolationMethods
    {
        /// Each raw cell becomes a flat INTERPOLATION_K x INTERPOLATION_K block.
        NEAREST,
        /// Smooth transition between neighbouring cells.
        BILINEAR,
        // bicubic interpolation
        BICUBIC
    };
} // namespace LeoChoo
