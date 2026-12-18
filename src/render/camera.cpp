#include <cmath>
#include "render/camera.h"
#include "math/vector3.h"
#include "math/matrix4.h"

// カメラのビュー行列を作る
Matrix4 look_at(const Vector3 &eye, const Vector3 &target, const Vector3 &up)
{
    // カメラの軸を作る
    Vector3 forward = normalize(target - eye);
    Vector3 right = normalize(cross(up, forward));
    Vector3 newUp = cross(forward, right);

    // 点をカメラから見た座標に変える行列を作る
    Matrix4 result = identity();
    result.elements[0][0] = right.x;
    result.elements[0][1] = right.y;
    result.elements[0][2] = right.z;
    result.elements[0][3] = -dot(right, eye);
    result.elements[1][0] = newUp.x;
    result.elements[1][1] = newUp.y;
    result.elements[1][2] = newUp.z;
    result.elements[1][3] = -dot(newUp, eye);
    result.elements[2][0] = forward.x;
    result.elements[2][1] = forward.y;
    result.elements[2][2] = forward.z;
    result.elements[2][3] = -dot(forward, eye);

    return result;
}

// 透視投影の行列を作る
Matrix4 perspective(float fov, float aspect, float near, float far)
{
    Matrix4 result = {};

    // 視野の上の端を 1 にする倍率を求める
    float f = 1.0f / std::tan(fov / 2.0f);

    // x と y を画面に合わせて拡大・縮小する
    result.elements[0][0] = f / aspect;
    result.elements[1][1] = f;

    // z を、near で -1、far で 1 になるようにそろえる
    result.elements[2][2] = (far + near) / (far - near);
    result.elements[2][3] = -2.0f * far * near / (far - near);

    // z を w に入れる（あとで w で割るため）
    result.elements[3][2] = 1.0f;

    return result;
}