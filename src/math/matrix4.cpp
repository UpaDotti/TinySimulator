#include "math/matrix4.h"

// 単位行列
Matrix4 identity()
{
    Matrix4 result = {};

    result.elements[0][0] = 1.0f;
    result.elements[1][1] = 1.0f;
    result.elements[2][2] = 1.0f;
    result.elements[3][3] = 1.0f;

    return result;
}

// 行列乗算
Vector4 multiply(const Matrix4 &matrix, const Vector4 &vector)
{
    Vector4 result = {};

    result.x = matrix.elements[0][0] * vector.x + matrix.elements[0][1] * vector.y + matrix.elements[0][2] * vector.z + matrix.elements[0][3] * vector.w;
    result.y = matrix.elements[1][0] * vector.x + matrix.elements[1][1] * vector.y + matrix.elements[1][2] * vector.z + matrix.elements[1][3] * vector.w;
    result.z = matrix.elements[2][0] * vector.x + matrix.elements[2][1] * vector.y + matrix.elements[2][2] * vector.z + matrix.elements[2][3] * vector.w;
    result.w = matrix.elements[3][0] * vector.x + matrix.elements[3][1] * vector.y + matrix.elements[3][2] * vector.z + matrix.elements[3][3] * vector.w;

    return result;
}

Matrix4 multiply(const Matrix4 &left, const Matrix4 &right)
{
    Matrix4 result = {};

    for (int row = 0; row < 4; row++)
    {
        for (int column = 0; column < 4; column++)
        {
            for (int index = 0; index < 4; index++)
            {
                result.elements[row][column] += left.elements[row][index] * right.elements[index][column];
            }
        }
    }

    return result;
}

// 平行移動
Matrix4 translation(const Vector3 &offset)
{
    Matrix4 result = identity();

    result.elements[0][3] = offset.x;
    result.elements[1][3] = offset.y;
    result.elements[2][3] = offset.z;

    return result;
}

// 拡大縮小
Matrix4 scaling(const Vector3 &factor)
{
    Matrix4 result = identity();

    result.elements[0][0] = factor.x;
    result.elements[1][1] = factor.y;
    result.elements[2][2] = factor.z;

    return result;
}