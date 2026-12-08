# Сложности при проектировании и реализации бэкенда

Свободная заметка по типичным проблемам, которые возникали при построении
бэкенда (и могут возникнуть при его дальнейшем развитии). Источники —
коммиты и исходники (см. `history.md`).

## 1. Множественное наследование и виртуальная наследуемость

Задача: один экземпляр `raw_arr_` должен быть виден одновременно из
`TerminalGraphic` (рендер в терминал) и из `InterpolatedImage` (интерполяция
→ RGB-буфер). Решение — `virtual`-наследование по всей цепочке:

```cpp
struct NormalizedImage : public virtual RawImage               // raw_arr_ один раз
struct InterpolatedRawImage : public virtual InterpolationBase,
                              public Interpolation<float>,
                              public virtual RawImage {};

class ThermalImage : public virtual TerminalGraphic,
                     public virtual InterpolatedImage {};
```

Сложность: без `virtual`-юнирования матрицы дублировались бы по одной на
ветвь подклассов. Вторичная сложность — `Interpolation<T>` шаблонный класс:
чтобы не возникало неоднозначности при множественном наследовании, его
методы статические, а инстанцирование — явное:

```cpp
// Interpolation.hpp
template<typename T>
class Interpolation {
  protected:
    static void nearest_interpolate_(const T* src, T* dst);
    static void bilinear_interpolate_(const T* src, T* dst);
    static void interpolate_(InterpolationMethods m, const T* src, T* dst);
};

extern template class Interpolation<float>;   // .cpp: template class Interpolation<float>;
```

## 2. Сильная гарантия при загрузке CSV

При ошибке в CSV старый кадр должен оставаться нетронутым. Решение — чтение
во временный буфер, затем `std::copy`:

```cpp
// RawImage.cpp
float tmp_arr[RAW_HEIGHT][RAW_WIDTH] {};
for (size_t i = 0; i < raw_height; i++)
    for (size_t j = 0; j < raw_width; j++)
    {
        while (ifs.peek() == ',') ifs.get();
        if (!(ifs >> tmp_arr[i][j]))
            throw std::runtime_error("Error while reading csv: ...");
        while (ifs.peek() == ',') ifs.get();
    }
// badbit — настоящая ошибка I/O; failbit/eofbit допустимы у EOF
const std::ios_base::iostate state = ifs.rdstate();
ifs.clear();
if (state & std::ios_base::badbit)
    throw std::runtime_error("Error while reading file (I/O error): ...");

std::copy(&tmp_arr[0][0], &tmp_arr[0][0] + RAW_HEIGHT * RAW_WIDTH, &raw_arr_[0][0]);
```

Подводный камень: последний `>>` может впритык к EOF поставить failbit/eofbit
(в libc++ — и failbit), хотя значение успешно прочитано. Поэтому проверять
нужно только `badbit`, остальное игнорировать.

## 3. Центрирование bilinear-интерполяции и границы кадра

Сэмплирование по центрам ячеек и кламп к границам:

```cpp
// Interpolation.cpp
const float sy = std::clamp((i + 0.5f) / INTERPOLATION_K - 0.5f,
                            0.0f, static_cast<float>(RAW_HEIGHT - 1));
const size_t y0 = static_cast<size_t>(sy);
const size_t y1 = std::min<size_t>(y0 + 1, RAW_HEIGHT - 1);
const float fy = sy - y0;
```

Без клампа `sy` на границах превратилось бы в `RAW_HEIGHT - 1 + ε`, и `y1`
перешёл бы за конец массива. Идентично для X.

## 4. Compile-time палитры

Альтернатива — массивы, инициализированные at runtime; для банального
lookup-table это лишний рантайм-накладной расход и возможная гонка инициализации.
Решение — `constexpr` + `static_assert`:

```cpp
// ColorPalette.cpp
constexpr Palette palette_iron = makeIron();
static_assert(palette_iron[0][0] == 0 && palette_iron[PALETTE_SIZE - 1][0] == 255);

// ColorPalette.hpp — слой, независимый от наследования
struct ColorPalette {
    void setPalette(PaletteType type, float contrast = 0.5f);
    PaletteType getPalette() const;
protected:
    const std::array<uint8_t,3>& colorAt(float normalized) const;
    PaletteType palette_type_{PaletteType::BLACK_AND_WHITE};
    float contrast_{0.5f};   // порог [0,1] для HIGH_CONTRAST
};
```

Сложность — `makeIron()` держит распределение stops как локальную переменную
`local` с ветвлением; в constexpr это корректно, но требует осторожности
(никакой динамической памяти, никаких потоков).

## 5. Два разных представления одного кадра

Нормализованный кадр хранится как `float[24][32]`, а интерполированный — как
плоский `std::vector<float>(1024*768)`. Это разные формы данных, и код между
ними работает по-разному:

```cpp
// InterpolatedNormalizedImage.hpp
struct InterpolatedNormalizedImage : public virtual InterpolationBase,
                                     public Interpolation<float>,
                                     public virtual NormalizedImage
{
    protected:
        std::vector<float> interp_normalized_arr_
            {INTERPOLATION_HEIGHT * INTERPOLATION_WIDTH};
};
```

Подход `float[raw_h][raw_w]` (raw/нормализованный) vs плоский `vector`
(интерполированный) не унифицирован — это `@todo` в коде (переименование
`Matrix*`).

