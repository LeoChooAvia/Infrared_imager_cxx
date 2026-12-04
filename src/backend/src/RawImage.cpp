#include "RawImage.hpp"

#include <algorithm>
#include <fstream>
#include <ios>
#include <stdexcept>

namespace LeoChoo
{
    bool RawImage::readFromFile(const std::string& path_to_csv)
    {
        std::ifstream ifs(path_to_csv);
        if(!ifs.is_open())
            throw std::runtime_error("Incorrect file path: " + path_to_csv);
        
        // Парсим во временный буфер: при ошибке текущий кадр остаётся нетронутым.
        float tmp_arr[RAW_HEIGHT][RAW_WIDTH] {};

        for(size_t i = 0; i < raw_height; i++)
            for (size_t j = 0; j < raw_width; j++)
            {
                while (ifs.peek() == ',') ifs.get();
                if (!(ifs >> tmp_arr[i][j]))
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

        std::copy(&tmp_arr[0][0], &tmp_arr[0][0] + RAW_HEIGHT * RAW_WIDTH, &raw_arr_[0][0]);
        return true;
    }
} // namespace LeoChoo
