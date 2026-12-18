#pragma once
#include "math/vector3.h"
#include "math/matrix4.h"

// クォータニオン
struct Quaternion
{
    float x;
    float y;
    float z;
    float w;
};

// 軸と角度（ラジアン）から作る
Quaternion axis_angle(const Vector3 &axis, float angle);

// クォータニオンの積
Quaternion multiply(const Quaternion &left, const Quaternion &right);

// 逆向きの回転
Quaternion conjugate(const Quaternion &rotation);

// ベクトルを回す
Vector3 rotate(const Quaternion &rotation, const Vector3 &vector);

// 回転の行列へ変換
Matrix4 to_matrix(const Quaternion &rotation);