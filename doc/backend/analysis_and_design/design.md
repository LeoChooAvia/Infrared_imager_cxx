# Проектирование бэкенда «Infrared Imager CXX»

## 1. Общий дизайн: фасад + слои

Бэкенд устроен как фасад `ThermalImage` поверх четырёх слоёв:

```
┌─────────────────────────────────────────────────────────────┐
│                     ThermalImage (facade)                   │
│  ThermalImage(path) │ render() │                            │
│  (публичные get-методы объявлены/унаследованы)              │
└───────────────┬───────────────────────────────┬─────────────┘
                │ virtual inheritance          │ virtual inheritance
        ┌───────▼────────┐              ┌──────▼───────────────┐
        │ TerminalGraphic│              │ InterpolatedImage    │
        │ (view layer)   │              │ (image layer)        │
        └────────────────┘              └──────────┬───────────┘
                                                   │ uses
                                       ┌──────────▼───────────┐
                                       │ Interpolation<float> │
                                       │ (static, explicit    │
                                       │  instantiation)      │
                                       └──────────────────────┘
```

Правила:

- `ThermalImage` — единственный публичный объект для фронтенда
  (`src/main_front.cpp`; консольный пример — `src/main_back.cpp`).
- Сеттеры (`setInterpolationMethod`, `setPalette`, `readFromFile`) **не
  перерисовывают** — изображение обновляется только через `render()`. Это даёт
  предсказуемый порядок: настроить → render → читать буферы.
- Все print-методы `TerminalGraphic` — чистые представления без мутаций.

## 2. Компоненты

### 2.1. ImageBase

Константы `RAW_WIDTH = 32`, `RAW_HEIGHT = 24` (`inline constexpr`).
Никакой логики — только размерности.

### 2.2. RawImage

```
RawImage
  ├─ float raw_arr_[24][32]
  └─ bool readFromFile(path)  // бросает std::runtime_error
```

Алгоритм `readFromFile`:

```
1. ifstream(path) — если не открылся → throw
2. tmp_arr[24][32] = 0
3. для i,j: пропустить запятые/пробелы; ifs >> tmp_arr[i][j]
      неудача → throw (старый кадр цел)
4. clear(); проверить badbit → throw
5. std::copy(tmp → raw_arr_)
6. return true
```

Strong guarantee: при любой ошибке `raw_arr_` остаётся прежним.

### 2.3. NormalizedImage

```
NormalizedImage : RawImage (virtual)
  ├─ float min_temperature_, max_temperature_
  ├─ float normalized_arr_[24][32]
  ├─ void normalize()                  // auto min/max
  ├─ void normalize(min, max)          // явный range
  ├─ float getMinTemperature() const
  └─ float getMaxTemperature() const
```

Формула нормализации:

```
t = clamp((raw - min) / (max - min), 0, 1)
```

Если `max <= min` — все ячейки = 0.0.

### 2.4. InterpolationBase / Interpolation<float>

```
INTERPOLATION_K = 32
INTERPOLATION_WIDTH  = 32 * 32 = 1024
INTERPOLATION_HEIGHT = 24 * 32 = 768
IMAGE_CHANNELS = 3

enum class InterpolationMethods { NEAREST, BILINEAR, BICUBIC }
```

Чисто статические методы, explicit instantiation:

```
template<typename T> Interpolation<T>
  ├─ nearest_interpolate_(src, dst)
  ├─ bilinear_interpolate_(src, dst)
  ├─ bicubic_interpolate(src, dst)    // STUB: вызывает bilinear
  └─ interpolate_(method, src, dst)   // dispatch
```

### 2.5. InterpolatedRawImage / InterpolatedNormalizedImage

Два слоя, которые разделяют `raw_arr_` и `normalized_arr_` с интерполированными копиями:

```
InterpolatedRawImage : RawImage (virtual), Interpolation<float>
  └─ vector<float> interp_raw_arr_[1024*768]      // getRawBuf()

InterpolatedNormalizedImage : NormalizedImage (virtual), Interpolation<float>
  └─ vector<float> interp_normalized_arr_[1024*768]
```

