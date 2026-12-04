#include "TerminalGraphic.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>

namespace LeoChoo
{
    void TerminalGraphic::printNormalizedMatrix(std::ostream& os, uint8_t precision)
    {
        // Fixed notation so the columns stay aligned across rows.
        os << std::fixed << std::setprecision(precision);

        // Iterate row-major over the whole 24x32 matrix.
        for (size_t i = 0; i < RAW_HEIGHT; i++)
        {
            for (size_t j = 0; j < RAW_WIDTH; j++)
            {
                // Raw value is left as-is; only the formatting is fixed.
                os << normalized_arr_[i][j] << "\t";
            }
            os << std::endl;
        }
    }

    void TerminalGraphic::printRawMatrix(std::ostream& os, uint8_t precision)
    {
        os << std::fixed << std::setprecision(precision);

        for (size_t i = 0; i < RAW_HEIGHT; i++)
        {
            for (size_t j = 0; j < RAW_WIDTH; j++)
            {
                // Temperatures are printed verbatim, no scaling or clamping.
                os << raw_arr_[i][j] << "\t";
            }
            os << std::endl;
        }
    }

    void TerminalGraphic::printASCII(std::ostream& os)
    {
        // 1.0 maps to the densest glyph and 0.0 to the sparsest, because the
        // palette is dense at the low end (space first) and the image is inverted.
        for (size_t i = 0; i < RAW_HEIGHT; i++)
        {
            for (size_t j = 0; j < RAW_WIDTH; j++)
            {
                const float inverted = 1.0f - normalized_arr_[i][j];
                std::size_t idx = toIndex(inverted, palette_ASCII_.size() - 1);
                // Glyph is duplicated to give each cell a larger 2-char footprint.
                os << palette_ASCII_[idx] << palette_ASCII_[idx];
            }
            os << std::endl;
        }
    }

    void TerminalGraphic::printUNICODE(std::ostream& os)
    {
        // Same inversion and duplication as printASCII, but with the 5-step block ramp.
        for (size_t i = 0; i < RAW_HEIGHT; i++)
        {
            for (size_t j = 0; j < RAW_WIDTH; j++)
            {
                const float inverted = 1.0f - normalized_arr_[i][j];
                std::size_t idx = toIndex(inverted, palette_UNICODE_.size() - 1);
                os << palette_UNICODE_[idx] << palette_UNICODE_[idx];
            }
            os << std::endl;
        }
    }

    std::size_t TerminalGraphic::toIndex(float value, std::size_t n)
    {
        // Degenerate palette: always resolve to the first slot.
        if (n == 0) return 0;

        // Clamp so out-of-range input (e.g. 1.0000001 from float math) stays in bounds.
        const float v = std::clamp(value, 0.0f, 1.0f);

        // Round-to-nearest; lround guards against banker's rounding at .5.
        const auto idx = static_cast<std::size_t>(std::lround(v * static_cast<float>(n)));

        // Final safety net: never index past the palette end.
        return std::min(idx, n);
    }
} // namespace LeoChoo
