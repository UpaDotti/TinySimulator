#include "math/vector3.h"
#include "../test_utils.h"

int main()
{
    Vector3 a = {1, 2, 3};
    Vector3 b = {4, 5, 6};
    Vector3 c = {3, 4, 0};
    Vector3 zero = {0, 0, 0};

    // 計算
    Vector3 add_result = add(a, b);
    Vector3 subtract_result = subtract(a, b);
    Vector3 scale_result = scale(a, 2.0f);
    float dot_result = dot(a, b);
    Vector3 cross_result = cross(a, b);
    float length_result = length(c);
    Vector3 normalize_result = normalize(c);
    Vector3 normalize_zero_result = normalize(zero);
    Vector3 operator_minus_result = a - b;

    // 期待値
    Vector3 add_expected = {5, 7, 9};
    Vector3 subtract_expected = {-3, -3, -3};
    Vector3 scale_expected = {2, 4, 6};
    float dot_expected = 32.0f;
    Vector3 cross_expected = {-3, 6, -3};
    float length_expected = 5.0f;
    Vector3 normalize_expected = {0.6f, 0.8f, 0.0f};
    Vector3 normalize_zero_expected = {0.0f, 0.0f, 0.0f};
    // 手計算: (1, 2, 3) - (4, 5, 6)
    Vector3 operator_minus_expected = {-3, -3, -3};

    // チェック
    if (!is_nearly_equal(add_result, add_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(subtract_result, subtract_expected))
    {
        return 2;
    }
    else if (!is_nearly_equal(scale_result, scale_expected))
    {
        return 3;
    }
    else if (!is_nearly_equal(dot_result, dot_expected))
    {
        return 4;
    }
    else if (!is_nearly_equal(cross_result, cross_expected))
    {
        return 5;
    }
    else if (!is_nearly_equal(length_result, length_expected))
    {
        return 6;
    }
    else if (!is_nearly_equal(normalize_result, normalize_expected))
    {
        return 7;
    }
    else if (!is_nearly_equal(normalize_zero_result, normalize_zero_expected))
    {
        return 8;
    }
    else if (!is_nearly_equal(operator_minus_result, operator_minus_expected))
    {
        return 9;
    }
    else
    {
        return 0;
    }
}