### 2.6. InterpolatedImage

```
InterpolatedImage : InterpolatedRawImage, InterpolatedNormalizedImage, ColorPalette
  ├─ setInterpolationMethod / getInterpolationMethod
  ├─ interpolateRawImage()        // method → interp_raw_arr_
  ├─ interpolateNormalizedImage() // method → interp_normalized_arr_
  ├─ interpolateImage()           // → image_buffer_ (RGB)
  ├─ getImageBuf() / getBufSize()
  └─ vector<uint8_t> image_buffer_  // 1024*768*3 = 2.36 MB
```

### 2.7. ColorPalette

```
enum class PaletteType { BLACK_AND_WHITE, IRON, HIGH_CONTRAST }

ColorPalette
  ├─ setPalette(type, contrast = 0.5) / getPalette
  │    // contrast — порог [0,1] для HIGH_CONTRAST (ниже → чёрный,
  │    // выше → белый); клампится в [0,1]; другими палитрами игнорируется
  └─ colorAt(float v) → {R,G,B}    // 1024-entry constexpr tables
```

Таблицы (Black&White, Ironbow) строятся на этапе компиляции (`constexpr`),
гарантируется `static_assert`. Индекс: `lround(clamp(v,0,1) * 1023)`.
`HIGH_CONTRAST` таблицей не пользуется: `colorAt` возвращает чёрный/белый
по сравнению `v` с порогом `contrast_`.

### 2.8. TerminalGraphic

```
TerminalGraphic : NormalizedImage, RawImage (both virtual)
  ├─ printNormalizedMatrix(os, precision)
  ├─ printRawMatrix(os, precision)
  ├─ printASCII(os)     // 70-символный ramp (или 6 при LEOCHOO_ASCII_SHORT)
  ├─ printUNICODE(os)   // 5-шаговый блок-ramp
  └─ toIndex(value, n)  // clamp + lround + min
```

Принцип инверсии: `1.0 - normalized` перед lookup, глифы дублируются (2×).

### 2.9. ThermalImage (фасад)

```
ThermalImage : TerminalGraphic, InterpolatedImage, ImageSaver (virtual)
  ├─ explicit ThermalImage(path_to_csv)   // readFromFile + render()
  ├─ void render()                        // normalize → 2×interpolate → colorize
  └─ void render(min_temperature, max_temperature)  // то же с явным диапазоном
```

### 2.10. ImageSaver

```
ImageSaver : InterpolatedImage (virtual)
  └─ bool saveToFile(path = "image.bmp")   // RGB-буфер → 24-bit BMP
```

Пирует `image_buffer_` (после `render()`) в uncompressed BMP: BGR, снизу
вверх, строки выравниваются по 4 байтам. Возвращает `false` при ошибке
записи (исключений не бросает).

## 3. Поток данных

```
             ┌─────────────┐
             │ ThermalImage│
             │ (facade)    │
             └──────┬──────┘
                    │
   readFromFile ────┤  (tmp → copy, strong guarantee)
                    ▼
   ┌──────────────┐  normalize()
   │  raw_arr_    │───────────► normalized_arr_ (+ min/max)
   │  [24][32]    │
   └──────┬───────┘
          │ (1) interpolateRawImage        (2) interpolateNormalizedImage
          ▼                                   ▼
   interp_raw_arr_                    interp_normalized_arr_
   (1024x768 floats)                  (1024x768 floats)
          │                                   │
          │ getRawBuf()                       ▼ interpolateImage()
          │                            image_buffer_ (RGB, 2.36 MB)
          │                                   │
          │                                   ▼ getImageBuf()
          └──► fltk widget (ImageBuf)   getBufSize() / getMinTemperature() / getMaxTemperature()
```

## 4. API фронтенда (контракты)

