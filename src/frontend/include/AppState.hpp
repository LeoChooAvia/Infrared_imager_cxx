#pragma once

#include <memory>

#include "ThermalImage.hpp"

class MainWindow;
class ImageView;
class Fl_Menu_Bar;
class Fl_Box;
class Fl_Input;
class Fl_Choice;
class Fl_Check_Button;
class Fl_Output;
class Fl_Button;
class Fl_Value_Slider;

// общее состояние программы: все виджеты и текущее изображение в одном месте,
// чтобы к ним можно было добраться из любого колбэка без передачи параметров
struct AppState {
    std::unique_ptr<LeoChoo::ThermalImage> image;

    float data_min = 0.0f;
    float data_max = 0.0f;

    MainWindow* window = nullptr;
    Fl_Menu_Bar* menu_bar = nullptr;
    Fl_Box* canvas_background = nullptr;
    // виджет экрана
    ImageView* image_view = nullptr;
    Fl_Input* min_input = nullptr;
    Fl_Input* max_input = nullptr;
    Fl_Choice* interpolation = nullptr;
    Fl_Choice* palette = nullptr;
    Fl_Value_Slider* contrast_slider = nullptr;
    Fl_Check_Button* markers = nullptr;
    Fl_Output* temp_output = nullptr;
    Fl_Button* apply_button = nullptr;
};

// единственный глобальный экземпляр состояния
extern AppState app;
// extern, чтобы колбэки из разных .cpp обращались к одному и тому же объекту
// (объявление без инициализации)
