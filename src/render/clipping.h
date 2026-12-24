#pragma once
#include <vector>
#include "math/vector3.h"

// ビュー空間（カメラから見た座標）の三角形
struct ViewTriangle
{
    Vector3 a;
    Vector3 b;
    Vector3 c;
};

// 辺 a→b が near 面（z = near）と交わる点を求める（a と b は near 面をはさんでいること）
Vector3 intersect_near(const Vector3 &a, const Vector3 &b, float near);

// ビュー空間の三角形 abc を near 面で切り、奥に残った部分を三角形0〜2個で返す
std::vector<ViewTriangle> clip_triangle_near(const Vector3 &a, const Vector3 &b, const Vector3 &c, float near);
