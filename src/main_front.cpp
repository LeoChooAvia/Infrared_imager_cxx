#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/fl_ask.H>

// создание даилогового окна "вопрос + 3 кнопки выбора"
bool confirm_quit() {
    return fl_choice("Выйти из программы?", "Отмена", "Выйти", nullptr) == 1;
}

void cb_open(Fl_Widget*, void*) {
    Fl_Native_File_Chooser choice;
    choice.title("Открыть CSV");
    choice.type(Fl_Native_File_Chooser::BROWSE_FILE); // выбрать один файл
    
    //!choice.filter("CSV files\t*.csv"); //?видны только .csv
    if (!choice.show()) {
        fl_message("Выбран файл:\n%s", choice.filename());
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
}

void cb_about(Fl_Widget*, void*) {
    fl_message("Тепловизор 1.0\n\nВизуализация матрицы температур 32x24.\nFLTK-версия.");
}

int main() {
    Fl_Window window(840, 440, "Termal Imadger 1.0");

    Fl_Menu_Bar menu_bar(0, 0, 840, 25);
    menu_bar.add("Файл/Открыть", FL_CTRL + 'o', cb_open);  // "/" - уровень вложенности
    menu_bar.add("Файл/", 0, nullptr, nullptr, FL_MENU_DIVIDER);
    menu_bar.add("Файл/Выйти", FL_CTRL + 'q', cb_quit);
    menu_bar.add("Вид/Полный экран", FL_F + 11, cb_fullscreen, &window);
    menu_bar.add("Справка/О программе", 0, cb_about);

    //! window.callback(cb_window_close); // вопрос при выходе
    window.end();
    window.show();

    return Fl::run();
}
