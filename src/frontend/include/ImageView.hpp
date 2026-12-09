#pragma once

#include <FL/Fl_Widget.H>

#include <cstdint>

// виджет, который рисует переданный RGB-буфер и рамку вокруг него
class ImageView : public Fl_Widget {
public:
    ImageView(int x, int y, int w, int h);

    void setBuffer(const uint8_t* buffer);  // вот тут лежит картинка, запомни адрес
    void setExtremaPositionsFromNearestBuffer(const float* temperatures);
    void setMarkersVisible(bool visible);

    int handle(int event) override;

    void draw() override;

private:
    void drawCellContour(int cell_x, int cell_y, Fl_Color color);
    float temperatureAtCell(const float* temperatures, int cell_x, int cell_y) const;

    const uint8_t* buffer_ = nullptr;  // текущий RGB-буфер (им владеет ThermalImage)
    int min_cell_x_ = -1;
    int min_cell_y_ = -1;
    int max_cell_x_ = -1;
    int max_cell_y_ = -1;
    bool markers_visible_ = false;  // управление видимостью
};
