#include <cmath>
#include "math/quaternion.h"

// 軸と角度（ラジアン）から作る
Quaternion axis_angle(const Vector3 &axis, float angle)
{
    float half_angle = angle / 2;
    float half_sin = std::sin(half_angle);

    float x = axis.x * half_sin;
    float y = axis.y * half_sin;
    float z = axis.z * half_sin;
    float w = std::cos(half_angle);

    return Quaternion{x, y, z, w};
}

// クォータニオンの積
Quaternion multiply(const Quaternion &left, const Quaternion &right)
{
    float x = left.w * right.x + left.x * right.w + left.y * right.z - left.z * right.y;
    float y = left.w * right.y + left.y * right.w + left.z * right.x - left.x * right.z;
    float z = left.w * right.z + left.z * right.w + left.x * right.y - left.y * right.x;
    float w = left.w * right.w - left.x * right.x - left.y * right.y - left.z * right.z;

    return Quaternion{x, y, z, w};
}

// 逆向きの回転
Quaternion conjugate(const Quaternion &rotation)
{
    return Quaternion{-rotation.x, -rotation.y, -rotation.z, rotation.w};
}

// ベクトルを回す
Vector3 rotate(const Quaternion &rotation, const Vector3 &vector)
{
    Quaternion vector_quaternion = Quaternion{vector.x, vector.y, vector.z, 0};
    Quaternion inverse_rotation = conjugate(rotation);

    Quaternion half_result = multiply(rotation, vector_quaternion);
    Quaternion rotated_quaternion = multiply(half_result, inverse_rotation);
    return Vector3{rotated_quaternion.x, rotated_quaternion.y, rotated_quaternion.z};
}

// 回転の行列へ変換
Matrix4 to_matrix(const Quaternion &rotation)
{
    Matrix4 result = identity();

    // x軸
    Vector3 x_axis = rotate(rotation, Vector3{1, 0, 0});
    result.elements[0][0] = x_axis.x;
    result.elements[1][0] = x_axis.y;
    result.elements[2][0] = x_axis.z;

    // y軸
    Vector3 y_axis = rotate(rotation, Vector3{0, 1, 0});
    result.elements[0][1] = y_axis.x;
    result.elements[1][1] = y_axis.y;
    result.elements[2][1] = y_axis.z;

    // z軸
    Vector3 z_axis = rotate(rotation, Vector3{0, 0, 1});
    result.elements[0][2] = z_axis.x;
    result.elements[1][2] = z_axis.y;
    result.elements[2][2] = z_axis.z;

    return result;
}