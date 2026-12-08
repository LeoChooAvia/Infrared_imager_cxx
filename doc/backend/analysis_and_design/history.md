# История создания бэкенда «Infrared Imager CXX»

Составлено по `git log`/`git show`. Охватывает историю бэкенда и фронтенда;
коммиты, не касающиеся кода (README, `.vscode`, doc), упомянуты как контекст.
Автор всех коммитов — Lev Chuvashov.

## Лента коммитов бэкенда

```
 2026-11-30  b7e098e  Added Parser.hpp with bool readFromFile()
    │
    ├─ src/backend/include/Parser.hpp   (первый класс ThermalImage + парсер CSV)
    ├─ test_csvs/00001..00005.CSV        (примеры кадров 24x32)
    ├─ src/main.cpp, CMakeLists.txt
    └─ контекст: .vscode/, AGENTS.md, .gitignore, README.md, .DS_Store
    ▼
 2026-11-30  382373e  Added more classes and improving classes and header names
    │
    ├─ Parser.hpp → ThermalImage.hpp (renamed + restructured)
    └─ один базовый класс ThermalImage (arr_, width/height, operator[], readFromFile)
    ▼
 2026-12-01  d1d7d66  Added TerminalGraphic class
    │
    ├─ TerminalGraphic — print-методы для консоли
    └─ ThermalImage.hpp + main.cpp
    ▼
 2026-12-01  8d4ed26  Untrack .vscode and ignore it
    │  (контекст: .gitignore; бэкендные изменения — нет)
    ▼
 2026-12-01  c0cf517  void normalize() bug fix
    │
    └─ ThermalImage.hpp — исправлен backspace в normalize() (сброс min/max)
    ▼
 2026-12-01  5503ae0  Updated README.md and added more printX() func
    │
    ├─ printNormalizedMatrix / printRawMatrix (printX)
    └─ README.md (контекст), ThermalImage.hpp, main.cpp
    ▼
 2026-12-01  e87888c  Added old doc/ and 2 palette
    │
    ├─ printASCII/printUNICODE + toIndex (printX расширение)
    ├─ палитры ASCII и UNICODE (CONSOLE, не RGB)
    └─ doc/GUI_DESCRIPTION.md + картинки (контекст, не бэкенд)
    ▼
 2026-12-03  104ba91  Added short ASCII palette
    │
    ├─ LEOCHOO_ASCII_SHORT → укороченная палитра (".-=+*#")
    ├─ printASCII/printUNICODE пишут через os (не std::cout)
    └─ ThermalImage.hpp + main.cpp
    ▼
 2026-12-03  1ed22ef  Added Interpolation.hpp Image.hpp TerminalGraphic.hpp ThermalImage.hpp
    │
    ├─ Image.hpp          (размерности RAW_HEIGHT/RAW_WIDTH)
    ├─ Interpolation.hpp  (шаблон Interpolation<T> + статические методы)
    ├─ TerminalGraphic.hpp (вынос printX в отдельный класс)
    ├─ ThermalImage.hpp   (240 строк → 45)
    └─ main.cpp
    ▼
 2026-12-03  2ec2387  Added ColorPalette.hpp
    │
    ├─ constexpr-таблицы BLACK_AND_WHITE / IRON (1024 entries)
    └─ Interpolation.hpp + ThermalImage.hpp
    ▼
 2026-12-04  f023c40  Added Doxygen comments to TerminalGraphic.hpp
    │
    ├─ Doxygen-комментарии (/** @brief ... @tparam ... */)
    ├─ TerminalGraphic.cpp (87 строк)
    └─ Interpolation.hpp + ThermalImage.hpp
    ▼
 2026-12-04  9b9602b  Added *->getImageBuf()
    │
    └─ единый getImageBuf() для RGB-буфера
    ▼
 2026-12-04  53e014a  Backend v0.1
    │
    ├─ Image.hpp → ImageBase.hpp
    ├─ NormalizedImage.hpp / RawImage.hpp (новые слои)
    ├─ InterpolatedRawImage.hpp
    ├─ InterpolatedNormalizedImage.hpp
    ├─ InterpolatedImage.hpp (RGB-буфер fltk)
    ├─ InterpolationBase.hpp
    ├─ ColorPalette.hpp (переписан)
    ├─ 5 .cpp-файлов (InterpolatedImage, InterpolatedRawImage, Interpolation, NormalizedImage, RawImage, ColorPalette, InterpolatedImage, TerminalGraphic, ThermalImage)
    ├─ getImageBuf() (единый интерфейс рендера)
    └─ main.cpp — пример использования бэкенда (pipeline от загрузки до стрелки)
    ▼
 2026-12-04  ff38de9  Added backend doc
    │
    └─ doc/backend/analysis_and_design/ (analysis, design, history, challenges)
    ▼
 2026-12-04  30becbe..11eea58  Frontend: переход на InterpolatedImage и реструктуризация
    │
    ├─ 30becbe  use InterpolatedImage in primary completed frontend
    ├─ 40a9d28  move constants to separated file (consts.hpp)
    ├─ 11eea58  restructure frontend (MainWindow/AppState/ImageView/Callbacks/Layout/Parsers)
    ▼
 2026-12-05  d8dcc95..822e139  Наведение порядка во фронтенде
    │
    ├─ d8dcc95  start to change c-str using
    ├─ 84f60b2  change comments and remove useless includes
    ├─ 7ebc9a2  delete class which was created for one method
    ├─ 92db694  move interpolation_names to constants
    ├─ cdff021  tidy frontend constants and clean up window
    ├─ 4ece29a  decouple ImageView from AppState
    └─ 822e139  unify frontend naming and comment style
    ▼
 2026-12-05  8ff7ad5  split build into backend and frontend targets
    │
    ├─ CMakeLists.txt — таргеты Thermal_back / Thermal_front, FLTK только фронту
    └─ src/main.cpp → src/main_back.cpp + src/main_front.cpp
    ▼
 2026-12-08  06c2ef5  Added HIGH_CONTRAST pallete
    │
    ├─ ColorPalette: третья палитра (жёсткая развилка по порогу contrast)
    └─ setPalette(PaletteType, float contrast)
    ▼
 2026-12-08  32d8ff2  Added ImageSaver   (текущий артефакт)
    │
    └─ ImageSaver::saveToFile() — сохранение RGB-буфера в 24-bit BMP
```

