#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Output.H>

#include "AppState.hpp"
#include "Callbacks.hpp"
#include "ImageView.hpp"
#include "Layout.hpp"
#include "MainWindow.hpp"
#include "consts.hpp"

AppState app;

namespace {

const char* const interpolation_names[] = {
    "BOX", "LINEAR", "BILINEAR", "CUBIC", "BICUBIC",
    "LANCZOS", "ANTIALIAS", "NEAREST", "HAMMING"
};

Fl_Box* make_label(int x, int y, int w, int h, const char* text) {
    Fl_Box* box = new Fl_Box(x, y, w, h, text);
    box->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    box->labelsize(Consts::LABEL_SIZE);
    return box;
}

} // namespace

int main() {
    app.window = new MainWindow(Consts::WINDOW_W, Consts::WINDOW_H, "Termal Imadger 1.0");
    app.window->size_range(Consts::MIN_WINDOW_W, Consts::MIN_WINDOW_H);

    app.menu_bar = new Fl_Menu_Bar(0, 0, Consts::WINDOW_W, Consts::MENU_H);
    app.menu_bar->add("Файл/Открыть", FL_CTRL + 'o', cb_open);  // "/" - уровень вложенности
    app.menu_bar->add("Файл/", 0, nullptr, nullptr, FL_MENU_DIVIDER);
    app.menu_bar->add("Файл/Выйти", FL_CTRL + 'q', cb_quit);
    app.menu_bar->add("Вид/Полный экран", FL_F + 11, cb_fullscreen, app.window);
    app.menu_bar->add("Справка/О программе", 0, cb_about);

    const int top = Consts::MENU_H;

    make_label(Consts::TEMP_LABEL_X, top + Consts::TEMP_MIN_Y,
               Consts::TEMP_LABEL_W, Consts::LABEL_H,
               "Минимальная температура:");
    make_label(Consts::TEMP_LABEL_X, top + Consts::TEMP_MAX_Y,
               Consts::TEMP_LABEL_W, Consts::LABEL_H,
               "Максимальная температура:");

    app.min_input = new Fl_Input(Consts::TEMP_INPUT_X, top + Consts::TEMP_MIN_Y,
                                 Consts::TEMP_INPUT_W, Consts::TEMP_INPUT_H);
    app.max_input = new Fl_Input(Consts::TEMP_INPUT_X, top + Consts::TEMP_MAX_Y,
                                 Consts::TEMP_INPUT_W, Consts::TEMP_INPUT_H);
    app.min_input->textsize(Consts::TEXT_SIZE);
    app.max_input->textsize(Consts::TEXT_SIZE);
    app.min_input->deactivate();
    app.max_input->deactivate();

    make_label(Consts::INTERP_LABEL_X, top + Consts::INTERP_LABEL_Y,
               Consts::INTERP_LABEL_W, Consts::INTERP_LABEL_H,
               "Алгоритм интерполяции:");
    app.interpolation = new Fl_Choice(Consts::CHOICE_X, top + Consts::INTERP_CHOICE_Y,
                                      Consts::CHOICE_W, Consts::CHOICE_H);
    for (const char* name : interpolation_names)
        app.interpolation->add(name);
    app.interpolation->value(0);
    app.interpolation->textsize(Consts::TEXT_SIZE);

    make_label(Consts::PALETTE_LABEL_X, top + Consts::PALETTE_LABEL_Y,
               Consts::PALETTE_LABEL_W, Consts::PALETTE_LABEL_H,
               "Цветовая палитра:");
    app.palette = new Fl_Choice(Consts::CHOICE_X, top + Consts::PALETTE_CHOICE_Y,
                                Consts::CHOICE_W, Consts::CHOICE_H);
    app.palette->add("Iron");
    app.palette->add("black and white");
    app.palette->value(0);
    app.palette->textsize(Consts::TEXT_SIZE);

    app.markers = new Fl_Check_Button(
        Consts::MARKERS_X, top + Consts::MARKERS_Y, Consts::MARKERS_W, Consts::MARKERS_H,
        "Маркеры максимальной и\nминимальной температуры");
    app.markers->labelsize(Consts::LABEL_SIZE);
    app.markers->value(1);

    make_label(Consts::HINT_X, top + Consts::HINT_Y, Consts::HINT_W, Consts::HINT_H,
               "Температура в указанной точке:\n"
               "(клик правой кнопкой мыши и применить)\n"
               "(*работает только в методе BOX)");

    app.temp_output = new Fl_Output(Consts::PAD, top + Consts::TEMP_OUTPUT_Y,
                                    Consts::TEMP_OUTPUT_W, Consts::TEMP_OUTPUT_H);
    app.temp_output->value("None");
    app.temp_output->textsize(Consts::OUTPUT_TEXT_SIZE);
    app.temp_output->textcolor(FL_BLACK);
    app.temp_output->color(FL_WHITE);
    app.temp_output->align(FL_ALIGN_CENTER);

    app.canvas_background = new Fl_Box(Consts::LEFT_W, top, Consts::CANVAS_W, Consts::CANVAS_H);
    app.canvas_background->box(FL_FLAT_BOX);
    app.canvas_background->color(FL_WHITE);

    app.image_view = new ImageView(Consts::LEFT_W, top, Consts::CANVAS_W, Consts::CANVAS_H, &app);

    app.apply_button = new Fl_Button(Consts::APPLY_X, Consts::APPLY_Y,
                                     Consts::APPLY_W, Consts::APPLY_H, "Применить");
    app.apply_button->labelsize(Consts::TEXT_SIZE);
    app.apply_button->deactivate();
    app.apply_button->callback(cb_apply);

    //! window.callback(cb_window_close); // вопрос при выходе
    app.window->resizable(nullptr);
    app.window->end();
    layout_window();
    app.window->show();

    return Fl::run();
}
