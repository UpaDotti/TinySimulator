#include "render/camera.h"
#include "math/matrix4.h"
#include "math/vector3.h"
#include "math/vector4.h"
#include "math/math_utils.h"
#include "../test_utils.h"

int main()
{
    // 計算
    // 正面: (0, 0, -5) から原点を見る
    Matrix4 front_view = look_at(Vector3{0, 0, -5}, Vector3{0, 0, 0}, Vector3{0, 1, 0});
    Vector4 front_result = multiply(front_view, Vector4{0, 0, 0, 1});

    // 横向き: 原点から +X を見る
    Matrix4 side_view = look_at(Vector3{0, 0, 0}, Vector3{1, 0, 0}, Vector3{0, 1, 0});
    Vector4 side_result = multiply(side_view, Vector4{3, 0, -2, 1});

    // 透視投影: 視野 90 度、正方形、near 1、far 3
    Matrix4 projection = perspective(PI / 2.0f, 1.0f, 1.0f, 3.0f);
    Vector4 near_result = multiply(projection, Vector4{0, 0, 1, 1});
    Vector4 far_result = multiply(projection, Vector4{0, 0, 3, 1});
    Vector4 corner_result = multiply(projection, Vector4{1, 1, 1, 1});

    // Unity と比べる: (1, 2, -3) から原点を見る
    Matrix4 unity_view = look_at(Vector3{1, 2, -3}, Vector3{0, 0, 0}, Vector3{0, 1, 0});
    // Unity と比べる: 視野 60 度（π/3）、16:9、near 0.3、far 100
    Matrix4 unity_projection = perspective(PI / 3.0f, 16.0f / 9.0f, 0.3f, 100.0f);

    // 期待値
    // 手計算: 原点はカメラの前に 5
    Vector4 front_expected = {0, 0, 5, 1};
    // 手計算: forward = (1, 0, 0), right = (0, 0, -1), newUp = (0, 1, 0)
    //         右 = dot(right, p) = 2, 上 = 0, 前 = dot(forward, p) = 3
    Vector4 side_expected = {2, 0, 3, 1};
    // 手計算: f = 1, A = (3+1)/(3-1) = 2, B = -2*3*1/(3-1) = -3
    //         near の点: z = 2*1 - 3 = -1, w = 1
    Vector4 near_expected = {0, 0, -1, 1};
    //         far の点: z = 2*3 - 3 = 3, w = 3（あとで割ると 1）
    Vector4 far_expected = {0, 0, 3, 3};
    //         視野の角: x = 1*1 = 1, y = 1, z = -1, w = 1
    Vector4 corner_expected = {1, 1, -1, 1};
    // Unity 6000.3.9f1: Matrix4x4.LookAt((1, 2, -3), (0, 0, 0), up).inverse
    Matrix4 unity_view_expected = {{
        {0.948683f, 0.000000f, 0.316228f, 0.000000f},
        {-0.169031f, 0.845154f, 0.507093f, 0.000000f},
        {-0.267261f, -0.534523f, 0.801784f, 3.741657f},
        {0.000000f, 0.000000f, 0.000000f, 1.000000f},
    }};
    // Unity 6000.3.9f1: Matrix4x4.Perspective(60, 16/9, 0.3, 100) の3列目の符号を反転したもの
    //                   （Unity は奥が -z、こちらは奥が +z のため）
    Matrix4 unity_projection_expected = {{
        {0.974279f, 0.000000f, 0.000000f, 0.000000f},
        {0.000000f, 1.732051f, 0.000000f, 0.000000f},
        {0.000000f, 0.000000f, 1.006018f, -0.601805f},
        {0.000000f, 0.000000f, 1.000000f, 0.000000f},
    }};

    // チェック
    if (!is_nearly_equal(front_result, front_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(side_result, side_expected))
    {
        return 2;
    }
    else if (!is_nearly_equal(near_result, near_expected))
    {
        return 3;
    }
    else if (!is_nearly_equal(far_result, far_expected))
    {
        return 4;
    }
    else if (!is_nearly_equal(corner_result, corner_expected))
    {
        return 5;
    }
    else if (!is_nearly_equal(unity_view, unity_view_expected))
    {
        return 6;
    }
    else if (!is_nearly_equal(unity_projection, unity_projection_expected))
    {
        return 7;
    }
    else
    {
        return 0;
    }
}
