#include "math/matrix4.h"
#include "math/vector3.h"
#include "math/vector4.h"
#include "../test_utils.h"

int main()
{
    // 計算
    Vector4 multiply_result = multiply(identity(), Vector4{1, 2, 3, 1});
    Vector4 translation_result = multiply(translation(Vector3{5, 0, 0}), Vector4{1, 2, 3, 1});
    Vector4 translation_direction_result = multiply(translation(Vector3{5, 0, 0}), Vector4{1, 2, 3, 0});
    Vector4 scaling_result = multiply(scaling(Vector3{2, 3, 4}), Vector4{1, 2, 3, 1});

    // 期待値
    Vector4 multiply_expected = {1, 2, 3, 1};
    Vector4 translation_expected = {6, 2, 3, 1};
    Vector4 translation_direction_expected = {1, 2, 3, 0};
    Vector4 scaling_expected = {2, 6, 12, 1};

    // チェック
    if (!is_nearly_equal(multiply_result, multiply_expected))
    {
        return 1;
    }
    if (!is_nearly_equal(translation_result, translation_expected))
    {
        return 2;
    }
    if (!is_nearly_equal(translation_direction_result, translation_direction_expected))
    {
        return 3;
    }
    if (!is_nearly_equal(scaling_result, scaling_expected))
    {
        return 4;
    }
    else
    {
        return 0;
    }
}