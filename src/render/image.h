#pragma once
#include <cstdint>
#include <vector>

// 1画素の色（0〜255）
struct Color
{
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
};

// 幅×高さの画素を持つ画像
class Image
{
public:
    // 全画素を黒で作る
    Image(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    // 範囲外の座標は何もしない
    void set_pixel(int x, int y, Color color);

    // 範囲外の座標は黒を返す
    Color get_pixel(int x, int y) const;

private:
    // 座標が画像の中にあるか
    bool contains(int x, int y) const;

    int width_;
    int height_;

    // 左上から行ごとに並べる
    std::vector<Color> pixels_;
};