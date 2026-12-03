#pragma once

/*
Классы для обработки сырого изображения

!переименовать в Matrix.hpp
и соотв. названия классов
*/

#include <string>
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <iomanip>

// Укороченная палитра из 5 символов 
// #define LEOCHOO_ASCII_SHORT

namespace LeoChoo
{
    inline constexpr uint32_t RAW_WIDTH = 32;
    inline constexpr uint32_t RAW_HEIGHT = 24;

    // базовый класс для сырой двумерной матрицы изображения
    class ImageBase 
    {
        public:
            ImageBase() = default;

            const uint32_t raw_width = RAW_WIDTH;
            const uint32_t raw_height = RAW_HEIGHT;

            // float* operator[](uint32_t i)
            // {
            //     return arr_[i];
            // }
            // const float* operator[](uint32_t i) const 
            // { 
            //     return arr_[i]; 
            // }

        protected:
            // float arr_[RAW_HEIGHT][RAW_WIDTH] {};
    };

    // Реализует функционал ввода из .csv
    struct RawImage : public virtual ImageBase
    {
        public:
            RawImage() = default;
            bool readFromFile(const std::string& path_to_csv)
            {
                std::ifstream ifs(path_to_csv);
                if(!ifs.is_open())
                    throw std::runtime_error("Incorrect file path: " + path_to_csv);
                
                for(size_t i = 0; i < raw_height; i++)
                    for (size_t j = 0; j < raw_width; j++)
                    {
                        while (ifs.peek() == ',') ifs.get();
                        if (!(ifs >> raw_arr_[i][j]))
                            throw std::runtime_error("Error while reading csv: (" + path_to_csv + 
                                                     ") on " + std::to_string(i*raw_width + j) + " number");
                        while (ifs.peek() == ',') ifs.get();
                    }
                    
                // failbit/eofbit здесь допустимы: последний оператор >> может
                // остановиться впритык к EOF (файл без завершающего переноса
                // строки) и поставить их (в libc++ при этом заодно и failbit),
                // хотя значение прочитано. Настоящие неудачи чтения уже
                // отлавливал цикл выше. Оставляем только badbit — реальную
                // ошибку I/O.
                const std::ios_base::iostate state = ifs.rdstate();
                ifs.clear();
                if(state & std::ios_base::badbit)
                    throw std::runtime_error("Error while reading file (I/O error): "
                                             + path_to_csv);
                
                return true;
            }

        protected:
            float raw_arr_[RAW_HEIGHT][RAW_WIDTH] {};

        private:
            
    };

    // нормализованное изображение
    struct NormalizedImage : public virtual RawImage
    {
        public:
            NormalizedImage() = default;
        
        protected:
            void normalize(float min_temperature, float max_temperature)
            {
                max_temperature_ = max_temperature;
                min_temperature_ = min_temperature;

                float a = 0.0, b = 1.0;
                const float range = max_temperature_ - min_temperature_;

                for(size_t i = 0; i < RAW_HEIGHT; i++)
                    for(size_t j = 0; j < RAW_WIDTH; j++)
                    {
                        if (range <= 0.0f)
                            normalized_arr_[i][j] = 0.0f;
                        else
                            normalized_arr_[i][j] = std::clamp(a + ( (raw_arr_[i][j] - min_temperature_)*(b - a) ) / range, a, b);
                    }
            }

            void normalize()
            {
                max_temperature_ = raw_arr_[0][0];
                min_temperature_ = raw_arr_[0][0];
                for(size_t i = 0; i < RAW_HEIGHT; i++)
                    for(size_t j = 0; j < RAW_WIDTH; j++)
                    {
                        max_temperature_ = std::max(max_temperature_, raw_arr_[i][j]);
                        min_temperature_ = std::min(min_temperature_, raw_arr_[i][j]);
                    }

                normalize(min_temperature_, max_temperature_);
            }

            float min_temperature_{}, max_temperature_{};
            float normalized_arr_[RAW_HEIGHT][RAW_WIDTH] {};

        private:

    };
} // namespace LeoChoo