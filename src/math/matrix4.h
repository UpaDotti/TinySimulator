#pragma once
#include "math/vector3.h"
#include "math/vector4.h"

// 4 x 4 の行列
struct Matrix4
{
    float elements[4][4];
};

// 単位行列
Matrix4 identity();

// 行列乗算
Vector4 multiply(const Matrix4 &matrix, const Vector4 &vector);
Matrix4 multiply(const Matrix4 &left, const Matrix4 &right);

// 平行移動
Matrix4 translation(const Vector3 &offset);

// 拡大縮小
Matrix4 scaling(const Vector3 &factor);