#pragma once

#include <cstdint>
#include <string>
#include <fstream>
#include <stdexcept>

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

        protected:
            float arr_[HEIGHT][WIDTH] {};
        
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

    };


    class TerminalGraphic : public ImageBase
    {

    };

    // класс - оркестратор для всех остальных классов
    class ThermalImage : public ImageBase
    {
        public:

        protected:
            RawImage rawImage_{};
            NormalizedImage normalizedImage_{};

        private:

    };
} // namespace LeoChoo