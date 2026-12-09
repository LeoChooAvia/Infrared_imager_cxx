#include "ImageView.hpp"

#include "InterpolationBase.hpp"
#include "consts.hpp"

#include <FL/Fl.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/fl_draw.H>

ImageView::ImageView(int x, int y, int w, int h) : Fl_Widget(x, y, w, h) {
    box(FL_NO_BOX);
}

void ImageView::setBuffer(const uint8_t* buffer) { buffer_ = buffer; }

int ImageView::handle(int event) {
    if (event == FL_PUSH && Fl::event_button() == FL_RIGHT_MOUSE) {
        if (buffer_) do_callback();
        return 1;
    }

    return Fl_Widget::handle(event);
}

void ImageView::draw() {
    fl_push_clip(x(), y(), w(), h()); // задавание области отсечения
    fl_color(FL_WHITE);
    fl_rectf(x(), y(), w(), h());

    if (buffer_ && w() > 0 && h() > 0) {
        Fl_RGB_Image image( // изображение поверх буфера
            buffer_,
            static_cast<int>(LeoChoo::INTERPOLATION_WIDTH),
            static_cast<int>(LeoChoo::INTERPOLATION_HEIGHT),
            static_cast<int>(LeoChoo::IMAGE_CHANNELS));
        image.scale(w(), h(), 1, 1);
        image.draw(x(), y());
    }

    // делает цвет активным и преобразует rgb компоненты в fl_color
    fl_color(fl_rgb_color(Consts::BORDER_R, Consts::BORDER_G, Consts::BORDER_B));
    fl_rect(x() + Consts::BORDER_OFFSET, y() + Consts::BORDER_OFFSET,
            w() - 2 * Consts::BORDER_OFFSET, h() - 2 * Consts::BORDER_OFFSET); // рамка
    fl_pop_clip(); // возвращение области отсечения к прежней
}
