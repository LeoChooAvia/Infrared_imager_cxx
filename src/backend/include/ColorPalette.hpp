#pragma once

/**
 * @file ColorPalette.hpp
 * @brief Compile-time color palettes that map a normalized value [0, 1] to RGB.
 */

#include <array>
#include <cstdint>

namespace LeoChoo
{
    /// Available color palettes.
    enum class PaletteType
    {
        BLACK_AND_WHITE,
        IRON,
        HIGH_CONTRAST,
    };

    /**
     * @struct ColorPalette
     * @brief Holds the currently selected palette and resolves normalized values to RGB.
     *
     * Palette tables are computed at compile time (see ColorPalette.cpp) and shared
     * by all instances; each instance stores only the selected PaletteType
     * (black-and-white by default).
     */
    struct ColorPalette
    {
        public:
            /**
             * @brief Selects the palette used by subsequent colorization.
             * @param type Palette to use.
             * @param contrast Border value in [0, 1] used by the HIGH_CONTRAST palette
             *        (values below it map to black, above to white); clamped to [0, 1].
             *        Ignored by other palettes.
             * @note Does not recolor the image by itself; call ThermalImage::render().
             */
            void setPalette(PaletteType type, float contrast = 0.5);

            /// @return The currently selected palette.
            PaletteType getPalette() const;

        protected:
            /**
             * @brief Maps a normalized value to an RGB color in the current palette.
             * @param normalized Input value; clamped to [0.0, 1.0].
             * @return Reference to {R, G, B} entry of the selected palette.
             * @note Uses round-to-nearest to pick the table index.
             */
            const std::array<uint8_t, 3>& colorAt(float normalized) const;

            /// Currently selected palette (default: BLACK_AND_WHITE).
            PaletteType palette_type_{PaletteType::BLACK_AND_WHITE};

            float contrast_{0.5};   // border для HIGH_CONTRAST, [0, 1]
    };

} // namespace LeoChoo
