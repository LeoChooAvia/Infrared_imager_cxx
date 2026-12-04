#include "MainWindow.hpp"

#include "Layout.hpp"

MainWindow::MainWindow(int w, int h, const char* title) : Fl_Window(w, h, title) {}

void MainWindow::resize(int x, int y, int w, int h) {
    Fl_Window::resize(x, y, w, h);
    layout_window();
}
