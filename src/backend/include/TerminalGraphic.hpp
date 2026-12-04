#pragma once

#include "NormalizedImage.hpp"
#include "RawImage.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace LeoChoo
{
    /**
     * @class TerminalGraphic
     * @brief Renders the thermal image as text in a terminal stream.
     *
     * Inherits the raw matrix (@c raw_arr_) from RawImage and the normalized
     * matrix (@c normalized_arr_) from NormalizedImage via virtual inheritance,
     * so a single instance holds both representations of the same 24x32 frame.
     *
     * This class is a view layer: it does not read files or normalize data
     * itself; the data must already be populated by the time the print methods
     * are called. All print methods are non-modifying.
     */
    class TerminalGraphic : public virtual NormalizedImage, public virtual RawImage
    {
        public:
            /// Constructs an empty TerminalGraphic. Data is filled later.
            TerminalGraphic() = default;

            /**
             * @brief Prints the normalized matrix (values in [0, 1]) to @p os.
             * @param os Stream to write to (default: std::cout).
             * @param precision Number of digits after the decimal point (default: 2).
             * @pre normalized_arr_ is populated.
             */
            void printNormalizedMatrix(std::ostream& os = std::cout, uint8_t precision = 2);

            /**
             * @brief Prints the raw matrix (temperatures) to @p os.
             * @param os Stream to write to (default: std::cout).
             * @param precision Number of digits after the decimal point (default: 2).
             * @pre raw_arr_ is populated.
             */
            void printRawMatrix(std::ostream& os = std::cout, uint8_t precision = 2);

            /**
             * @brief Prints the normalized matrix as ASCII art.
             *
             * Each cell is drawn as a duplicated glyph from palette_ASCII_,
             * chosen so that cold (low temperature) is a light glyph and hot
             * (high temperature) a dense one. The value is inverted
             * (1.0 - normalized) before lookup because the ASCII palette is
             * dense at the low end.
             * @param os Stream to write to (default: std::cout).
             * @pre normalized_arr_ is populated.
             */
            void printASCII(std::ostream& os = std::cout);

            /**
             * @brief Prints the normalized matrix as Unicode block art.
             * @param os Stream to write to (default: std::cout).
             * @pre normalized_arr_ is populated.
             * @note Same inversion logic as printASCII; the palette is the 5-step block ramp.
             */
            void printUNICODE(std::ostream& os = std::cout);

        protected:
            // Character ramp used by printASCII.
            // Full 70-symbol ramp by default; 6-symbol ramp when LEOCHOO_ASCII_SHORT is defined.
            #ifndef LEOCHOO_ASCII_SHORT
                std::string palette_ASCII_ =
                    " .'`^\""
                    ",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
            #else
                std::string palette_ASCII_ = ".-=+*#";
            #endif

            // 5-step block ramp used by printUNICODE (space < light < medium < dark < full block).
            // Each glyph is multibyte in UTF-8, so the ramp is stored as a vector of strings, not one std::string.
            std::vector<std::string> palette_UNICODE_ = {" ", "░", "▒", "▓", "█"};

            /**
             * @brief Maps a normalized value in [0, 1] to a palette index in [0, n].
             * @param value Input value; clamped to [0.0, 1.0].
             * @param n Maximum index (typically palette.size() - 1).
             * @return Index into the palette, never exceeding n.
             * @note Uses round-to-nearest; the clamp guards against float rounding at the top end.
             */
            std::size_t toIndex(float value, std::size_t n);

        private:

    };
} // namespace LeoChoo
