#include "InterpolatedImage.hpp"

namespace LeoChoo
{
    void InterpolatedImage::setInterpolationMethod(InterpolationMethods method)
    {
        interpolation_method_ = method;
    }

    InterpolationMethods InterpolatedImage::getInterpolationMethod() const
    {
        return interpolation_method_;
    }

    uint8_t* InterpolatedImage::getImageBuf()
    {
        return image_buffer_.data();
    }

    size_t InterpolatedImage::getBufSize() const
    {
        return image_buffer_.size();
    }

    void InterpolatedImage::interpolateRawImage()
    {
        interpolate_(interpolation_method_, &raw_arr_[0][0], interp_raw_arr_.data());
    }

    void InterpolatedImage::interpolateNormalizedImage()
    {
        interpolate_(interpolation_method_, &normalized_arr_[0][0], interp_normalized_arr_.data());
    }

    void InterpolatedImage::interpolateImage()
    {
        for(size_t i = 0; i < interp_normalized_arr_.size(); i++)
        {
            const auto& rgb = colorAt(interp_normalized_arr_[i]);
            image_buffer_[i * IMAGE_CHANNELS]     = rgb[0];
            image_buffer_[i * IMAGE_CHANNELS + 1] = rgb[1];
            image_buffer_[i * IMAGE_CHANNELS + 2] = rgb[2];
        }
    }
} // namespace LeoChoo
