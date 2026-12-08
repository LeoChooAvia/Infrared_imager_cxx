#pragma once

#include "InterpolatedImage.hpp"

#include <cstdint>
#include <string>

namespace LeoChoo
{
    /**
     * @class ImageSaver
     * @brief Writes an RGB image buffer to a file as an uncompressed 24-bit BMP.
     *
     * Takes the colorized buffer from InterpolatedImage (image_buffer_). The BMP
     * pixel data is written bottom-up in BGR order with each row padded to a
     * multiple of 4 bytes.
     */
    class ImageSaver : public virtual InterpolatedImage
    {
        public:
            /**
             * @brief Saves the colorized image buffer as an uncompressed 24-bit BMP file.
             * @param path_with_name Destination file path (default: "image.bmp").
             * @pre render() was called, so image_buffer_ is populated.
             * @return true if the file was written successfully, false otherwise.
             */
            bool saveToFile(const std::string& path_with_name = "image.bmp");

        private:
            /// Writes value into buf as 4 bytes, little-endian (BMP requirement).
            static void writeLE32(char* buf, uint32_t value);
    };

} // namespace LeoChoo
