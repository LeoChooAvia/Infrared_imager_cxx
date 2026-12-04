#pragma once

#include "InterpolatedImage.hpp"
#include "TerminalGraphic.hpp"

#include <string>

namespace LeoChoo
{
    /**
     * @class ThermalImage
     * @brief Facade that combines all backend layers into one object.
     *
     * Aggregates terminal output (TerminalGraphic) and the interpolated,
     * colorized image (InterpolatedImage) on top of a single shared copy of the
     * raw and normalized matrices (virtual inheritance). Typical flow:
     * load a CSV, optionally change interpolation method / palette, call render().
     */
    class ThermalImage : public virtual TerminalGraphic, public virtual InterpolatedImage
    {
        public:
            /**
             * @brief Loads a frame from a CSV file and renders it.
             * @param path_to_csv Path to a .csv file with RAW_HEIGHT x RAW_WIDTH temperatures.
             * @throws std::runtime_error If the file cannot be opened or parsed.
             * @note Uses the default interpolation method (NEAREST) and palette (BLACK_AND_WHITE).
             */
            explicit ThermalImage(const std::string& path_to_csv);

            /**
             * @brief Recomputes everything derived from the raw matrix.
             *
             * Normalizes the raw data, interpolates both matrices with the current
             * method and colorizes the result with the current palette into the RGB buffer.
             * Takes no arguments: all inputs are taken from the object's fields.
             * @pre The raw matrix is populated (readFromFile was called).
             * @note Call it again after readFromFile, setInterpolationMethod or setPalette.
             */
            void render();
    };
} // namespace LeoChoo
