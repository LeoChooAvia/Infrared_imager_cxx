#pragma once

/*
Классы для интерполяции изображения
*/
#include "Image.hpp"

namespace LeoChoo
{
    inline constexpr uint8_t INTERPOLATION_K = 32; // 32 -> 1024x768

    inline constexpr uint32_t INTERPOLATION_WIDTH = RAW_WIDTH * INTERPOLATION_K;
    inline constexpr uint32_t INTERPOLATION_HEIGHT = RAW_HEIGHT * INTERPOLATION_K;

    // Добавить описание
    class InterpolationBase
    {
        public:
            InterpolationBase() = default;

            const uint32_t interpolation_width = INTERPOLATION_WIDTH;
            const uint32_t interpolation_height = INTERPOLATION_HEIGHT;
    };

    enum class InterpolationMethods
    {
        NEAREST,
        BILINEAR
        // добовить BICUBIC
    };

    // Добавить описание
    template<typename T>
    class Interpolation
    {
        public:
            
        protected:
            // Интерполяция по ближайшему
            void nearest_interpolate_(T* source_arr, T* dest_arr)
            {
                for(size_t i = 0; i < INTERPOLATION_HEIGHT; i += INTERPOLATION_K)
                {
                    for(size_t j = 0; j < INTERPOLATION_WIDTH; j += INTERPOLATION_K)
                    {

                        for(size_t k = 0; k < INTERPOLATION_K; k++)
                            for(size_t l = 0; l < INTERPOLATION_K; l++)
                                dest_arr[i + k][j + l] = source_arr[i / INTERPOLATION_K][j / INTERPOLATION_K];
                    }
                }
            }

            // Реализовать
            void bilinear_interpolate_(T (&source_arr)[INTERPOLATION_HEIGHT][INTERPOLATION_WIDTH], T (&dest_arr)[INTERPOLATION_HEIGHT][INTERPOLATION_WIDTH])
            {

            }

        private:

    };

    // Добавить описание
    struct InterpolatedRawImage : public virtual InterpolationBase, public Interpolation<float>, public virtual RawImage
    {
        public:


        protected:
            float raw_arr_[INTERPOLATION_HEIGHT][INTERPOLATION_WIDTH] {};

        private:

    };

    // Добавить описание
    struct InterpolatedNormalizedImage : public virtual InterpolationBase, public Interpolation<float>, public virtual RawImage
    {
        public:



        protected:
            float normalized_arr_[INTERPOLATION_HEIGHT][INTERPOLATION_WIDTH] {};

        private:

    };
    

    // Добавить описание
    class InterpolatedImage : public virtual InterpolatedRawImage, public virtual InterpolatedNormalizedImage
    {
        public:
            ~InterpolatedImage()
            {
                delete[] image_buffer_;
            }

            void setInterpolationMethod(InterpolationMethods method)
            {

            }

            InterpolationMethods getInterpolationMethod()
            {
                
            }

            // Возвращает указатель на буффер для fltk
            uint8_t* getImageBuf()
            {
                return image_buffer_;
            }

            // const std::unique_ptr<uint8_t> image_buf = &image_buffer_;

        protected:
            void interpolateRawImage()
            {

            }

            void interpolateNormalizedImage()
            {
                
            }

            void interpolateImage()
            {

            }

            uint8_t* image_buffer_  = new uint8_t [INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH]{}; // буфер в формате fltk
            std::unique_ptr<uint8_t> normalized_image_buffer_ {new uint8_t [INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH]{}}; // буфер в формате fltk
            std::unique_ptr<uint8_t> raw_image_buffer_ {new uint8_t [INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH]{}}; // буфер в формате fltk

            InterpolationMethods interpolation_method_{InterpolationMethods::NEAREST};

        private:


    };



} // namespace LeoChoo