```
// Конструктор: загрузка + render()
ThermalImage ti{"frame.csv"};

// Изменить настройки
ti.setInterpolationMethod(InterpolationMethods::BILINEAR);
ti.setPalette(PaletteType::IRON);

// Пересчитать (обязательно после сеттеров)
ti.render();

// Получить результат (zero-copy)
uint8_t* buf = ti.getImageBuf();          // 1024x768x3
size_t sz    = ti.getBufSize();
const float* temps = ti.getRawBuf();      // 1024x768 floats
float min_t = ti.getMinTemperature();
float max_t = ti.getMaxTemperature();

// Явный диапазон нормализации (легенда/пережатие палитры)
ti.render(min_t, max_t);

// Сохранение текущего буфера в BMP
ti.saveToFile("image.bmp");               // true/false, без исключений

// Новый кадр
ti.readFromFile("new.csv");               //бросает runtime_error
ti.render();
```

Инварианты:

- `image_buffer_` / `interp_raw_arr_` не перевыделяются между `render()`
  (только переписываются) — указатели валидны.
- `render()` до `readFromFile()` даст неопределённые (нулевые) данные.
- После `readFromFile` обязательно `render()`.
- Не вызывайте `render()` из другого потока, пока fltk рисует буфер.

## 5. Диаграмма последовательности render()

```
User/Frontend          ThermalImage          Interpolation<float>
─────────────          ────────────          ───────────────────
setMethod(BILINEAR) ──► interpolation_method_ = BILINEAR
setPalette(IRON)    ──► palette_type_ = IRON
render()            ──► normalize()
                        (min/max из raw_arr_,
                         normalized_arr_ заполнен)
                   ──► interpolateNormalizedImage()
                        ──► interpolate_(BILINEAR, normalized_arr_, interp_normalized_arr_)
                         50% bilinear over 32x24 → 1024x768
                   ──► interpolateRawImage()
                        ──► interpolate_(BILINEAR, raw_arr_, interp_raw_arr_)
                   ──► interpolateImage()
                        for each pixel: colorAt(v) → image_buffer_[3 bytes]
                   ◄── (void)
getImageBuf()       ──► return image_buffer_.data()
```

## 6. Псевдографическая схема RGB-буфера

```
// 1024 x 768 пикселей, 3 байта:
// [0][1][2]     = пиксель (x=0,   y=0) : R G B
// [3][4][5]     = пиксель (x=1,   y=0) : R G B
// ...
// [i*3+2]       = B  (y = i / (1024*3), x = (i mod 1024))

// пример: pixel (200,100) → offset = (100*1024 + 200) * 3 = 307800
```

## 7. Решения по проектированию

| Решение | Почему |
|---------|--------|
| Facade-объект (`ThermalImage`) | У фронтенда один публичный тип, независимо от внутренней иерархии |
| Virtual inheritance для raw/normalized | Одна копия `raw_arr_`; `TerminalGraphic` и `InterpolatedImage` видят один и тот же кадр |
| Static-метод в шаблоне `Interpolation` | Нет неоднозначности при multiple inheritance |
| `constexpr`-таблицы палитр | Zero runtime cost, `static_assert` гарантирует корректность |
| `std::vector` для буферов | `ThermalImage` можно держать на стеке, буферы лежат в куче |
| Zero-copy getters (`getImageBuf`) | Без лишних копий при передаче в fltk |
| Строгая гарантия `readFromFile` | При ошибке старый кадр не ломается |
| Два разных представления нормализованного кадра (`[24][32]` и плоский `vector`) | Eщё не унифицировано — возможно, следует перевести `normalized_arr_` на `vector` |

## 8. Будущие улучшения (не входят в текущую фазу)

- `BICUBIC` метод интерполяции (токен есть в enum, `bicubic_interpolate`
  реализован как заглушка → bilinear).
- `Matrix*` переименование типов (`@todo` в `ImageBase.hpp`).
- Уникальная нормализация (`normalized_arr_` как `vector`, как интерполированный кадр).
- Легенда температур (min/max уже доступны через getters).
- Тестирование: unit-тесты для `normalize()`, `readFromFile()`, `interpolate()`.
