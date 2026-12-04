#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>

#include "ThermalImage.hpp"

using namespace LeoChoo;

/*
 * Пример работы с бэкендом.
 *
 * Фронтенд общается с бэкендом ТОЛЬКО через объект ThermalImage
 * (достаточно подключить "ThermalImage.hpp"). Он хранит один кадр 32x24
 * и все, что из него получается: нормализацию, интерполированное
 * изображение 1024x768 и RGB-буфер для fltk.
 *
 * Схема работы:
 *
 *   1. Создать объект:          ThermalImage ti{"path.csv"};  (внутри уже вызывается render())
 *   2. Настроить (по желанию):  setInterpolationMethod(...), setPalette(...)
 *   3. Пересчитать:             render()
 *   4. Забрать результат:       getImageBuf() / getBufSize() / getRawBuf()
 *   5. Новый кадр:              readFromFile(...) -> render()
 *
 * Важно: сеттеры и readFromFile только меняют состояние и НЕ перерисовывают
 * изображение. Результат обновляется только после вызова render().
 */
int main() try
{
    // ---------------------------------------------------------------
    // 1. Создание и загрузка кадра
    // ---------------------------------------------------------------
    // Конструктор читает .csv (32x24 значений температуры) и сразу вызывает
    // render() с настройками по умолчанию: интерполяция NEAREST, палитра
    // чёрно-белая. Если файл не открылся или содержит некорректные данные,
    // бросается std::runtime_error (см. catch внизу).
    // Объект можно держать на стеке: большие буферы лежат в куче (std::vector).
    ThermalImage ti{"../test_csvs/00001.CSV"};

    // ---------------------------------------------------------------
    // 2. Вывод в терминал (для отладки, фронтенду не нужен)
    // ---------------------------------------------------------------
    // Все print-методы только читают данные и принимают любой std::ostream.
    ti.printASCII(std::cout);
    ti.printUNICODE(std::cout);
    // ti.printRawMatrix(std::cout, 1);         // температуры, 1 знак после запятой
    // ti.printNormalizedMatrix(std::cout, 3);  // значения [0, 1], 3 знака

    // ---------------------------------------------------------------
    // 3. Настройка отображения
    // ---------------------------------------------------------------
    // Метод интерполяции: NEAREST (квадраты) или BILINEAR (плавно).
    ti.setInterpolationMethod(InterpolationMethods::BILINEAR);
    // Палитра: BLACK_AND_WHITE (по умолчанию) или IRON.
    ti.setPalette(PaletteType::IRON);

    // Текущие значения можно прочитать, например, чтобы отметить пункт в меню.
    const bool is_bilinear = ti.getInterpolationMethod() == InterpolationMethods::BILINEAR;
    const bool is_iron = ti.getPalette() == PaletteType::IRON;
    std::cout << "bilinear: " << is_bilinear << ", iron: " << is_iron << '\n';

    // Применяем настройки: пересчитывает нормализацию, интерполяцию и RGB-буфер.
    // Без этого вызова картинка останется такой, какой была до сеттеров.
    ti.render();

    // ---------------------------------------------------------------
    // 4. Получение изображения для fltk
    // ---------------------------------------------------------------
    // RGB-буфер: INTERPOLATION_WIDTH x INTERPOLATION_HEIGHT пикселей,
    // 3 байта (R, G, B) на пиксель, строки идут подряд (row-major).
    uint8_t* buf = ti.getImageBuf();
    const std::size_t buf_size = ti.getBufSize(); // в байтах: W * H * 3

    // С fltk это выглядит так (без копирования, fltk читает наш буфер):
    //
    //   Fl_RGB_Image img{ti.getImageBuf(), INTERPOLATION_WIDTH, INTERPOLATION_HEIGHT, 3};
    //   box->image(img);
    //
    // Указатель действителен всё время жизни ti и после render() остаётся тем
    // же самым: render() переписывает содержимое буфера на месте. Поэтому после
    // render() достаточно перерисовать виджет (box->redraw()).
    // Не вызывайте render() из другого потока, пока fltk рисует буфер.
    const std::size_t pixel = (100 * INTERPOLATION_WIDTH + 200) * IMAGE_CHANNELS; // x = 200, y = 100
    std::cout << "buffer: " << INTERPOLATION_WIDTH << "x" << INTERPOLATION_HEIGHT
              << ", " << buf_size << " bytes, pixel(200,100) = ("
              << int(buf[pixel]) << ", " << int(buf[pixel + 1]) << ", " << int(buf[pixel + 2]) << ")\n";

    // ---------------------------------------------------------------
    // 5. Температура под курсором мыши
    // ---------------------------------------------------------------
    // getRawBuf() возвращает интерполированные температуры в тех же
    // координатах, что и картинка (INTERPOLATION_WIDTH x INTERPOLATION_HEIGHT
    // значений float, row-major). Поэтому координаты мыши внутри виджета
    // используются напрямую.
    const float* temps = ti.getRawBuf();
    const std::size_t mouse_x = 200, mouse_y = 100;
    std::cout << "temperature at (" << mouse_x << ", " << mouse_y << "): "
              << temps[mouse_y * INTERPOLATION_WIDTH + mouse_x] << '\n';

    // ---------------------------------------------------------------
    // 5.1. Диапазон температур для легенды
    // ---------------------------------------------------------------
    // Температуры, соответствующие краям палитры (холодный и горячий конец).
    // Актуальны после render().
    std::cout << "legend: " << ti.getMinTemperature() << " .. " << ti.getMaxTemperature() << '\n';

    // ---------------------------------------------------------------
    // 6. Загрузка другого кадра
    // ---------------------------------------------------------------
    // Настройки (метод интерполяции и палитра) сохраняются. После чтения
    // обязательно вызвать render(), иначе буфер останется от старого кадра.
    // При ошибке readFromFile бросает std::runtime_error. Ловите его в UI и
    // показывайте сообщение (e.what()). Прежний кадр при этом не портится
    // (данные сначала читаются во временный буфер), так что объект остаётся
    // в согласованном состоянии и продолжает показывать старую картинку.
    try
    {
        ti.readFromFile("../test_csvs/00001.CSV");
        ti.render();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Cannot load frame: " << e.what() << '\n';
    }

    return 0;
}

catch(const std::exception& e)
{
    std::cerr << e.what() << '\n';
    return 1;
}

catch(...)
{
    std::cerr << "Ooops! Something has been broken!\n";
    return 1;
}
