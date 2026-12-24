#include "render/camera.h"
#include "render/projection.h"
#include "math/math_utils.h"
#include "../test_utils.h"

int main()
{
    const int width = 200;
    const int height = 200;

    // NDC → 画面: 左上の角、右下の角、まん中
    Vector3 top_left_result = ndc_to_screen({-1, 1, 0}, width, height);
    Vector3 bottom_right_result = ndc_to_screen({1, -1, 0}, width, height);
    Vector3 center_result = ndc_to_screen({0, 0, 0}, width, height);

    // ワールド → 画面: z = -5 から原点を見るカメラ、視野 90°、near 1、far 10
    Matrix4 view = look_at({0, 0, -5}, {0, 0, 0}, {0, 1, 0});
    Matrix4 projection = perspective(PI / 2.0f, 1.0f, 1.0f, 10.0f);
    Vector3 origin_result = project_to_screen({0, 0, 0}, view, projection, width, height);
    Vector3 corner_result = project_to_screen({1, 1, 0}, view, projection, width, height);

    // 2つに分けた変換: ワールド → ビュー、ビュー → 画面
    Vector3 view_result = world_to_view({1, 1, 0}, view);
    Vector3 screen_result = view_to_screen({1, 1, 5}, projection, width, height);

    // 期待値
    // 手計算: x = (-1 + 1) / 2 * 200 = 0、y = (1 - 1) / 2 * 200 = 0
    Vector3 top_left_expected = {0, 0, 0};
    // 手計算: x = (1 + 1) / 2 * 200 = 200、y = (1 - (-1)) / 2 * 200 = 200
    Vector3 bottom_right_expected = {200, 200, 0};
    // 手計算: x = (0 + 1) / 2 * 200 = 100、y = (1 - 0) / 2 * 200 = 100
    Vector3 center_expected = {100, 100, 0};
    // 手計算: カメラから見て (0, 0, 5)
    //         クリップ z = (10 + 1) / (10 - 1) * 5 - 2 * 10 * 1 / (10 - 1) = 35/9、w = 5
    //         NDC = (0, 0, 7/9) → 画面 (100, 100)
    Vector3 origin_expected = {100, 100, 7.0f / 9.0f};
    // 手計算: カメラから見て (1, 1, 5)、視野 90° なので倍率 f = 1
    //         クリップ = (1, 1, 35/9, 5) → NDC = (0.2, 0.2, 7/9)
    //         画面 x = (0.2 + 1) / 2 * 200 = 120、y = (1 - 0.2) / 2 * 200 = 80
    Vector3 corner_expected = {120, 80, 7.0f / 9.0f};

    // 手計算: カメラは z = -5 にあり、回っていない → (1, 1, 0 - (-5)) = (1, 1, 5)
    Vector3 view_expected = {1, 1, 5};
    // 手計算: corner_expected の途中（カメラから見て (1, 1, 5)）から始めるので、同じ答えになる
    Vector3 screen_expected = {120, 80, 7.0f / 9.0f};

    // チェック
    if (!is_nearly_equal(top_left_result, top_left_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(bottom_right_result, bottom_right_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(center_result, center_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(origin_result, origin_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(corner_result, corner_expected))
    {
        return 1;
    }
    // ここからは、失敗した場所が分かるように戻り値を分ける
    else if (!is_nearly_equal(view_result, view_expected))
    {
        return 2;
    }
    else if (!is_nearly_equal(screen_result, screen_expected))
    {
        return 3;
    }

    return 0;
}
