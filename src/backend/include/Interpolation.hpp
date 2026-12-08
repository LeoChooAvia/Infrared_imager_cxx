#pragma once

/**
 * @file Interpolation.hpp
 * @brief Interpolation algorithms for flat row-major matrices.
 */

#include "InterpolationBase.hpp"

namespace LeoChoo
{
    /**
     * @class Interpolation
     * @brief Interpolation algorithms for flat row-major matrices.
     *
     * Converts a RAW_HEIGHT x RAW_WIDTH matrix into an
     * INTERPOLATION_HEIGHT x INTERPOLATION_WIDTH one. The methods are static,
     * so they cause no ambiguity under multiple inheritance.
     * @tparam T Element type (must support multiplication by float and addition).
     * @note Definitions live in Interpolation.cpp; only the instantiations
     *       listed there (currently float) are available.
     */
    template<typename T>
    class Interpolation
    {
        public:
            
        protected:
            /**
             * @brief Nearest-neighbour interpolation.
             * @param source_arr Source matrix, RAW_HEIGHT * RAW_WIDTH elements, row-major.
             * @param dest_arr Destination matrix, INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH elements, row-major.
             */
            static void nearest_interpolate_(const T* source_arr, T* dest_arr);

            /**
             * @brief Bilinear interpolation.
             * @param source_arr Source matrix, RAW_HEIGHT * RAW_WIDTH elements, row-major.
             * @param dest_arr Destination matrix, INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH elements, row-major.
             * @note Samples are aligned to cell centers; coordinates at the borders are clamped.
             */
            static void bilinear_interpolate_(const T* source_arr, T* dest_arr);

            /**
             * @brief Bicubic interpolation (STUB).
             * @param source_arr Source matrix, RAW_HEIGHT * RAW_WIDTH elements, row-major.
             * @param dest_arr Destination matrix, INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH elements, row-major.
             * @note Currently not implemented: falls back to bilinear interpolation.
             */
            static void bicubic_interpolate(const T* source_arr, T* dest_arr);

            /**
             * @brief Dispatches to the algorithm selected by @p method.
             * @param method Interpolation algorithm (unknown values fall back to NEAREST).
             * @param source_arr Source matrix, RAW_HEIGHT * RAW_WIDTH elements, row-major.
             * @param dest_arr Destination matrix, INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH elements, row-major.
             */
            static void interpolate_(InterpolationMethods method, const T* source_arr, T* dest_arr);
    };

    extern template class Interpolation<float>;
} // namespace LeoChoo