## 6. Zero-copy RGB-буфер и пересчёт на месте

Фронтенд (fltk) читает буфер напрямую через указатель:

```cpp
// InterpolatedImage.cpp
void InterpolatedImage::interpolateImage()
{
    for (size_t i = 0; i < interp_normalized_arr_.size(); i++)
    {
        const auto& rgb = colorAt(interp_normalized_arr_[i]);
        image_buffer_[i * IMAGE_CHANNELS]     = rgb[0];
        image_buffer_[i * IMAGE_CHANNELS + 1] = rgb[1];
        image_buffer_[i * IMAGE_CHANNELS + 2] = rgb[2];
    }
}
```

Сложности:
- `image_buffer_` (1024×768×3 ≈ 2.36 МБ) переписывается на месте, чтобы
  указатель оставался валидным — значит, `render()` не должен перевыделять
  буфер.
- Указатель живёт, пока `ThermalImage` жив, и остаётся валидным после `render()`,
  но чьи-либо копия указателя (в фронтенде) могут устареть после
  `readFromFile` + `render()` — ответственность фронтенда.
- `getRawBuf()` возвращает интерполированный raw-кадр (floats, 1024×768) —
  координаты мыши используются напрямую.

## 7. Консольный рендер: инверсия и удвоение глифов

ASCII-палитра плотная внизу (space — холодно), поэтому lookup делается после
инверсии:

```cpp
// TerminalGraphic.cpp
const float inverted = 1.0f - normalized_arr_[i][j];
std::size_t idx = toIndex(inverted, palette_ASCII_.size() - 1);
// глиф удваивается: os << palette_ASCII_[idx] << palette_ASCII_[idx];
```

Циклы печати должны писать только через `std::ostream& os` (а не `std::cout`),
чтобы буфер мог быть перенаправлен в файл. `printRawMatrix` выводит
температуры как есть, `printNormalizedMatrix` — с fixed precision.

## 8. Баг в normalize(): min/max перезаписывались внутри

При нормализации с явным range, например `normalize(min, max)`, значения
`min_temperature_` / `max_temperature_` записывались в поля даже когда
range был пустой/инвертированный, что давало division by zero. Исправлено
в коммите c0cf517:

```cpp
// NormalizedImage.cpp
void NormalizedImage::normalize(float min_temperature, float max_temperature)
{
    max_temperature_ = max_temperature;
    min_temperature_ = min_temperature;   // перезапись сбрасывает min/max

    float a = 0.0f, b = 1.0f;
    const float range = max_temperature_ - min_temperature_;
    for (size_t i = 0; i < RAW_HEIGHT; i++)
        for (size_t j = 0; j < RAW_WIDTH; j++)
        {
            if (range <= 0.0f)
                normalized_arr_[i][j] = 0.0f;
            else
                normalized_arr_[i][j] = std::clamp(
                    a + ((raw_arr_[i][j] - min_temperature_) * (b - a)) / range, a, b);
        }
}
```

Самая тонкость: `normalize()` (auto range) тоже пишет `min/max` в поля,
чтобы легенда фронтенда могла их прочитать. Поэтому сброс min/max должен
рядом ничего не забыть.

## 9. Пустой / инвертированный range

Явный контракт: если `max <= min` — вся матрица становится 0.0 (интерфейс
остаётся «lenient», без исключения):

```cpp
if (range <= 0.0f)
    normalized_arr_[i][j] = 0.0f;
```

Это сохраняет контракт «нормализация всегда даёт [0, 1]», но может ввести
в заблуждение фронтенд — нужно следить за min/max getter'ами (для легенды),
а не предполагая, что диапазон «правильный».

## 10. Strict ordering в render()

`render()` выполняет строго один порядок:

```
normalize()
  → interpolateNormalizedImage()   (нужно для interpolateImage())
  → interpolateRawImage()          (нужно для getRawBuf())
  → interpolateImage()             (кормится interp_normalized_arr_, пишет image_buffer_)
```

Изменение порядка или вызов `render()` до `readFromFile()` оставляет буфер
в согласованном с прошлым кадра (или нулевом) состоянии — фронтенд
это не видит, но документация это подчёркивает.

## 11. Буферы в куче, ThermalImage на стеке

RGB-буфер (~2.36 МБ) и оба интерполированных массива (1024×768×4 байта)
хранятся в `std::vector` — поэтому объект `ThermalImage` безопасно держать
на стеке (`main_back.cpp`: `ThermalImage ti{"path"}`). Это важное условие API.

## Резюме

| # | Сложность | Решение |
|---|-----------|---------|
| 1 | Один raw-кадр видят разные слои | virtual inheritance + static Interpolation |
| 2 | Атомарность загрузки | tmp buffer → copy; badbit-only check |
| 3 | Bilinear края | clamp sy/sx; y1 = min(y0+1, H-1) |
| 4 | Compile-time палитры | constexpr + static_assert |
| 5 | Два представления нормализованного кадра | float[24][32] vs vector<float> |
| 6 | Zero-copy буфер | перезапись на месте, стабильный указатель |
| 7 | Консольный рендер | инверсия + удвоение glyph + ostream& |
| 8 | Баг normalize() | сброс min/max перед циклом |
| 9 | Пустой/инвертированный range | вся матрица = 0.0 |
| 10 | Strict ordering | normalize → 2× interpolate → colorize |
| 11 | Размер буфера | std::vector в куче, ThermalImage на стеке |
