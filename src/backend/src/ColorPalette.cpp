#include "ColorPalette.hpp"

#include <cmath>
#include <cstddef>

namespace LeoChoo
{
    // Переписать самостоятельно, мне не нравиться(но пока не трогать)
    namespace
    {
        /// Number of color entries in every palette.
        constexpr int PALETTE_SIZE = 1024;
        constexpr std::array<uint8_t, 3> kBlack{0, 0, 0};
        constexpr std::array<uint8_t, 3> kWhite{255, 255, 255};

        /// Lookup table: PALETTE_SIZE entries of {R, G, B}.
        using Palette = std::array<std::array<uint8_t, 3>, PALETTE_SIZE>;

        /**
         * @brief Linear interpolation between two 8-bit channel values.
         * @param a Value at t = 0.
         * @param b Value at t = 1.
         * @param t Interpolation factor in [0, 1].
         * @return a + (b - a) * t, truncated to uint8_t.
         */
        constexpr uint8_t lerp(uint8_t a, uint8_t b, double t)
        {
            return static_cast<uint8_t>(a + (b - a) * t);
        }

        /**
         * @brief Builds the black-and-white palette at compile time.
         * @return Grayscale ramp: black (cold) -> white (hot).
         */
        constexpr Palette makeBlackAndWhite()
        {
            Palette arr{};
            for (int i = 0; i < PALETTE_SIZE; ++i)
            {
                arr[i][0] = arr[i][1] = arr[i][2]
                    = static_cast<uint8_t>(i * 255 / (PALETTE_SIZE - 1));
            }
            return arr;
        }

        /**
         * @brief Builds the ironbow palette at compile time.
         * @return Ramp through 4 stops: dark blue -> violet -> red -> white,
         *         linearly interpolated between neighbouring stops.
         */
        constexpr Palette makeIron()
        {
            constexpr uint8_t stops[4][3] = {
                { 0,   0,   40   }, // тёмно-синий
                { 100, 0,   132  }, // фиолетовый
                { 220, 40,  0    }, // красный
                { 255, 255, 255  }  // белый
            };
            Palette arr{};
            for (int i = 0; i < PALETTE_SIZE; ++i)
            {
                double t = static_cast<double>(i) / (PALETTE_SIZE - 1);
                const uint8_t (&a)[3] = t < 1.0 / 3.0 ? stops[0] : (t < 2.0 / 3.0 ? stops[1] : stops[2]);
                const uint8_t (&b)[3] = t < 1.0 / 3.0 ? stops[1] : (t < 2.0 / 3.0 ? stops[2] : stops[3]);
                double local = t < 1.0 / 3.0 ? t * 3.0
                             : t < 2.0 / 3.0 ? (t - 1.0 / 3.0) * 3.0
                                              : (t - 2.0 / 3.0) * 3.0;
                arr[i][0] = lerp(a[0], b[0], local);
                arr[i][1] = lerp(a[1], b[1], local);
                arr[i][2] = lerp(a[2], b[2], local);
            }
            return arr;
        }

        // constexpr: tables are filled strictly at compile time.
        /// Black-and-white lookup table (black = cold, white = hot).
        constexpr Palette palette_black_and_white = makeBlackAndWhite();
        /// Ironbow lookup table (dark blue -> violet -> red -> white).
        constexpr Palette palette_iron = makeIron();

        // Guarantee: values are really computed at compile time.
        static_assert(palette_black_and_white[0][0] == 0 && palette_black_and_white[PALETTE_SIZE - 1][2] == 255);
        static_assert(palette_iron[0][0] == 0 && palette_iron[PALETTE_SIZE - 1][0] == 255
                      && palette_iron[PALETTE_SIZE - 1][1] == 255 && palette_iron[PALETTE_SIZE - 1][2] == 255);
    } // namespace

    void ColorPalette::setPalette(PaletteType type, float contrast)
    {
        palette_type_ = type;
        contrast_ = contrast < 0.0f ? 0.0f : (contrast > 1.0f ? 1.0f : contrast);
    }

    PaletteType ColorPalette::getPalette() const
    {
        return palette_type_;
    }

    const std::array<uint8_t, 3>& ColorPalette::colorAt(float normalized) const
    {
        const float v = normalized < 0.0f ? 0.0f : (normalized > 1.0f ? 1.0f : normalized);
        const auto idx = static_cast<std::size_t>(std::lround(v * (PALETTE_SIZE - 1)));
        if(palette_type_ == PaletteType::IRON)
            return palette_iron[idx];
        if(palette_type_ == PaletteType::BLACK_AND_WHITE)
            return palette_black_and_white[idx];
        else
            return v < contrast_ ? kBlack : kWhite; // HIGH_CONTRAST
    }
} // namespace LeoChoo
