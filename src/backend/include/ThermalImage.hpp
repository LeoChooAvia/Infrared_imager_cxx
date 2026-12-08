#pragma once

#include "InterpolatedImage.hpp"
#include "TerminalGraphic.hpp"
#include "ImageSaver.hpp"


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
    class ThermalImage : public virtual TerminalGraphic, public virtual InterpolatedImage, public virtual ImageSaver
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

            /**
             * @brief Recomputes everything derived from the raw matrix using an explicit temperature range.
             *
             * Normalizes the raw data with the given range (values outside are clamped), then
             * interpolates both matrices and colorizes the result with the current palette.
             * @param min_temperature Temperature mapped to 0.0.
             * @param max_temperature Temperature mapped to 1.0.
             * @pre The raw matrix is populated (readFromFile was called).
             * @note If max_temperature <= min_temperature, the normalized matrix becomes all 0.0.
             */
            void render(float min_temperature, float max_temperature);
    };
} // namespace LeoChoo
