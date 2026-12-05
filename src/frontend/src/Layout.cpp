#include "Layout.hpp"

#include "AppState.hpp"
#include "ImageView.hpp"
#include "MainWindow.hpp"
#include "consts.hpp"

#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Menu_Bar.H>

#include <algorithm>
#include <cmath>

void layoutWindow() {
    if (!app.window) return;

    // возвращение актуальной ширины и высоты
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
    if (app.image_view) app.image_view->resize(view_x, view_y, view_w, view_h);

    // свдиг кнопки "Применить"
    if (app.apply_button) {
        int button_y = height - Consts::APPLY_BOTTOM;
        const int minimum_y = Consts::MENU_H + Consts::APPLY_MIN_Y;
        if (button_y < minimum_y) button_y = minimum_y;
        app.apply_button->resize(Consts::APPLY_X, button_y, Consts::APPLY_W, Consts::APPLY_H);
    }
}
