# Infrared Imager CXX — инструмент для обработки инфракрасных изображений

Программа для анализа данных ИК-тепловизоров: чтение CSV-снимков матрицы
температур 32×24, нормализация, интерполяция ×32 (до 1024×768), цветизация
палитрами, вывод в терминал и графический интерфейс на FLTK, сохранение в BMP.
Работает с файлами сырых снимков этого тепловизора -> https://youtu.be/7j6DSND6Ass

## 🚀 Сборка и запуск

Проект написан на C++17 и собирается через CMake. **Требуется FLTK**
(нужен таргету фронтенда; `find_package(FLTK REQUIRED)` выполняется всегда).

```bash
cmake -B build
cmake --build build
```

CMake собирает два исполняемых файла:

| Таргет | Точка входа | Назначение |
|--------|-------------|------------|
| `Thermal_back`  | `src/main_back.cpp`  | консольный пример работы с бэкендом (загрузка, печать в терминал, сохранение BMP) |
| `Thermal_front` | `src/main_front.cpp` | графический интерфейс на FLTK |

Запускать лучше из каталога `build/` (пути к тестовым CSV в примере заданы
относительно него — `../test_csvs/00001.CSV`):

```bash
cd build
./Thermal_back    # консольный пример
./Thermal_front   # GUI
```

## 📁 Структура проекта

- `src/backend/` — бэкенд: фасад `ThermalImage` (`include/ThermalImage.hpp`)
  над слоями загрузки CSV, нормализации, интерполяции, палитр и сохранения BMP.
  Не зависит от FLTK.
- `src/frontend/` — фронтенд на FLTK (`MainWindow`, `AppState`, `ImageView`,
  `Callbacks`, `Parsers`, `Layout`, `consts.hpp`).
- `src/main_back.cpp`, `src/main_front.cpp` — точки входа двух таргетов.
- `test_csvs/` — примеры кадров 32×24 (CSV).
- `doc/` — документация:
  - `doc/backend/analysis_and_design/` — анализ, проектирование, история,
    сложности бэкенда;
  - `doc/frontend/GUI_DESCRIPTION.md` — описание GUI.

## 🔧 Кратко о бэкенде

```cpp
LeoChoo::ThermalImage ti{"path/to/frame.csv"};  // загрузка + render()
ti.setInterpolationMethod(LeoChoo::InterpolationMethods::BILINEAR);
ti.setPalette(LeoChoo::PaletteType::IRON);      // + HIGH_CONTRAST с порогом
ti.render();                                    // после любых сеттеров
uint8_t* rgb = ti.getImageBuf();                // 1024×768×3, zero-copy
```

Подробности — в Doxygen-комментариях `src/backend/include/` и в
`doc/backend/analysis_and_design/`.
