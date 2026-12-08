#include "ImageSaver.hpp"

#include <fstream>
#include <string>
#include <cstdint>


namespace LeoChoo
{

    bool ImageSaver::saveToFile(const std::string& path_with_name)
    {
        // image_buffer_
        // Row of width*3 bytes padded up to a multiple of 4.
        const uint32_t row_size = INTERPOLATION_WIDTH * 3;
        const uint32_t padded_row_size = (row_size + 3) & ~3u;
        const uint32_t pixel_data_size = padded_row_size * INTERPOLATION_HEIGHT;

        // BITMAPFILEHEADER (14 bytes) + BITMAPINFOHEADER (40 bytes) + pixels.
        // File size field must be the total size, pixel data offset is 54.
        const uint32_t file_size = 54 + pixel_data_size;

        std::string header(54, '\0');
        header[0] = 'B';
        header[1] = 'M';
        writeLE32(&header[2], file_size);
        writeLE32(&header[10], 54); // pixel data offset

        writeLE32(&header[14], 40);          // BITMAPINFOHEADER size
        writeLE32(&header[18], INTERPOLATION_WIDTH);       // biWidth
        writeLE32(&header[22], INTERPOLATION_HEIGHT);      // biHeight (positive => bottom-up)
        header[26] = 1; header[27] = 0;      // biPlanes
        header[28] = 24; header[29] = 0;     // biBitCount
        writeLE32(&header[30], 0);           // biCompression = BI_RGB
        writeLE32(&header[34], pixel_data_size);

        std::fstream fs{path_with_name, std::ios::out | std::ios::binary};
        if (!fs.good())
        {
            return false;
        }

        fs.write(header.data(), static_cast<std::streamsize>(header.size()));

        // Rows go bottom-up, channels are written in BGR order.
        const uint32_t padding = padded_row_size - row_size;
        for (int32_t y = static_cast<int32_t>(INTERPOLATION_HEIGHT) - 1; y >= 0; --y)
        {
            const uint8_t* src = image_buffer_.data() + static_cast<size_t>(y) * row_size;
            for (uint32_t x = 0; x < INTERPOLATION_WIDTH; ++x)
            {
                const uint8_t r = src[x * 3 + 0];
                const uint8_t g = src[x * 3 + 1];
                const uint8_t b = src[x * 3 + 2];
                const uint8_t bgr[3] = {b, g, r};
                fs.write(reinterpret_cast<const char*>(bgr), 3);
            }
            if (padding > 0)
            {
                fs.write(std::string(padding, '\0').data(), static_cast<std::streamsize>(padding));
            }
        }

        fs.close();
        return fs.good();
    }

    void ImageSaver::writeLE32(char* buf, uint32_t value)
    {
        buf[0] = static_cast<char>(value & 0xFF);
        buf[1] = static_cast<char>((value >> 8) & 0xFF);
        buf[2] = static_cast<char>((value >> 16) & 0xFF);
        buf[3] = static_cast<char>((value >> 24) & 0xFF);
    }

} // namespace LeoChoo
