#include "Interpolation.hpp"

#include <algorithm>
#include <cstddef>

namespace LeoChoo
{
    template<typename T>
    void Interpolation<T>::nearest_interpolate_(const T* source_arr, T* dest_arr)
    {
        for(size_t i = 0; i < INTERPOLATION_HEIGHT; i++)
            for(size_t j = 0; j < INTERPOLATION_WIDTH; j++)
                dest_arr[i * INTERPOLATION_WIDTH + j]
                    = source_arr[(i / INTERPOLATION_K) * RAW_WIDTH + j / INTERPOLATION_K];
    }

    template<typename T>
    void Interpolation<T>::bilinear_interpolate_(const T* source_arr, T* dest_arr)
    {
        for(size_t i = 0; i < INTERPOLATION_HEIGHT; i++)
        {
            const float sy = std::clamp((i + 0.5f) / INTERPOLATION_K - 0.5f, 0.0f, static_cast<float>(RAW_HEIGHT - 1));
            const size_t y0 = static_cast<size_t>(sy);
            const size_t y1 = std::min<size_t>(y0 + 1, RAW_HEIGHT - 1);
            const float fy = sy - y0;

            for(size_t j = 0; j < INTERPOLATION_WIDTH; j++)
            {
                const float sx = std::clamp((j + 0.5f) / INTERPOLATION_K - 0.5f, 0.0f, static_cast<float>(RAW_WIDTH - 1));
                const size_t x0 = static_cast<size_t>(sx);
                const size_t x1 = std::min<size_t>(x0 + 1, RAW_WIDTH - 1);
                const float fx = sx - x0;

                const T top = source_arr[y0 * RAW_WIDTH + x0] * (1 - fx) + source_arr[y0 * RAW_WIDTH + x1] * fx;
                const T bottom = source_arr[y1 * RAW_WIDTH + x0] * (1 - fx) + source_arr[y1 * RAW_WIDTH + x1] * fx;
                dest_arr[i * INTERPOLATION_WIDTH + j] = top * (1 - fy) + bottom * fy;
            }
        }
    }

    template<typename T>
    void Interpolation<T>::bicubic_interpolate(const T* source_arr, T* dest_arr)
    {
        // TODO
        // времменная заглушка 
        bilinear_interpolate_(source_arr, dest_arr);
    }

    template<typename T>
    void Interpolation<T>::interpolate_(InterpolationMethods method, const T* source_arr, T* dest_arr)
    {
        switch(method)
        {
            case InterpolationMethods::BILINEAR:
                bilinear_interpolate_(source_arr, dest_arr);
                break;
            case InterpolationMethods::BICUBIC:
                bicubic_interpolate(source_arr, dest_arr);
                break;
            case InterpolationMethods::NEAREST:
                nearest_interpolate_(source_arr, dest_arr);
                break;
            default:
                nearest_interpolate_(source_arr, dest_arr);
                break;
        }
    }

    // Explicit instantiation: the only element type used by the project.
    template class Interpolation<float>;
} // namespace LeoChoo
