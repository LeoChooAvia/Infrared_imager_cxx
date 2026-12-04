#include "ImageView.hpp"

#include "AppState.hpp"
#include "consts.hpp"

#include <FL/Fl_RGB_Image.H>
#include <FL/fl_draw.H>

ImageView::ImageView(int x, int y, int w, int h, AppState* state)
    : Fl_Widget(x, y, w, h), state_(state) {
    box(FL_NO_BOX);
}

void ImageView::draw() {
    fl_push_clip(x(), y(), w(), h());
    fl_color(FL_WHITE);
    fl_rectf(x(), y(), w(), h());

    if (state_ && state_->image && w() > 0 && h() > 0) {
        Fl_RGB_Image image(
            state_->image->getImageBuf(),
            static_cast<int>(LeoChoo::INTERPOLATION_WIDTH),
            static_cast<int>(LeoChoo::INTERPOLATION_HEIGHT),
            static_cast<int>(LeoChoo::IMAGE_CHANNELS));
        image.scale(w(), h(), 1, 1);
        image.draw(x(), y());
    }

    fl_color(fl_rgb_color(Consts::BORDER_R, Consts::BORDER_G, Consts::BORDER_B));
    fl_rect(x() + Consts::BORDER_OFFSET, y() + Consts::BORDER_OFFSET,
            w() - 2 * Consts::BORDER_OFFSET, h() - 2 * Consts::BORDER_OFFSET);
    fl_pop_clip();
}
