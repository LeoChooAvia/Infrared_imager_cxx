#pragma once

#include "ImageBase.hpp"

#include <array>
#include <string>

namespace Consts
{
    // --- Сетка изображения ---
    inline constexpr int GRID_W = static_cast<int>(LeoChoo::RAW_WIDTH);  // ширина сетки
    inline constexpr int GRID_H = static_cast<int>(LeoChoo::RAW_HEIGHT); // высота сетки

    // --- Окно ---
    inline constexpr int WINDOW_W = 840;      // начальная ширина окна
    inline constexpr int WINDOW_H = 440;      // начальная высота окна
    inline constexpr int MIN_WINDOW_W = 620;  // минимальная ширина окна
    inline constexpr int MIN_WINDOW_H = 440;  // минимальная высота окна

    // --- Панели ---
    inline constexpr int MENU_H = 25;         // высота меню
    inline constexpr int LEFT_W = 255;        // ширина левой панели
    inline constexpr int CANVAS_W = WINDOW_W - LEFT_W;  // ширина области картинки
    inline constexpr int CANVAS_H = WINDOW_H - MENU_H;  // высота области картинки

    // --- Общие отступы и шрифты ---
    inline constexpr int PAD = 5;                 // стандартный отступ
    inline constexpr int LABEL_H = 25;            // высота подписи
    inline constexpr int LABEL_SIZE = 11;         // мелкий шрифт подписи
    inline constexpr int TEXT_SIZE = 12;          // обычный шрифт виджетов
    inline constexpr int OUTPUT_TEXT_SIZE = 20;   // крупный шрифт вывода

    // --- Поля температур ---
    inline constexpr int TEMP_LABEL_X = 5;     // x подписи температуры
    inline constexpr int TEMP_LABEL_W = 160;   // ширина подписи температуры
    inline constexpr int TEMP_MIN_Y = 5;       // y подписи минимума
    inline constexpr int TEMP_MAX_Y = 30;      // y подписи максимума
    inline constexpr int TEMP_INPUT_X = 170;   // x поля ввода
    inline constexpr int TEMP_INPUT_W = 80;    // ширина поля ввода
    inline constexpr int TEMP_INPUT_H = 24;    // высота поля ввода

    // --- Интерполяция ---
    inline constexpr int INTERP_LABEL_X = 45;    // x подписи интерполяции
    inline constexpr int INTERP_LABEL_Y = 55;    // y подписи интерполяции
    inline constexpr int INTERP_LABEL_W = 200;   // ширина подписи
    inline constexpr int INTERP_LABEL_H = 22;    // высота подписи
    inline constexpr int INTERP_CHOICE_Y = 80;   // y списка интерполяции

    // --- Палитра ---
    inline constexpr int PALETTE_LABEL_X = 65;    // x подписи палитры
    inline constexpr int PALETTE_LABEL_Y = 105;   // y подписи палитры
    inline constexpr int PALETTE_LABEL_W = 180;   // ширина подписи
    inline constexpr int PALETTE_LABEL_H = 22;    // высота подписи
    inline constexpr int PALETTE_CHOICE_Y = 130;  // y списка палитры

    // --- Списки выбора ---
    inline constexpr int CHOICE_X = 5;    // x списков выбора
    inline constexpr int CHOICE_W = 245;  // ширина списков выбора
    inline constexpr int CHOICE_H = 25;   // высота списков выбора

    // --- Маркеры ---
    inline constexpr int MARKERS_X = 30;   // x флажка маркеров
    inline constexpr int MARKERS_Y = 155;  // y флажка маркеров
    inline constexpr int MARKERS_W = 215;  // ширина флажка маркеров
    inline constexpr int MARKERS_H = 45;   // высота флажка маркеров

    // --- Подсказка и вывод температуры ---
    inline constexpr int HINT_X = 5;             // x подсказки
    inline constexpr int HINT_Y = 195;           // y подсказки
    inline constexpr int HINT_W = 245;           // ширина подсказки
    inline constexpr int HINT_H = 55;            // высота подсказки
    inline constexpr int TEMP_OUTPUT_Y = 255;    // y поля вывода температуры
    inline constexpr int TEMP_OUTPUT_W = 245;    // ширина поля вывода
    inline constexpr int TEMP_OUTPUT_H = 50;     // высота поля вывода

    // --- Кнопка "Применить" ---
    inline constexpr int APPLY_X = 5;        // x кнопки
    inline constexpr int APPLY_Y = 400;      // y кнопки по умолчанию
    inline constexpr int APPLY_W = 245;      // ширина кнопки
    inline constexpr int APPLY_H = 25;       // высота кнопки
    inline constexpr int APPLY_BOTTOM = 40;  // отступ кнопки от низа
    inline constexpr int APPLY_MIN_Y = 375;  // минимальный y кнопки от меню

    // --- Отрисовка картинки ---
    inline constexpr int BORDER_OFFSET = 1;  // отступ рамки
    inline constexpr int BORDER_R = 0x80;    // красный канал рамки
    inline constexpr int BORDER_G = 0xCB;    // зелёный канал рамки
    inline constexpr int BORDER_B = 0xC4;    // синий канал рамки

    // --- Индексы выбора ---
    inline constexpr int INTERP_LINEAR_INDEX = 1;     // LINEAR в списке
    inline constexpr int INTERP_BILINEAR_INDEX = 2;   // BILINEAR в списке
    inline constexpr int INTERP_ANTIALIAS_INDEX = 6;  // ANTIALIAS в списке
    inline constexpr int PALETTE_IRON_INDEX = 0;      // Iron в списке
    inline constexpr int CONFIRM_QUIT_BUTTON = 1;     // кнопка "Выйти"

    // --- Названия алгоритмов интерполяции ---
    inline const std::array<std::string, 9> INTERPOLATION_NAMES = {
        "BOX", "LINEAR", "BILINEAR", "CUBIC", "BICUBIC",
        "LANCZOS", "ANTIALIAS", "NEAREST", "HAMMING"
    };

    // --- Названия цветовых палитр ---
    inline const std::array<std::string, 2> PALETTE_NAMES = {
        "IRON", "BLACK AND WHITE"
    };
} // namespace Consts
