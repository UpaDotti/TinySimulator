#include <vector>
#include "render/depth_buffer.h"

// 全画素を 1.0（いちばん奥）で作る
DepthBuffer::DepthBuffer(int width, int height)
{
    width_ = width;
    height_ = height;
    depths_ = std::vector<float>(width * height, 1.0f);
}

// 範囲外の座標は何もしない
void DepthBuffer::set_depth(int x, int y, float depth)
{
    if (contains(x, y))
    {
        int index = y * width_ + x;
        depths_[index] = depth;
    }
}

// 範囲外の座標は 1.0 を返す
float DepthBuffer::get_depth(int x, int y) const
{
    if (contains(x, y))
    {
        int index = y * width_ + x;
        return depths_[index];
    }
    else
    {
        return 1.0f;
    }
}

// 座標が深度バッファの中にあるか
bool DepthBuffer::contains(int x, int y) const
{
    bool is_inside_x = 0 <= x && x < width_;
    bool is_inside_y = 0 <= y && y < height_;
    return is_inside_x && is_inside_y;
}
