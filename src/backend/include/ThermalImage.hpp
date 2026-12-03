#pragma once

#include "Image.hpp"
#include "TerminalGraphic.hpp"
#include "Interpolation.hpp"

namespace LeoChoo
{
    // класс - оркестратор для всех остальных классов
    class ThermalImage : public virtual TerminalGraphic, public virtual InterpolatedImage
    {
        public:
            explicit ThermalImage(const std::string& path_to_csv)
            {
                readFromFile(path_to_csv);
                normalize();

                interpolateNormalizedImage();
                interpolateRawImage();
                interpolateImage();
            }

        protected:

        private:

    };
} // namespace LeoChoo