## По этапам

### Этап 1 — Первая версия бэкенда (2026-11-30, b7e098e / 382373e)
- `Parser.hpp` с классом `ThermalImage`: `arr_[24][32]`, `operator[]`,
  `bool readFromFile(path)` (читает CSV, в случае ошибки возвращает false /
  бросает `std::runtime_error`).
- `ThermalImage.hpp` — переименован и переработан в один класс.

### Этап 2 — Консольный рендер (2026-12-01, d1d7d66 / c0cf517 / 5503ae0 / e87888c)
- `TerminalGraphic` — печать матриц в терминал (printNormalizedMatrix,
  printRawMatrix, printASCII/printUNICODE, `toIndex`).
- Исправленный баг в `normalize()` (сброс min/max перед вычислениями).
- Палитры ASCII (70 символов) и UNICODE (5 блоков) для консольного вывода.

### Этап 3 — Улучшение консольного вывода (2026-12-03, 104ba91)
- Короткая ASCII-палитра (`LEOCHOO_ASCII_SHORT`).
- printX пишут через `std::ostream&` (не `std::cout`).
- Инверсия значения перед lookup.

### Этап 4 — Интерполяция и палитры (2026-12-03/04, 1ed22ef / 2ec2387 / f023c40 / 9b9602b)
- `Interpolation.hpp` — `Interpolation<float>` (NEAREST/BILINEAR), explicit instantiation.
- `Image.hpp` → `ImageBase.hpp` — размерности.
- `ColorPalette.hpp` — constexpr-таблицы (BLACK_AND_WHITE/IRON).
- Doxygen-комментарии.
- `*->getImageBuf()` — единый интерфейс.

