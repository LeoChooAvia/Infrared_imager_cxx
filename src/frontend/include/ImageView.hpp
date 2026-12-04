#pragma once

#include <FL/Fl_Widget.H>

struct AppState;

// Виджет, который рисует текущее изображение и рамку вокруг него.
class ImageView : public Fl_Widget {
public:
    ImageView(int x, int y, int w, int h, AppState* state);

    void draw() override;

private:
    AppState* state_;
};
