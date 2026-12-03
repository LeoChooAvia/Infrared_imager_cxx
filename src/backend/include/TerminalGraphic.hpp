#pragma once

/*
Перенести соотв. класс сюда
*/
namespace LeoChoo
{
    // Класс длы вывода картинки в консось
    class TerminalGraphic : public virtual NormalizedImage, public virtual RawImage
    {
        public:
            TerminalGraphic() = default;

            // Выводит нормализованyю матрицу с точность до precision знаком после запятой
            void printNormalizedMatrix(std::ostream& os = std::cout, uint8_t precision = 2)
            {
                os << std::fixed << std::setprecision(precision);

                for(size_t i = 0; i < RAW_HEIGHT; i++)
                {
                    for(size_t j = 0; j < RAW_WIDTH; j++)
                    {
                        os << normalized_arr_[i][j] << "\t";
                    }
                    os << std::endl;
                }
            }

            // Выводит сырую матрицу с точность до precision знаков после запятой
            void printRawMatrix(std::ostream& os = std::cout, uint8_t precision = 2)
            {
                os << std::fixed << std::setprecision(precision);

                for(size_t i = 0; i < RAW_HEIGHT; i++)
                {
                    for(size_t j = 0; j < RAW_WIDTH; j++)
                    {
                        os << raw_arr_[i][j] << "\t";
                    }
                    os << std::endl;
                }
            }

            // Выводит в палитре ASCII
            void printASCII(std::ostream& os = std::cout)
            {
                for(size_t i = 0; i < RAW_HEIGHT; i++)
                {
                    for(size_t j = 0; j < RAW_WIDTH; j++)
                    {
                        std::size_t idx = toIndex(1.0 - normalized_arr_[i][j], palette_ASCII_.size() - 1);
                        os << palette_ASCII_[idx] << palette_ASCII_[idx];
                    }
                    os << std::endl;
                }
            }

            // Выводит в палитре UNICODE
            void printUNICODE(std::ostream& os = std::cout)
            {
                for(size_t i = 0; i < RAW_HEIGHT; i++)
                {
                    for(size_t j = 0; j < RAW_WIDTH; j++)
                    {
                        std::size_t idx = toIndex(1.0 - normalized_arr_[i][j], palette_UNICODE_.size() - 1);
                        os << palette_UNICODE_[idx] << palette_UNICODE_[idx];
                    }
                    os << std::endl;
                }
            }

        protected:
            #ifndef LEOCHOO_ASCII_SHORT
                std::string palette_ASCII_ =
                    " .'`^\""
                    ",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
            #endif

            #ifdef LEOCHOO_ASCII_SHORT
                std::string paletteASCII_ = ".-=+*#";
            #endif

            std::string palette_UNICODE_ = " ░▒▓█";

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
