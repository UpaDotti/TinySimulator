#pragma once
#include <cmath>
#include "math/vector3.h"
#include "math/vector4.h"
#include "math/matrix4.h"
#include "math/quaternion.h"

// 許容誤差の中で等しいか確かめる
inline bool is_nearly_equal(float actual, float expected)
{
    const float tolerance = 1e-5f;
    return std::fabs(actual - expected) <= tolerance;
}

inline bool is_nearly_equal(const Vector3 &actual, const Vector3 &expected)
{
    return is_nearly_equal(actual.x, expected.x) && is_nearly_equal(actual.y, expected.y) && is_nearly_equal(actual.z, expected.z);
}

inline bool is_nearly_equal(const Vector4 &actual, const Vector4 &expected)
{
    return is_nearly_equal(actual.x, expected.x) && is_nearly_equal(actual.y, expected.y) && is_nearly_equal(actual.z, expected.z) && is_nearly_equal(actual.w, expected.w);
}

inline bool is_nearly_equal(const Quaternion &actual, const Quaternion &expected)
{
    return is_nearly_equal(actual.x, expected.x) && is_nearly_equal(actual.y, expected.y) && is_nearly_equal(actual.z, expected.z) && is_nearly_equal(actual.w, expected.w);
}

inline bool is_nearly_equal(const Matrix4 &actual, const Matrix4 &expected)
{
    for (int row = 0; row < 4; row++)
    {
        for (int column = 0; column < 4; column++)
        {
            if (!is_nearly_equal(actual.elements[row][column], expected.elements[row][column]))
            {
                return false;
            }
        }
    }
    return true;
}