### Этап 5 — Backend v0.1 (2026-12-04, 53e014a)
- Полная иерархия бэкенда с раздельными слоями (RawImage → NormalizedImage →
  Interpolated{Raw, Normalized, Image} → ColorPalette + Interpolation).
- `TerminalGraphic` — отдельный слой представлений (виртуальное наследование).
- `ThermalImage` — фасад, оркестрирующий `render()`.
- `main.cpp` — пример использования (load → render → getImageBuf → getRawBuf →
  getMin/MaxTemperature → reload).

### Этап 6 — Фронтенд на FLTK (2026-12-04/05, 30becbe..822e139)
- Переход фронтенда на бэкенд-фасад `InterpolatedImage`/`ThermalImage`
  (zero-copy RGB-буфер через `ImageView::setBuffer`).
- Реструктуризация: `MainWindow`, `AppState` (единое состояние), `ImageView`,
  `Callbacks`, `Layout` (пересчёт раскладки при resize), `Parsers` (индексы
  списков → enum бэкенда), `consts.hpp` (все размеры/имена).
- Разделение сборки на таргеты `Thermal_back`/`Thermal_front` (8ff7ad5);
  `main.cpp` разделён на `main_back.cpp` и `main_front.cpp`.

### Этап 7 — Расширения бэкенда (2026-12-08, 06c2ef5 / 32d8ff2)
- `HIGH_CONTRAST` — третья палитра: жёсткая развилка по порогу `contrast`
  ([0,1], клампится; `setPalette(PaletteType, float contrast)`).
- `ImageSaver` — сохранение текущего RGB-буфера в uncompressed 24-bit BMP
  (`saveToFile(path)`; strong-гарантия не требуется, пишет из буфера на месте).

## Архитектурная эволюция бэкенда

```
 11.30  Parser.hpp / ThermalImage.hpp
        └─ arr_ + bool readFromFile + operator[]
                    │
 12.01  TerminalGraphic (printX)      ┐
        normalize() bug fix           ├─ консольный слой представлений
        printNormalized/RawMatrix     ┘
                    │
 12.03  Interpolation.hpp            Image.hpp / InterpolationBase / NormalizedImage / RawImage
        Interpolation<float>         (20 строк → шаблон + статические методы)
                    │
 12.03  ColorPalette.hpp             constexpr-таблицы (BLACK_AND_WHITE/IRON)
                    │
 12.04  Backend v0.1
        ImageBase → RawImage → NormalizedImage → InterpolatedRawImage /
        InterpolatedNormalizedImage → InterpolatedImage (RGB-буфер)
        + TerminalGraphic (виртуальное наследование, одним экземпляром)
        + ThermalImage (facade, render())
```

## Ключевые изменения

| Период | Что изменилось |
|--------|----------------|
| 11.30 | Первый парсер CSV; первый класс `ThermalImage` |
| 11.30→12.01 | TerminalGraphic (printX); исправление normalize() |
| 12.01→12.03 | Палитры ASCII/UNICODE; короткая ASCII-палитра |
| 12.03 | Интерполяция (NEAREST/BILINEAR), Image.hpp, ColorPalette |
| 12.04 | Doxygen; getImageBuf(); Backend v0.1 (полная иерархия); доки |
| 12.04→12.05 | Фронтенд на FLTK: реструктуризация, consts, split-таргеты |
| 12.08 | HIGH_CONTRAST-палитра; ImageSaver (BMP) |

## Примечания

- Все коммиты — Lev Chuvashov; релизная точка v0.1 — это имя коммита `53e014a`,
  тегов и веток нет.
- `doc/backend/analysis_and_design/` (анализ, проектирование, history) была
  создана после завершения Backend v0.1 (2026-12-04, ff38de9).
- Описание FLTK-фронтенда — в `doc/frontend/GUI_DESCRIPTION.md`.
