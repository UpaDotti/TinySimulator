#pragma once
#include "math/vector3.h"
#include "math/matrix4.h"

// NDCの点を、画面の画素の位置に変える
Vector3 ndc_to_screen(const Vector3 &ndc, int width, int height);

// ワールドの点を、カメラから見た座標（ビュー空間）に変える
Vector3 world_to_view(const Vector3 &world_point, const Matrix4 &view);

// カメラから見た座標の点を、投影の行列で画面の画素の位置に変える（z は 0 より大きいこと）
Vector3 view_to_screen(const Vector3 &view_point, const Matrix4 &projection, int width, int height);

// ワールドの点を、カメラと投影の行列で画面の画素の位置に変える
Vector3 project_to_screen(const Vector3 &world_point, const Matrix4 &view, const Matrix4 &projection, int width, int height);