#include "math/quaternion.h"
#include "math/vector3.h"
#include "math/vector4.h"
#include "math/matrix4.h"
#include "math/math_utils.h"
#include "../test_utils.h"

int main()
{
    // 計算
    Quaternion axis_angle_result = axis_angle(Vector3{0, 1, 0}, PI / 2.0f);
    Quaternion y90 = axis_angle(Vector3{0, 1, 0}, PI / 2.0f);
    Quaternion x90 = axis_angle(Vector3{1, 0, 0}, PI / 2.0f);
    Quaternion multiply_y_result = multiply(y90, y90);
    Quaternion multiply_x_result = multiply(x90, x90);
    Vector3 rotate_right_result = rotate(y90, Vector3{1, 0, 0});
    Vector3 rotate_axis_result = rotate(y90, Vector3{0, 1, 0});
    Vector4 to_matrix_forward_result = multiply(to_matrix(y90), Vector4{0, 0, 1, 0});
    Vector4 to_matrix_vector_result = multiply(to_matrix(y90), Vector4{1, 2, 3, 0});
    Vector3 rotate_vector_result = rotate(y90, Vector3{1, 2, 3});

    // 期待値（手計算）
    Quaternion axis_angle_expected = {0, 0.7071068f, 0, 0.7071068f};
    Quaternion multiply_y_expected = {0, 1, 0, 0};
    Quaternion multiply_x_expected = {1, 0, 0, 0};
    Vector3 rotate_right_expected = {0, 0, -1};
    Vector3 rotate_axis_expected = {0, 1, 0};
    Vector4 to_matrix_forward_expected = {1, 0, 0, 0};
    // 1×(0,0,-1) + 2×(0,1,0) + 3×(1,0,0)
    Vector4 to_matrix_vector_expected = {3, 2, -1, 0};

    // チェック
    if (!is_nearly_equal(axis_angle_result, axis_angle_expected))
    {
        return 1;
    }
    if (!is_nearly_equal(multiply_y_result, multiply_y_expected))
    {
        return 2;
    }
    if (!is_nearly_equal(multiply_x_result, multiply_x_expected))
    {
        return 3;
    }
    if (!is_nearly_equal(rotate_right_result, rotate_right_expected))
    {
        return 4;
    }
    if (!is_nearly_equal(rotate_axis_result, rotate_axis_expected))
    {
        return 5;
    }
    if (!is_nearly_equal(to_matrix_forward_result, to_matrix_forward_expected))
    {
        return 6;
    }
    if (!is_nearly_equal(to_matrix_vector_result, to_matrix_vector_expected))
    {
        return 7;
    }
    // 行列で回した結果と rotate の結果が一致するか
    Vector4 rotate_vector_as_vector4 = {rotate_vector_result.x, rotate_vector_result.y, rotate_vector_result.z, 0};
    if (!is_nearly_equal(to_matrix_vector_result, rotate_vector_as_vector4))
    {
        return 8;
    }
    else
    {
        return 0;
    }
}
