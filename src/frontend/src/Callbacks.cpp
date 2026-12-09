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

#include <cstddef>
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

void updateMarkerVisibility() {
    if (!app.image_view) return;

    const bool visible = app.image && app.markers && app.markers->value() &&
                         app.image->getInterpolationMethod() == LeoChoo::InterpolationMethods::NEAREST;
    app.image_view->setMarkersVisible(visible);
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
            // конструктор уже выполнил начальную отрисовку методом ближайшего соседа
            app.image_view->setExtremaPositionsFromNearestBuffer(image->getRawBuf());

            // запись в image
            image->setInterpolationMethod(methodFromIndex(app.interpolation->value()));
            image->setPalette(paletteFromIndex(app.palette->value()),
                            static_cast<float>(app.contrast_slider->value()));
            image->render();

            app.image = std::move(image); // замещаем прошлый image
            app.data_min = app.image->getMinTemperature();
            app.data_max = app.image->getMaxTemperature();

            app.image_view->setBuffer(app.image->getImageBuf());
            updateMarkerVisibility();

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

void cb_point_temperature(Fl_Widget* widget, void*) {
    if (!app.image || !app.temp_output || !widget) return;

    auto* view = static_cast<ImageView*>(widget); // тк нужно обращаться к размерам и положению нашего виджета
    if (view->w() <= 0 || view->h() <= 0) return;

    // координаты мыши в координатах окна
    const int local_x = Fl::event_x() - view->x();
    const int local_y = Fl::event_y() - view->y();
    if (local_x < 0 || local_x >= view->w() || local_y < 0 || local_y >= view->h()) return;

    // координаты правой и нижней граней рамки
    const int right_border = view->w() - 1 - Consts::BORDER_OFFSET;
    const int bottom_border = view->h() - 1 - Consts::BORDER_OFFSET;
    if (local_x == Consts::BORDER_OFFSET || local_x == right_border ||
        local_y == Consts::BORDER_OFFSET || local_y == bottom_border) {
        return;
    }

    if (app.image->getInterpolationMethod() != LeoChoo::InterpolationMethods::NEAREST) {
        fl_alert("Измерение температуры доступно только в режиме BOX/NEAREST.");
        return;
    }

    // перевод координат виджета в координату пикселя
    const std::size_t image_x = static_cast<std::size_t>(local_x) * LeoChoo::INTERPOLATION_WIDTH /
                                static_cast<std::size_t>(view->w());
    const std::size_t image_y = static_cast<std::size_t>(local_y) * LeoChoo::INTERPOLATION_HEIGHT /
                                static_cast<std::size_t>(view->h());
    const float* temperatures = app.image->getRawBuf();
    if (!temperatures) return;

    const float temperature = temperatures[image_y * LeoChoo::INTERPOLATION_WIDTH + image_x];
    app.temp_output->value(formatTemperature(temperature).c_str());
}

void cb_markers_changed(Fl_Widget*, void*) {
    updateMarkerVisibility();
    if (app.image_view) app.image_view->redraw();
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
    updateMarkerVisibility();

    app.image_view->setBuffer(app.image->getImageBuf());
    app.temp_output->value("");
    app.image_view->redraw();
}
