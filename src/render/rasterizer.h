#pragma once
#include "math/vector3.h"
#include "render/depth_buffer.h"
#include "render/image.h"

// 点 p が辺 a→b のどちら側にあるか
float edge_function(const Vector3 &a, const Vector3 &b, const Vector3 &p);

// 点 p が三角形 abc の中にあるか
bool is_inside_triangle(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &p);

// 三角形 abc の中の画素を color で塗る
void fill_triangle(Image &image, const Vector3 &a, const Vector3 &b, const Vector3 &c, Color color);

// 三角形 abc の3頂点の z から、点 p の z を求める
float interpolate_depth(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &p);

// 三角形 abc の中で、覚えている深度より手前の画素だけを color で塗る
void fill_triangle(Image &image, DepthBuffer &depth_buffer, const Vector3 &a, const Vector3 &b, const Vector3 &c, Color color);
