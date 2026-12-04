#include "Callbacks.hpp"

#include "AppState.hpp"
#include "FrontThermalImage.hpp"
#include "ImageView.hpp"
#include "Layout.hpp"
#include "Parsers.hpp"
#include "consts.hpp"

#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/Fl_Output.H>
#include <FL/Fl_Window.H>
#include <FL/fl_ask.H>

#include <cstdio>
#include <exception>
#include <memory>

namespace { // анонимное пространство имён 

// создание даилогового окна "вопрос + 3 кнопки выбора"
bool confirm_quit() {
    return fl_choice("Выйти из программы?", "Отмена", "Выйти", nullptr)
           == Consts::CONFIRM_QUIT_BUTTON; // справа налево
}

} // namespace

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
