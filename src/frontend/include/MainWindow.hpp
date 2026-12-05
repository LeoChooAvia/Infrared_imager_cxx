#pragma once

#include <FL/Fl_Window.H>

// главное окно, которое пересчитывает раскладку при изменении размера
class MainWindow : public Fl_Window {
public:
    MainWindow(int w, int h, const char* title);

    void resize(int x, int y, int w, int h) override;
};
