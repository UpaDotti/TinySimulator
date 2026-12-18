#pragma once
#include "math/vector3.h"
#include "math/matrix4.h"

// カメラのビュー行列を作る
Matrix4 look_at(const Vector3 &eye, const Vector3 &target, const Vector3 &up);

// 透視投影の行列を作る
Matrix4 perspective(float fov, float aspect, float near, float far);