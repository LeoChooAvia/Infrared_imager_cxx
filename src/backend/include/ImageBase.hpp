#pragma once

/**
 * @file ImageBase.hpp
 * @brief Dimensions of the raw (RAW_HEIGHT x RAW_WIDTH) thermal frame.
 *
 * @todo Rename the image headers/classes to Matrix*.
 */

#include <cstdint>

namespace LeoChoo
{
    /// Width of the raw sensor frame (columns).
    inline constexpr uint32_t RAW_WIDTH = 32;
    /// Height of the raw sensor frame (rows).
    inline constexpr uint32_t RAW_HEIGHT = 24;

    /**
     * @class ImageBase
     * @brief Base class that carries the dimensions of the raw matrix.
     */
    class ImageBase 
    {
        public:
            ImageBase() = default;

            /// Raw frame width in cells (== RAW_WIDTH).
            const uint32_t raw_width = RAW_WIDTH;
            /// Raw frame height in cells (== RAW_HEIGHT).
            const uint32_t raw_height = RAW_HEIGHT;
    };
} // namespace LeoChoo
