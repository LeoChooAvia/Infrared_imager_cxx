#pragma once

/**
 * @file InterpolatedImage.hpp
 * @brief Interpolated image colorized into an RGB buffer for fltk.
 */

#include "ColorPalette.hpp"
#include "InterpolatedNormalizedImage.hpp"
#include "InterpolatedRawImage.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace LeoChoo
{
    /**
     * @class InterpolatedImage
     * @brief Final image: interpolation plus palette colorization into an RGB buffer for fltk.
     *
     * This class only provides the building blocks (protected interpolate* methods);
     * they are invoked in the right order by ThermalImage::render().
     */
    class InterpolatedImage : public virtual InterpolatedRawImage, public virtual InterpolatedNormalizedImage, public virtual ColorPalette
    {
        public:
            /**
             * @brief Selects the interpolation algorithm.
             * @param method Algorithm to use (default: NEAREST).
             * @note Takes effect on the next ThermalImage::render().
             */
            void setInterpolationMethod(InterpolationMethods method);

            /// @return The currently selected interpolation algorithm.
            InterpolationMethods getInterpolationMethod() const;

            /**
             * @brief Returns the RGB buffer for fltk.
             * @return Pointer to getBufSize() bytes: INTERPOLATION_HEIGHT x INTERPOLATION_WIDTH pixels, 3 bytes (R, G, B) each.
             * @note The pointer stays valid for the lifetime of the object.
             */
            uint8_t* getImageBuf();

            /// @return Size of the RGB buffer in bytes (INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH * IMAGE_CHANNELS).
            size_t getBufSize() const;

        protected:
            /**
             * @brief Interpolates raw_arr_ into interp_raw_arr_ with the current method.
             * @pre raw_arr_ is populated.
             */
            void interpolateRawImage();

            /**
             * @brief Interpolates normalized_arr_ into interp_normalized_arr_ with the current method.
             * @pre normalized_arr_ is populated (normalize() was called).
             */
            void interpolateNormalizedImage();

            /**
             * @brief Colorizes interp_normalized_arr_ with the current palette into image_buffer_.
             * @pre interpolateNormalizedImage() was called.
             */
            void interpolateImage();

            /// RGB buffer in fltk format, row-major, 3 bytes per pixel.
            std::vector<uint8_t> image_buffer_ = std::vector<uint8_t>(INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH * IMAGE_CHANNELS);
            /// Currently selected interpolation algorithm.
            InterpolationMethods interpolation_method_{InterpolationMethods::NEAREST};
    };
} // namespace LeoChoo
