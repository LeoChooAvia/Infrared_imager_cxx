#pragma once

class Fl_Widget;

// имена колбэков в snake_case намеренно (так принято в стиле fltk)
void cb_open(Fl_Widget*, void*);
void cb_quit(Fl_Widget*, void*);
void cb_fullscreen(Fl_Widget*, void*);
void cb_about(Fl_Widget*, void*);
void cb_apply(Fl_Widget*, void*);
