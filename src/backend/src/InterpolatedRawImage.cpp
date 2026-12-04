#include "InterpolatedRawImage.hpp"

namespace LeoChoo
{
    const float* InterpolatedRawImage::getRawBuf() const
    {
        return interp_raw_arr_.data();
    }
} // namespace LeoChoo
