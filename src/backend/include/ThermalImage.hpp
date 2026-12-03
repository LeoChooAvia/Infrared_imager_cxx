#pragma once

#include <cstdint>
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
    inline constexpr uint32_t WIDTH = 32;
    inline constexpr uint32_t HEIGHT = 24;

    // базовый класс для двумерной матрицы изображения
    struct ImageBase 
    {
        public:
            const uint32_t width = WIDTH;
            const uint32_t height = HEIGHT;

            float* operator[](uint32_t i)
            {
                return arr_[i];
            }
            const float* operator[](uint32_t i) const 
            { 
                return arr_[i]; 
            }

            float arr_[HEIGHT][WIDTH] {};

        protected:
            
        
        private:
            
    };

    // Реализует функционал ввода из .csv
    struct RawImage : public ImageBase
    {
        public:
            RawImage(const std::string& path_to_csv)
            {
                if(!readFromFile(path_to_csv))
                    throw std::runtime_error("Incorrect file path: " + path_to_csv);
            }

            bool readFromFile(const std::string& path_to_csv)
            {
                std::ifstream ifs(path_to_csv);
                if(!ifs.is_open())
                    return false;
                
                for(size_t i = 0; i < height; i++)
                    for (size_t j = 0; j < width; j++)
                    {
                        while (ifs.peek() == ',') ifs.get();
                        if (!(ifs >> arr_[i][j]))
                            throw std::runtime_error("Error while reading csv: (" + path_to_csv + 
                                                     ") on " + std::to_string(i*width + j) + " number");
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

        private:
            
    };

    // нормализованное изображени
    struct NormalizedImage : public ImageBase
    {
        public:
            NormalizedImage (const RawImage& raw_image, float min_temperature, float max_temperature) 
            : minTemperature_{min_temperature}, maxTemperature_{max_temperature}
            {
                normalize(raw_image, min_temperature, max_temperature);
            }

            // автоопределение границ температуры
            NormalizedImage (const RawImage& raw_image)
            {
                normalize(raw_image);
            }

            void normalize(const RawImage& raw_image, float min_temperature, float max_temperature)
            {
                maxTemperature_ = max_temperature;
                minTemperature_ = min_temperature;

                float a = 0.0, b = 1.0;
                const float range = maxTemperature_ - minTemperature_;

                for(size_t i = 0; i < raw_image.height; i++)
                    for(size_t j = 0; j < raw_image.width; j++)
                    {
                        if (range <= 0.0f)
                            arr_[i][j] = 0.0f;
                        else
                            arr_[i][j] = std::clamp(a + ( (raw_image.arr_[i][j] - minTemperature_)*(b - a) ) / range, a, b);
                    }
            }

            void normalize(const RawImage& raw_image)
            {
                maxTemperature_ = raw_image.arr_[0][0];
                minTemperature_ = raw_image.arr_[0][0];
                for(size_t i = 0; i < raw_image.height; i++)
                    for(size_t j = 0; j < raw_image.width; j++)
                    {
                        maxTemperature_ = std::max(maxTemperature_, raw_image.arr_[i][j]);
                        minTemperature_ = std::min(minTemperature_, raw_image.arr_[i][j]);
                    }

                normalize(raw_image, minTemperature_, maxTemperature_);
            }
        
        protected:
            float minTemperature_{}, maxTemperature_{};


        private:

    };

    // класс - оркестратор для всех остальных классов
    class ThermalImage
    {

    };

    // Класс длы вывода картинки в консось
    class TerminalGraphic
    {
        public:
            TerminalGraphic(const RawImage& raw_image, const NormalizedImage& normalized_image)
            : rawImage_{raw_image}, normalizedImage_{normalized_image}
            {}

            // Выводит нормализованyю матрицу с точность до precision знаком после запятой
            void printNormalized(std::ostream& os, uint8_t precision = 2)
            {
                os << std::fixed << std::setprecision(precision);

                for(size_t i = 0; i < normalizedImage_.height; i++)
                {
                    for(size_t j = 0; j < normalizedImage_.width; j++)
                    {
                        os << normalizedImage_.arr_[i][j] << "\t";
                    }
                    os << std::endl;
                }
            }

            // Выводит сырую матрицу с точность до precision знаком после запятой
            void printRaw(std::ostream& os, uint8_t precision = 2)
            {
                os << std::fixed << std::setprecision(precision);

                for(size_t i = 0; i < rawImage_.height; i++)
                {
                    for(size_t j = 0; j < rawImage_.width; j++)
                    {
                        os << rawImage_.arr_[i][j] << "\t";
                    }
                    os << std::endl;
                }
            }

            // Выводит в палитре ASCII
            void printASCII(std::ostream& os)
            {
                for(size_t i = 0; i < normalizedImage_.height; i++)
                {
                    for(size_t j = 0; j < normalizedImage_.width; j++)
                    {
                        std::size_t idx = toIndex(1.0 - normalizedImage_.arr_[i][j], paletteASCII_.size() - 1);
                        os << paletteASCII_[idx] << paletteASCII_[idx];
                    }
                    os << std::endl;
                }
            }

            // Выводит в палитре UNICODE
            void printUNICODE(std::ostream& os)
            {
                for(size_t i = 0; i < normalizedImage_.height; i++)
                {
                    for(size_t j = 0; j < normalizedImage_.width; j++)
                    {
                        std::size_t idx = toIndex(1.0 - normalizedImage_.arr_[i][j], paletteUNICODE_.size() - 1);
                        os << paletteUNICODE_[idx] << paletteUNICODE_[idx];
                    }
                    os << std::endl;
                }
            }

        protected:
            RawImage rawImage_;
            NormalizedImage normalizedImage_;

            #ifndef LEOCHOO_ASCII_SHORT
                std::string paletteASCII_ =
                    " .'`^\""
                    ",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
            #endif

            #ifdef LEOCHOO_ASCII_SHORT
                std::string paletteASCII_ = ".-=+*#";
            #endif

            std::string paletteUNICODE_ = " ░▒▓█";


            // value ∈ [0.0, 1.0]  →  index ∈ [0, n]
            // n — максимальный индекс (обычно palette.size() - 1)
            std::size_t toIndex(float value, std::size_t n) {
                if (n == 0) return 0;
                const float v = std::clamp(value, 0.0f, 1.0f);
                const auto idx = static_cast<std::size_t>(std::lround(v * static_cast<float>(n)));
                return std::min(idx, n); // страховка от погрешности float
            }

        private:

    };
} // namespace LeoChoo