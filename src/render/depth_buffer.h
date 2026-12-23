#pragma once
#include <vector>

// 画素ごとに奥行き（深度）を覚える。小さいほど手前
class DepthBuffer
{
public:
    // 全画素を 1.0（いちばん奥）で作る
    DepthBuffer(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    // 範囲外の座標は何もしない
    void set_depth(int x, int y, float depth);

    // 範囲外の座標は 1.0 を返す
    float get_depth(int x, int y) const;

private:
    // 座標が深度バッファの中にあるか
    bool contains(int x, int y) const;

    int width_;
    int height_;

    // 左上から行ごとに並べる
    std::vector<float> depths_;
};
