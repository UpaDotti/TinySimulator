#include <cstdint>
#include <vector>
#include "render/image.h"

// 全画素を黒で作る
Image::Image(int width, int height)
{
    width_ = width;
    height_ = height;
    pixels_ = std::vector<Color>(width * height);
}

// 範囲外の座標は何もしない
void Image::set_pixel(int x, int y, Color color)
{
    if (contains(x, y))
    {
        int index = y * width_ + x;
        pixels_[index] = color;
    }
}

// 範囲外の座標は黒を返す
Color Image::get_pixel(int x, int y) const
{
    if (contains(x, y))
    {
        int index = y * width_ + x;
        return pixels_[index];
    }
    else
    {
        return Color{};
    }
}

// 座標が画像の中にあるか
bool Image::contains(int x, int y) const
{
    bool is_inside_x = 0 <= x && x < width_;
    bool is_inside_y = 0 <= y && y < height_;
    return is_inside_x && is_inside_y;
}