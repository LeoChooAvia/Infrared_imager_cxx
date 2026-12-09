#pragma once

#include <FL/Fl_Widget.H>

#include <cstdint>

// виджет, который рисует переданный RGB-буфер и рамку вокруг него
class ImageView : public Fl_Widget {
public:
    ImageView(int x, int y, int w, int h);

    void setBuffer(const uint8_t* buffer); //вот тут лежит картинка, запомни адрес

    int handle(int event) override;

    void draw() override;

private:
    const uint8_t* buffer_ = nullptr;  // текущий RGB-буфер (им владеет ThermalImage)
};
