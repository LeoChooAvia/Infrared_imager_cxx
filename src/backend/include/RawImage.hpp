#pragma once

/**
 * @file RawImage.hpp
 * @brief Raw temperature matrix with loading from a .csv file.
 */

#include "ImageBase.hpp"

#include <string>

namespace LeoChoo
{
    /**
     * @struct RawImage
     * @brief Raw temperature matrix with loading from a .csv file.
     */
    struct RawImage : public virtual ImageBase
    {
        public:
            RawImage() = default;

            /**
             * @brief Reads RAW_HEIGHT x RAW_WIDTH temperatures from a .csv file into raw_arr_.
             * @param path_to_csv Path to the .csv file (values separated by commas/whitespace).
             * @return Always true on success; failures are reported by exceptions.
             * @throws std::runtime_error If the file cannot be opened, contains fewer
             *         values than required or has a malformed value, or an I/O error occurs.
             * @note Strong guarantee: on any failure the previously loaded frame stays
             *       untouched (data is parsed into a temporary buffer first).
             * @note Does not normalize or render; call ThermalImage::render() afterwards.
             */
            bool readFromFile(const std::string& path_to_csv);

        protected:
            /// Raw temperatures, row-major [row][column].
            float raw_arr_[RAW_HEIGHT][RAW_WIDTH] {};
    };
} // namespace LeoChoo
