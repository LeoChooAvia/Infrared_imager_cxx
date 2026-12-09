#include "Callbacks.hpp"

#include "AppState.hpp"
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
#include <FL/Fl_Value_Slider.H>
#include <FL/Fl_Window.H>
#include <FL/fl_ask.H>

#include <cmath>
#include <exception>
#include <memory>
#include <string>

namespace { // анонимное пространство имён

// создание даилогового окна "вопрос + 3 кнопки выбора"
bool confirmQuit() {
    return fl_choice("Выйти из программы?", "Отмена", "Выйти", nullptr)
           == Consts::CONFIRM_QUIT_BUTTON; // справа налево
}

void updateContrast() {
    if (!app.contrast_slider) return;

    if (app.image && app.palette &&
        app.palette->value() == Consts::PALETTE_HIGH_CONTRAST_INDEX) {
            app.contrast_slider->activate();
            return;
    }
    app.contrast_slider->deactivate();
}

} // namespace

// имена колбэков в snake_case (стиле fltk)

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
            auto image = std::make_unique<LeoChoo::ThermalImage>(filename);

            // запись в image
            image->setInterpolationMethod(methodFromIndex(app.interpolation->value()));
            image->setPalette(paletteFromIndex(app.palette->value()),
                            static_cast<float>(app.contrast_slider->value()));
            image->render();

            app.image = std::move(image); // замещаем прошлый image
            app.data_min = app.image->getMinTemperature();
            app.data_max = app.image->getMaxTemperature();

            app.image_view->setBuffer(app.image->getImageBuf());

            app.min_input->value(formatTemperature(app.data_min).c_str());
            app.max_input->value(formatTemperature(app.data_max).c_str());

            app.min_input->activate();
            app.max_input->activate();
            app.apply_button->activate();
            updateContrast();

            app.temp_output->value("");
            app.image_view->redraw();
        } catch (const std::exception& error) {
            fl_alert("Не удалось открыть файл:\n%s", error.what());
        }
    }
}

void cb_save(Fl_Widget*, void*) {
    if (!app.image) {
        fl_message("Сначала откройте файл.");
        return;
    }

    Fl_Native_File_Chooser choice;
    choice.title("Сохранить изображение как BMP");
    choice.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
    choice.options(Fl_Native_File_Chooser::SAVEAS_CONFIRM |
                   Fl_Native_File_Chooser::USE_FILTER_EXT);
    choice.filter("BMP image\t*.bmp");
    choice.preset_file("thermal_image.bmp");

    switch(choice.show()) {
        case 1:
            return;
        case -1: {
            const char* error = choice.errmsg();
            if (!error || !*error) {
                error = "Неизвестная ошибка.";
            }
            fl_alert("Не удалось открыть диалог сохранения:\n%s", error);
            return;
        }
    }

    const char* filename = choice.filename();
    if (!filename || !*filename) return;

    if (!app.image->saveToFile(filename)) {
        fl_alert("Не удалось сохранить изображение:\n%s", filename);
        return;
    }
    fl_message("Изображение сохранено:\n%s", filename);
}

void cb_quit(Fl_Widget*, void*) {
    if (confirmQuit() && Fl::first_window()) { //указатель на первое видимое окно программы
        Fl::first_window()->hide(); // скрываем окно
    }
}

//! вопрос "выйти из программы?" при выходе
/*void cb_window_close(Fl_Widget* w, void*) {
    if (confirmQuit()) {
        w->hide();
    }
}*/

// разворачивание на весь экран
void cb_fullscreen(Fl_Widget*, void* data) {
    Fl_Window* win = static_cast<Fl_Window*>(data);
    win->fullscreen();
    layoutWindow();
}

void cb_about(Fl_Widget*, void*) {
    fl_message("Тепловизор 1.0\n\nВизуализация матрицы температур %dx%d.\nFLTK-версия.",
               Consts::GRID_W, Consts::GRID_H);
}

void cb_palette_changed(Fl_Widget*, void*) {
    updateContrast();
}

void cb_contrast_slider(Fl_Widget*, void*) {
    if (!app.image || !app.image_view || !app.contrast_slider || !app.palette ||
        app.palette->value() != Consts::PALETTE_HIGH_CONTRAST_INDEX) {
            return;
    }

    const float min_value = app.image->getMinTemperature();
    const float max_value = app.image->getMaxTemperature();
    app.image->setPalette(LeoChoo::PaletteType::HIGH_CONTRAST,
                          static_cast<float>(app.contrast_slider->value()));
    app.image->render(min_value, max_value);

    app.image_view->setBuffer(app.image->getImageBuf());
    app.image_view->redraw();
}

// кнопка "Применить"
void cb_apply(Fl_Widget*, void*) {
    if (!app.image) return;

    float min_value = app.data_min;
    float max_value = app.data_max;

    const char* min_text = app.min_input->value();
    const char* max_text = app.max_input->value();

    if (min_text) { // не nullptr
        try {
            min_value = std::stof(min_text);
        }
        catch (const std::exception&) {
            fl_alert("Минимальная температура задана неверно.");
            return;
        }
        if (!std::isfinite(min_value)) { // штатное поведение для stof, но не для нас
            fl_alert("Минимальная температура задана неверно (должна быть конечной).");
            return;
        }
    }

    if (max_text) {
        try {
            max_value = std::stof(max_text);
        }
        catch (const std::exception&) {
            fl_alert("Максимальная температура задана неверно.");
            return;
        }
        if (!std::isfinite(max_value)) {
            fl_alert("Максимальная температура задана неверно (должна быть конечной).");
            return;
        }
    }

    if (max_value <= min_value) {
        fl_alert("Максимальная температура должна быть больше минимальной.");
        return;
    }

    app.image->setInterpolationMethod(methodFromIndex(app.interpolation->value()));
    app.image->setPalette(paletteFromIndex(app.palette->value()),
                          static_cast<float>(app.contrast_slider->value()));
    app.image->render(min_value, max_value);

    app.image_view->setBuffer(app.image->getImageBuf());
    app.temp_output->value("");
    app.image_view->redraw();
}
