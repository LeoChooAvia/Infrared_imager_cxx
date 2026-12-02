#include <FL/Fl.H>
#include <FL/Fl_Window.H>

int main() {
    Fl_Window window(840, 440, "Termal Imadger 1.0");

    window.end();
    window.show();

    return Fl::run();
}
