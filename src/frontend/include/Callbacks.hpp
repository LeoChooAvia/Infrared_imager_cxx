#pragma once

class Fl_Widget;

// имена колбэков в snake_case специально (т.к так принято в стиле fltk)
void cb_open(Fl_Widget*, void*);               // загрузка csv и его показ
void cb_save(Fl_Widget*, void*);               // сохранение изображения в BMP
void cb_quit(Fl_Widget*, void*);               // файл->выйти
void cb_fullscreen(Fl_Widget*, void*);         //вид->полный экран
void cb_about(Fl_Widget*, void*);              // справка->о программе
void cb_apply(Fl_Widget*, void*);              // "Применить"
void cb_palette_changed(Fl_Widget*, void*);    // обновляет доступность ползунка
void cb_contrast_slider(Fl_Widget*, void*);    // применение порога контраста в режиме реального времени
void cb_point_temperature(Fl_Widget*, void*);  // температура по правому клику
void cb_markers_changed(Fl_Widget*, void*);    // немедленное переключение контуров min/max
