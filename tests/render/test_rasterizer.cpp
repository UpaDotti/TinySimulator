#include "render/depth_buffer.h"
#include "render/image.h"
#include "render/rasterizer.h"
#include "../test_utils.h"

// 色が同じか確かめる（色は整数なので許容誤差なしで比べる）
bool is_same_color(Color actual, Color expected)
{
    return actual.r == expected.r && actual.g == expected.g && actual.b == expected.b;
}

// 三角形 (0,0) (4,0) (0,4) を塗った 4x4 の画像が期待どおりか確かめる
// 手計算: 画素の中心 (x+0.5, y+0.5) が x + y <= 4 を満たせば中
//         → x + y + 1 <= 4 → x + y <= 3 の画素だけが赤、ほかは黒
bool is_expected_filled_image(const Image &image, Color red)
{
    Color black = {0, 0, 0};
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            Color expected = (x + y <= 3) ? red : black;
            if (!is_same_color(image.get_pixel(x, y), expected))
            {
                return false;
            }
        }
    }
    return true;
}

// 手前の赤と奥の青を塗った 4x4 の画像が期待どおりか確かめる
// 手計算: 赤 (0,0) (4,0) (0,4) は x + y <= 3 の画素を塗る（上と同じ）
//         青 (0,0) (8,0) (0,8) は x + y + 1 <= 8 → x + y <= 7 なので全画素を塗る
//         → 重なる x + y <= 3 の画素は手前の赤、ほかは青
bool is_expected_overlap_image(const Image &image, Color red, Color blue)
{
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            Color expected = (x + y <= 3) ? red : blue;
            if (!is_same_color(image.get_pixel(x, y), expected))
            {
                return false;
            }
        }
    }
    return true;
}

int main()
{
    Color red = {255, 0, 0};
    Vector3 a = {0, 0, 0};
    Vector3 b = {4, 0, 0};
    Vector3 c = {0, 4, 0};

    // 辺関数: 辺 a→b に対して、片側・反対側・辺の上
    float edge_positive_result = edge_function(a, b, {1, 1, 0});
    float edge_negative_result = edge_function(a, b, {1, -1, 0});
    float edge_zero_result = edge_function(a, b, {2, 0, 0});

    // 中か外か
    bool inside_result = is_inside_triangle(a, b, c, {1, 1, 0});
    bool on_edge_result = is_inside_triangle(a, b, c, {2, 0, 0});
    bool outside_result = is_inside_triangle(a, b, c, {5, 5, 0});
    // 頂点の並びを逆回りにしても中と判定する
    bool reversed_inside_result = is_inside_triangle(b, a, c, {1, 1, 0});

    // 塗りつぶし
    Image image(4, 4);
    fill_triangle(image, a, b, c, red);

    // 三角形の中の奥行き
    Vector3 depth_a = {0, 0, 0.2f};
    Vector3 depth_b = {3, 0, 0.4f};
    Vector3 depth_c = {0, 3, 0.6f};
    float depth_center_result = interpolate_depth(depth_a, depth_b, depth_c, {1, 1, 0});
    float depth_reversed_result = interpolate_depth(depth_c, depth_b, depth_a, {1, 1, 0});
    float depth_off_center_result = interpolate_depth(depth_a, depth_b, depth_c, {0.6f, 0.3f, 0});

    // 手前（z = 0.2）の赤と、奥（z = 0.8）の青
    Color blue = {0, 0, 255};
    Vector3 red_a = {0, 0, 0.2f};
    Vector3 red_b = {4, 0, 0.2f};
    Vector3 red_c = {0, 4, 0.2f};
    Vector3 blue_a = {0, 0, 0.8f};
    Vector3 blue_b = {8, 0, 0.8f};
    Vector3 blue_c = {0, 8, 0.8f};

    // 赤を先に描く
    Image red_first_image(4, 4);
    DepthBuffer red_first_depth(4, 4);
    fill_triangle(red_first_image, red_first_depth, red_a, red_b, red_c, red);
    fill_triangle(red_first_image, red_first_depth, blue_a, blue_b, blue_c, blue);

    // 青を先に描く
    Image blue_first_image(4, 4);
    DepthBuffer blue_first_depth(4, 4);
    fill_triangle(blue_first_image, blue_first_depth, blue_a, blue_b, blue_c, blue);
    fill_triangle(blue_first_image, blue_first_depth, red_a, red_b, red_c, red);

    // 期待値
    // 手計算: (b - a) = (4, 0)、(p - a) = (1, 1) → 4 * 1 - 0 * 1 = 4
    float edge_positive_expected = 4.0f;
    // 手計算: (b - a) = (4, 0)、(p - a) = (1, -1) → 4 * (-1) - 0 * 1 = -4
    float edge_negative_expected = -4.0f;
    // 手計算: (b - a) = (4, 0)、(p - a) = (2, 0) → 4 * 0 - 0 * 2 = 0
    float edge_zero_expected = 0.0f;
    // 手計算: 重心では重みが 1/3 ずつ → (0.2 + 0.4 + 0.6) / 3 = 0.4（逆回りでも同じ）
    float depth_center_expected = 0.4f;
    // 手計算: b の重み = 0.6 / 3 = 0.2、c の重み = 0.3 / 3 = 0.1、a の重み = 1 - 0.2 - 0.1 = 0.7
    //         → 0.7 * 0.2 + 0.2 * 0.4 + 0.1 * 0.6 = 0.14 + 0.08 + 0.06 = 0.28
    //         重みが全部ちがうので、取り違えると 0.28 にならない
    float depth_off_center_expected = 0.28f;

    // チェック
    if (!is_nearly_equal(edge_positive_result, edge_positive_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(edge_negative_result, edge_negative_expected))
    {
        return 1;
    }
    else if (!is_nearly_equal(edge_zero_result, edge_zero_expected))
    {
        return 1;
    }
    else if (!inside_result)
    {
        return 1;
    }
    else if (!on_edge_result)
    {
        return 1;
    }
    else if (outside_result)
    {
        return 1;
    }
    else if (!reversed_inside_result)
    {
        return 1;
    }
    else if (!is_expected_filled_image(image, red))
    {
        return 1;
    }
    // ここからは、失敗した場所が分かるように戻り値を分ける
    else if (!is_nearly_equal(depth_center_result, depth_center_expected))
    {
        return 2;
    }
    else if (!is_nearly_equal(depth_reversed_result, depth_center_expected))
    {
        return 3;
    }
    else if (!is_nearly_equal(depth_off_center_result, depth_off_center_expected))
    {
        return 4;
    }
    else if (!is_expected_overlap_image(red_first_image, red, blue))
    {
        return 5;
    }
    else if (!is_expected_overlap_image(blue_first_image, red, blue))
    {
        return 6;
    }

    return 0;
}
