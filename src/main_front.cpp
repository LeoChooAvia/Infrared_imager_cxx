#include <FL/Fl.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Output.H>
#include <FL/Fl_Value_Slider.H>

#include "AppState.hpp"
#include "Callbacks.hpp"
#include "ImageView.hpp"
#include "Layout.hpp"
#include "MainWindow.hpp"
#include "consts.hpp"

AppState app;

namespace {

// создаёт виджет с текстом
Fl_Box* makeLabel(int x, int y, int w, int h, const char* text) {
    Fl_Box* box = new Fl_Box(x, y, w, h, text);
    box->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    box->labelsize(Consts::LABEL_SIZE); 
    return box;
}

} // namespace

int main() {
    app.window = new MainWindow(Consts::WINDOW_W, Consts::WINDOW_H, "Termal Imager 1.0");
    app.window->size_range(Consts::MIN_WINDOW_W, Consts::MIN_WINDOW_H);
    // fltk привяжет детей автоматически

    // создание меню
    app.menu_bar = new Fl_Menu_Bar(0, 0, Consts::WINDOW_W, Consts::MENU_H);
    app.menu_bar->add("Файл/Открыть", FL_CTRL + 'o', cb_open);  // "/" - уровень вложенности
    app.menu_bar->add("Файл/Сохранить как...", FL_CTRL + 's', cb_save);
    app.menu_bar->add("Файл/", 0, nullptr, nullptr, FL_MENU_DIVIDER);
    app.menu_bar->add("Файл/Выйти", FL_CTRL + 'q', cb_quit);
    app.menu_bar->add("Вид/Полный экран", FL_F + 11, cb_fullscreen, app.window);
    app.menu_bar->add("Справка/О программе", 0, cb_about);

    const int top = Consts::MENU_H;  // верх левой панели (под меню)

    // создание подписей минимальной и максимальной температуры
    makeLabel(Consts::TEMP_LABEL_X, top + Consts::TEMP_MIN_Y,
              Consts::TEMP_LABEL_W, Consts::LABEL_H,
              "Минимальная температура:");
    makeLabel(Consts::TEMP_LABEL_X, top + Consts::TEMP_MAX_Y,
              Consts::TEMP_LABEL_W, Consts::LABEL_H,
              "Максимальная температура:");

    // создание полей ввода минимальной и максимальной температуры
    app.min_input = new Fl_Input(Consts::TEMP_INPUT_X, top + Consts::TEMP_MIN_Y,
                                 Consts::TEMP_INPUT_W, Consts::TEMP_INPUT_H);
    app.max_input = new Fl_Input(Consts::TEMP_INPUT_X, top + Consts::TEMP_MAX_Y,
                                 Consts::TEMP_INPUT_W, Consts::TEMP_INPUT_H);
    app.min_input->textsize(Consts::TEXT_SIZE);
    app.max_input->textsize(Consts::TEXT_SIZE);
    app.min_input->deactivate(); // не активны до первого изображения
    app.max_input->deactivate();

    // создание подписи и выбора алгоритма интерполяции
    makeLabel(Consts::INTERP_LABEL_X, top + Consts::INTERP_LABEL_Y,
              Consts::INTERP_LABEL_W, Consts::INTERP_LABEL_H,
              "Алгоритм интерполяции:");
    app.interpolation = new Fl_Choice(Consts::CHOICE_X, top + Consts::INTERP_CHOICE_Y,
                                      Consts::CHOICE_W, Consts::CHOICE_H);
    for (const auto& name : Consts::INTERPOLATION_NAMES) {
        app.interpolation->add(name.c_str());
    }
    app.interpolation->value(0);
    app.interpolation->textsize(Consts::TEXT_SIZE);

    // создание подписи и выбора цветовой палитры
    makeLabel(Consts::PALETTE_LABEL_X, top + Consts::PALETTE_LABEL_Y,
              Consts::PALETTE_LABEL_W, Consts::PALETTE_LABEL_H,
              "Цветовая палитра:");
    app.palette = new Fl_Choice(Consts::CHOICE_X, top + Consts::PALETTE_CHOICE_Y,
                                Consts::CHOICE_W, Consts::CHOICE_H);
    for (const auto& name : Consts::PALETTE_NAMES) {
        app.palette->add(name.c_str());
    }
    app.palette->value(0);
    app.palette->textsize(Consts::TEXT_SIZE);
    app.palette->callback(cb_palette_changed);

    // создание чекбокса маркеров
    app.markers = new Fl_Check_Button(
        Consts::MARKERS_X, top + Consts::MARKERS_Y, Consts::MARKERS_W, Consts::MARKERS_H,
        "Маркеры максимальной и\nминимальной температуры");
    app.markers->labelsize(Consts::LABEL_SIZE);
    app.markers->value(0); // чекбокс не выбран
    app.markers->callback(cb_markers_changed);

    // создание подсказки по температуре в точке
    makeLabel(Consts::HINT_X, top + Consts::HINT_Y, Consts::HINT_W, Consts::HINT_H,
              "Температура в точке:\n"
              "Правый клик по изображению\n"
              "(только для BOX/NEAREST)");

    // создание поля вывода температуры в точке
    app.temp_output = new Fl_Output(Consts::PAD, top + Consts::TEMP_OUTPUT_Y,
                                    Consts::TEMP_OUTPUT_W, Consts::TEMP_OUTPUT_H);
    app.temp_output->value("");
    app.temp_output->textsize(Consts::OUTPUT_TEXT_SIZE);
    app.temp_output->textcolor(FL_BLACK);
    app.temp_output->color(FL_WHITE);
    app.temp_output->align(FL_ALIGN_CENTER);

    makeLabel(Consts::CONTRAST_LABEL_X, top + Consts::CONTRAST_LABEL_Y,
                Consts::CONTRAST_LABEL_W, Consts::CONTRAST_LABEL_H,
                "Порог HIGH_CONTRAST (0–1):");
    app.contrast_slider = new Fl_Value_Slider(
                Consts::CONTRAST_SLIDER_X, top + Consts::CONTRAST_SLIDER_Y,
                Consts::CONTRAST_SLIDER_W, Consts::CONTRAST_SLIDER_H);
    app.contrast_slider->type(FL_HOR_NICE_SLIDER);
    app.contrast_slider->bounds(Consts::CONTRAST_MIN, Consts::CONTRAST_MAX);
    app.contrast_slider->step(Consts::CONTRAST_STEP);
    app.contrast_slider->value(Consts::CONTRAST_DEFAULT);
    app.contrast_slider->textsize(Consts::TEXT_SIZE);
    app.contrast_slider->when(FL_WHEN_CHANGED);
    app.contrast_slider->callback(cb_contrast_slider);
    app.contrast_slider->deactivate();

    // создание фона области изображения
    app.canvas_background = new Fl_Box(Consts::LEFT_W, top, Consts::CANVAS_W, Consts::CANVAS_H);
    app.canvas_background->box(FL_FLAT_BOX); // просто залитый прямоугольник
    app.canvas_background->color(FL_WHITE);

    // создание области отображения изображения
    app.image_view = new ImageView(Consts::LEFT_W, top, Consts::CANVAS_W, Consts::CANVAS_H);
    app.image_view->callback(cb_point_temperature);

    // создание кнопки "Применить"
    app.apply_button = new Fl_Button(Consts::APPLY_X, Consts::APPLY_Y,
                                     Consts::APPLY_W, Consts::APPLY_H, "Применить");
    app.apply_button->labelsize(Consts::TEXT_SIZE);
    app.apply_button->deactivate();
    app.apply_button->callback(cb_apply);

    //! app.window->callback(cb_window_close); // вопрос при выходе
    app.window->resizable(nullptr);
    app.window->end();
    layoutWindow();
    app.window->show();

    const int result = Fl::run();

    delete app.window;  // удаляет окно и всех его детей
    app.window = nullptr;

    return result;
}
