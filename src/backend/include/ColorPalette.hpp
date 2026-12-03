#pragma once

/*
Описание
*/

#include <cstdint>

namespace LeoChoo
{
    // Переписать самостоятельно, мне не нравиться(но пока не трогать)
    namespace palette_detail
    {
        inline constexpr int PALETTE_SIZE = 1024;

        constexpr uint8_t lerp(uint8_t a, uint8_t b, double t)
        {
            return static_cast<uint8_t>(a + (b - a) * t);
        }

        // ч/Б шкала: чёрный (холод) -> белый (жар)
        constexpr uint8_t[PALETTE_SIZE][3] makeBlackAndWhite()
        {
            uint8_t arr[PALETTE_SIZE][3]{};
            for (int i = 0; i < PALETTE_SIZE; ++i)
            {
                arr[i][0] = arr[i][1] = arr[i][2]
                    = static_cast<uint8_t>(i * 255 / (PALETTE_SIZE - 1));
            }
            return arr;
        }

        // железная (ironbow) палитра: тёмно-синий -> фиолетовый -> красный -> белый
        constexpr uint8_t[PALETTE_SIZE][3] makeIron()
        {
            constexpr uint8_t stops[4][3] = {
                { 0,   0,   40   }, // тёмно-синий
                { 100, 0,   132  }, // фиолетовый
                { 220, 40,  0    }, // красный
                { 255, 255, 255  }  // белый
            };
            uint8_t arr[PALETTE_SIZE][3]{};
            for (int i = 0; i < PALETTE_SIZE; ++i)
            {
                double t = static_cast<double>(i) / (PALETTE_SIZE - 1);
                const uint8_t (&a)[3] = t < 1.0 / 3.0 ? stops[0] : (t < 2.0 / 3.0 ? stops[1] : stops[2]);
                const uint8_t (&b)[3] = t < 1.0 / 3.0 ? stops[1] : (t < 2.0 / 3.0 ? stops[2] : stops[3]);
                double local = t < 1.0 / 3.0 ? t * 3.0
                             : t < 2.0 / 3.0 ? (t - 1.0 / 3.0) * 3.0
                                              : (t - 2.0 / 3.0) * 3.0;
                arr[i][0] = lerp(a[0], b[0], local);
                arr[i][1] = lerp(a[1], b[1], local);
                arr[i][2] = lerp(a[2], b[2], local);
            }
            return arr;
        }
    } // namespace palette_detail

    struct ColorPalette
    {
        public:


        protected:
            // static constexpr: инициализация и заполнение массивов —
            // строго на этапе компиляции.
            inline static constexpr int PALETTE_SIZE = palette_detail::PALETTE_SIZE;

            static constexpr uint8_t palette_black_and_white[PALETTE_SIZE][3]
                = palette_detail::makeBlackAndWhite();
            static constexpr uint8_t palette_iron[PALETTE_SIZE][3]
                = palette_detail::makeIron();

            // гарантия: значения реально вычислены во время компиляции
            static_assert(palette_black_and_white[0][0] == 0 && palette_black_and_white[PALETTE_SIZE - 1][2] == 255);
            static_assert(palette_iron[0][0] == 0 && palette_iron[PALETTE_SIZE - 1][0] == 255
                          && palette_iron[PALETTE_SIZE - 1][1] == 255 && palette_iron[PALETTE_SIZE - 1][2] == 255);
    };

} // namespace LeoChoo
