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

    // 期待値
    // 手計算: (b - a) = (4, 0)、(p - a) = (1, 1) → 4 * 1 - 0 * 1 = 4
    float edge_positive_expected = 4.0f;
    // 手計算: (b - a) = (4, 0)、(p - a) = (1, -1) → 4 * (-1) - 0 * 1 = -4
    float edge_negative_expected = -4.0f;
    // 手計算: (b - a) = (4, 0)、(p - a) = (2, 0) → 4 * 0 - 0 * 2 = 0
    float edge_zero_expected = 0.0f;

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

    return 0;
}
