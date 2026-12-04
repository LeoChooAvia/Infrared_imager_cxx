#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/fl_ask.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Output.H>
#include <FL/Fl_Widget.H>
#include <FL/fl_draw.H>

#include <FL/Fl_RGB_Image.H>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <memory>

#include "ThermalImage.hpp"
#include "consts.hpp"

const char* const interpolation_names[] = {
    "BOX", "LINEAR", "BILINEAR", "CUBIC", "BICUBIC",
    "LANCZOS", "ANTIALIAS", "NEAREST", "HAMMING"
};

class ImageView;
class MainWindow;

class FrontThermalImage : public LeoChoo::ThermalImage {
public:
    using LeoChoo::ThermalImage::ThermalImage;

    void render_range(float min_value, float max_value) {
        normalize(min_value, max_value);
        interpolateNormalizedImage();
        interpolateRawImage();
        interpolateImage();
    }
};

// структура с общим состоянием программы
// вместо передачи данных в каждый callback
// всё лежит в одном объекте app, до которого можно добраться из любой функции.
struct AppState {
    std::unique_ptr<FrontThermalImage> image;
    float data_min = 0.0f;
    float data_max = 0.0f;

    MainWindow* window = nullptr;
    Fl_Menu_Bar* menu_bar = nullptr;
    Fl_Box* canvas_background = nullptr;
    ImageView* image_view = nullptr;
    Fl_Input* min_input = nullptr;
    Fl_Input* max_input = nullptr;
    Fl_Choice* interpolation = nullptr;
    Fl_Choice* palette = nullptr;
    Fl_Check_Button* markers = nullptr;
    Fl_Output* temp_output = nullptr;
    Fl_Button* apply_button = nullptr;
};

AppState app;

void layout_window();

class MainWindow : public Fl_Window {
public:
    MainWindow(int w, int h, const char* title) : Fl_Window(w, h, title) {}

    void resize(int x, int y, int w, int h) override {
        Fl_Window::resize(x, y, w, h);
        layout_window();
    }
};

bool parse_float(const char* text, float& out) {
    if (!text || !*text) return false;

    char* end = nullptr;
    const float value = std::strtof(text, &end);
    if (end == text) return false;

    while (end && *end && std::isspace(static_cast<unsigned char>(*end))) ++end;
    if (!end || *end != '\0' || !std::isfinite(value)) return false;

    out = value;
    return true;
}

LeoChoo::InterpolationMethods method_from_index(int index) {
    switch (index) {
        case Consts::INTERP_LINEAR_INDEX:     // LINEAR
        case Consts::INTERP_BILINEAR_INDEX:   // BILINEAR
        case Consts::INTERP_ANTIALIAS_INDEX:  // ANTIALIAS
            return LeoChoo::InterpolationMethods::BILINEAR;
        default:
            return LeoChoo::InterpolationMethods::NEAREST;
    }
}

LeoChoo::PaletteType palette_from_index(int index) {
    return index == Consts::PALETTE_IRON_INDEX ? LeoChoo::PaletteType::IRON
                                               : LeoChoo::PaletteType::BLACK_AND_WHITE;
}

class ImageView : public Fl_Widget {
public:
    ImageView(int x, int y, int w, int h, AppState* state)
        : Fl_Widget(x, y, w, h), state_(state) {
        box(FL_NO_BOX);
    }

    void draw() override {
        fl_push_clip(x(), y(), w(), h());
        fl_color(FL_WHITE);
        fl_rectf(x(), y(), w(), h());

        if (state_ && state_->image && w() > 0 && h() > 0) {
            Fl_RGB_Image image(
                state_->image->getImageBuf(),
                static_cast<int>(LeoChoo::INTERPOLATION_WIDTH),
                static_cast<int>(LeoChoo::INTERPOLATION_HEIGHT),
                static_cast<int>(LeoChoo::IMAGE_CHANNELS));
            image.scale(w(), h(), 1, 1);
            image.draw(x(), y());
        }

        fl_color(fl_rgb_color(Consts::BORDER_R, Consts::BORDER_G, Consts::BORDER_B));
        fl_rect(x() + Consts::BORDER_OFFSET, y() + Consts::BORDER_OFFSET,
                w() - 2 * Consts::BORDER_OFFSET, h() - 2 * Consts::BORDER_OFFSET);
        fl_pop_clip();
    }

private:
    AppState* state_;
};

// создание даилогового окна "вопрос + 3 кнопки выбора"
bool confirm_quit() {
    return fl_choice("Выйти из программы?", "Отмена", "Выйти", nullptr)
           == Consts::CONFIRM_QUIT_BUTTON; // справа налево
}

