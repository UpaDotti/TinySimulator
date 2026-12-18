#include <cmath>
#include "math/vector3.h"

// ベクトルの合成
Vector3 add(const Vector3 &left, const Vector3 &right)
{
    return Vector3{left.x + right.x, left.y + right.y, left.z + right.z};
}

// ベクトルの差
Vector3 subtract(const Vector3 &left, const Vector3 &right)
{
    return Vector3{left.x - right.x, left.y - right.y, left.z - right.z};
}

// ベクトルの差（a-b）
Vector3 operator-(const Vector3 &left, const Vector3 &right)
{
    return subtract(left, right);
}

// ベクトルのスカラー倍
Vector3 scale(const Vector3 &vector, float factor)
{
    return Vector3{vector.x * factor, vector.y * factor, vector.z * factor};
}

// ベクトルの内積
float dot(const Vector3 &left, const Vector3 &right)
{
    return left.x * right.x + left.y * right.y + left.z * right.z;
}

// ベクトルの外積
Vector3 cross(const Vector3 &left, const Vector3 &right)
{
    return Vector3{
        left.y * right.z - left.z * right.y,
        left.z * right.x - left.x * right.z,
        left.x * right.y - left.y * right.x};
}

// ベクトルの長さ
float length(const Vector3 &vector)
{
    return std::sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
}

// ベクトルの正規化
Vector3 normalize(const Vector3 &vector)
{
    float vector_length = length(vector);

    if (vector_length < 1e-6f)
    {
        return Vector3{0, 0, 0};
    }

    return Vector3{vector.x / vector_length, vector.y / vector_length, vector.z / vector_length};
}