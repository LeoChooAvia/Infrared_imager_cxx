#include "ImageView.hpp"

#include <FL/Fl.H>
#include <FL/Fl_RGB_Image.H>
#include <FL/fl_draw.H>

#include <algorithm>

#include "InterpolationBase.hpp"
#include "consts.hpp"

ImageView::ImageView(int x, int y, int w, int h) : Fl_Widget(x, y, w, h) {
    box(FL_NO_BOX);
}

void ImageView::setBuffer(const uint8_t* buffer) {
    buffer_ = buffer;
}

float ImageView::temperatureAtCell(const float* temperatures, int cell_x, int cell_y) const {
    const int image_x = cell_x * static_cast<int>(LeoChoo::INTERPOLATION_K);
    const int image_y = cell_y * static_cast<int>(LeoChoo::INTERPOLATION_K);
    return temperatures[image_y * static_cast<int>(LeoChoo::INTERPOLATION_WIDTH) + image_x];
}

void ImageView::setExtremaPositionsFromNearestBuffer(const float* temperatures) {
    if (!temperatures) {
        min_cell_x_ = min_cell_y_ = max_cell_x_ = max_cell_y_ = -1;
        return;
    }

    const float first_value = temperatureAtCell(temperatures, 0, 0);
    float min_value = first_value;
    float max_value = first_value;
    min_cell_x_ = min_cell_y_ = max_cell_x_ = max_cell_y_ = 0;

    for (int y = 0; y < static_cast<int>(LeoChoo::RAW_HEIGHT); ++y) {
        for (int x = 0; x < static_cast<int>(LeoChoo::RAW_WIDTH); ++x) {
            const float value = temperatureAtCell(temperatures, x, y);
            if (value < min_value) {
                min_value = value;
                min_cell_x_ = x;
                min_cell_y_ = y;
            }
            if (value > max_value) {
                max_value = value;
                max_cell_x_ = x;
                max_cell_y_ = y;
            }
        }
    }
}

void ImageView::setMarkersVisible(bool visible) {
    markers_visible_ = visible;
}

void ImageView::drawCellContour(int cell_x, int cell_y, Fl_Color color) {
    const int scale = static_cast<int>(LeoChoo::INTERPOLATION_K);
    const int image_width = static_cast<int>(LeoChoo::INTERPOLATION_WIDTH);
    const int image_height = static_cast<int>(LeoChoo::INTERPOLATION_HEIGHT);

    const int left = x() + cell_x * scale * w() / image_width;
    const int top = y() + cell_y * scale * h() / image_height;
    const int right = x() + (cell_x + 1) * scale * w() / image_width;
    const int bottom = y() + (cell_y + 1) * scale * h() / image_height;

    fl_color(color);
    fl_rect(left, top, std::max(1, right - left), std::max(1, bottom - top));
}

int ImageView::handle(int event) {
    if (event == FL_PUSH && Fl::event_button() == FL_RIGHT_MOUSE) {
        if (buffer_) do_callback();
        return 1;
    }

    return Fl_Widget::handle(event);
}

void ImageView::draw() {
    fl_push_clip(x(), y(), w(), h());  // задавание области отсечения
    fl_color(FL_WHITE);
    fl_rectf(x(), y(), w(), h());

    if (buffer_ && w() > 0 && h() > 0) {
        Fl_RGB_Image image(  // изображение поверх буфера
            buffer_, static_cast<int>(LeoChoo::INTERPOLATION_WIDTH), static_cast<int>(LeoChoo::INTERPOLATION_HEIGHT),
            static_cast<int>(LeoChoo::IMAGE_CHANNELS));
        image.scale(w(), h(), 1, 1);
        image.draw(x(), y());
    }

    if (markers_visible_ && min_cell_x_ >= 0 && min_cell_y_ >= 0 && max_cell_x_ >= 0 && max_cell_y_ >= 0 && w() > 0
        && h() > 0) {
        if (min_cell_x_ == max_cell_x_ && min_cell_y_ == max_cell_y_) {
            drawCellContour(min_cell_x_, min_cell_y_, fl_rgb_color(255, 0, 255));
        } else {
            drawCellContour(min_cell_x_, min_cell_y_, FL_BLUE);
            drawCellContour(max_cell_x_, max_cell_y_, FL_RED);
        }
    }

    // делает цвет активным и преобразует rgb компоненты в fl_color
    fl_color(fl_rgb_color(Consts::BORDER_R, Consts::BORDER_G, Consts::BORDER_B));
    fl_rect(x() + Consts::BORDER_OFFSET, y() + Consts::BORDER_OFFSET, w() - 2 * Consts::BORDER_OFFSET,
            h() - 2 * Consts::BORDER_OFFSET);  // рамка
    fl_pop_clip();                             // возвращение области отсечения к прежней
}