void cb_open(Fl_Widget*, void*) {
    Fl_Native_File_Chooser choice; // чекнуть содержание обёртки
    choice.title("Открыть CSV");
    choice.type(Fl_Native_File_Chooser::BROWSE_FILE); // выбрать один файл
    
    //!choice.filter("CSV files\t*.csv"); //?видны только .csv
    if (!choice.show()) {
        const char* filename = choice.filename();
        if (!filename) return;

        fl_message("Выбран файл:\n%s", filename);

        try {
            auto image = std::make_unique<FrontThermalImage>(filename);
            image->setInterpolationMethod(
                method_from_index(app.interpolation->value()));
            image->setPalette(palette_from_index(app.palette->value()));
            image->render();

            app.image = std::move(image);
            app.data_min = app.image->getMinTemperature();
            app.data_max = app.image->getMaxTemperature();

            char buffer[64];
            std::snprintf(buffer, sizeof(buffer), "%.2f", app.data_min);
            app.min_input->value(buffer);
            std::snprintf(buffer, sizeof(buffer), "%.2f", app.data_max);
            app.max_input->value(buffer);

            app.min_input->activate();
            app.max_input->activate();
            app.apply_button->activate();

            app.temp_output->value("None");
            app.image_view->redraw();
        } catch (const std::exception& error) {
            fl_alert("Не удалось открыть файл:\n%s", error.what());
        }
    }
}

void cb_quit(Fl_Widget*, void*) {
    if (confirm_quit() && Fl::first_window()) { //указатель на первое видимое окно программы
        Fl::first_window()->hide(); // скрываем окно
    }
}

//! вопрос "выйти из программы?" при выходе
/*void cb_window_close(Fl_Widget* w, void*) {
    if (confirm_quit()) {
        w->hide();
    }
}*/

// почему-то не работает, хз
// разворачивание на весь экран
void cb_fullscreen(Fl_Widget*, void* data) {
    Fl_Window* win = static_cast<Fl_Window*>(data);
    win->fullscreen();
    layout_window();
}

void cb_about(Fl_Widget*, void*) {
    fl_message("Тепловизор 1.0\n\nВизуализация матрицы температур %dx%d.\nFLTK-версия.",
               Consts::GRID_W, Consts::GRID_H);
}

void cb_apply(Fl_Widget*, void*) {
    if (!app.image) return;

    float min_value = app.data_min;
    float max_value = app.data_max;

    const char* min_text = app.min_input->value();
    const char* max_text = app.max_input->value();

    if (min_text && *min_text) {
        if (!parse_float(min_text, min_value)) {
            fl_alert("Минимальная температура задана неверно.");
            return;
        }
    }

    if (max_text && *max_text) {
        if (!parse_float(max_text, max_value)) {
            fl_alert("Максимальная температура задана неверно.");
            return;
        }
    }

    if (max_value <= min_value) {
        fl_alert("Максимальная температура должна быть больше минимальной.");
        return;
    }

    app.image->setInterpolationMethod(
        method_from_index(app.interpolation->value()));
    app.image->setPalette(palette_from_index(app.palette->value()));
    app.image->render_range(min_value, max_value);

    app.temp_output->value("None");
    app.image_view->redraw();
}

Fl_Box* make_label(int x, int y, int w, int h, const char* text) {
    Fl_Box* box = new Fl_Box(x, y, w, h, text);
    box->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    box->labelsize(Consts::LABEL_SIZE);
    return box;
}

void layout_window() {
    if (!app.window) return;

    const int width = app.window->w();
    const int height = app.window->h();
    if (width <= 0 || height <= 0) return;

    if (app.menu_bar) app.menu_bar->resize(0, 0, width, Consts::MENU_H);

    const int available_w = std::max(1, width - Consts::LEFT_W);
    const int available_h = std::max(1, height - Consts::MENU_H);

    if (app.canvas_background)
        app.canvas_background->resize(Consts::LEFT_W, Consts::MENU_H, available_w, available_h);

    const double scale =
        std::min(available_w / static_cast<double>(Consts::GRID_W),
                 available_h / static_cast<double>(Consts::GRID_H));
    int view_w = std::max(1, static_cast<int>(std::lround(Consts::GRID_W * scale)));
    int view_h = std::max(1, static_cast<int>(std::lround(Consts::GRID_H * scale)));
    view_w = std::min(view_w, available_w);
    view_h = std::min(view_h, available_h);

    const int view_x = Consts::LEFT_W + (available_w - view_w) / 2;
    const int view_y = Consts::MENU_H + (available_h - view_h) / 2;
    if (app.image_view)
        app.image_view->resize(view_x, view_y, view_w, view_h);

    if (app.apply_button) {
        int button_y = height - Consts::APPLY_BOTTOM;
        const int minimum_y = Consts::MENU_H + Consts::APPLY_MIN_Y;
        if (button_y < minimum_y) button_y = minimum_y;
        app.apply_button->resize(Consts::APPLY_X, button_y, Consts::APPLY_W, Consts::APPLY_H);
    }
}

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
