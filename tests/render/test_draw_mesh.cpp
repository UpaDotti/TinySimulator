#include "math/math_utils.h"
#include "math/matrix4.h"
#include "math/vector3.h"
#include "render/camera.h"
#include "render/depth_buffer.h"
#include "render/draw_mesh.h"
#include "render/image.h"
#include "scene/mesh.h"
#include "../test_utils.h"

// 色が同じか確かめる（色は整数なので許容誤差なしで比べる）
bool is_same_color(Color actual, Color expected)
{
    return actual.r == expected.r && actual.g == expected.g && actual.b == expected.b;
}

// 列 left〜right、行 top〜bottom の画素だけが inside の色で、ほかは outside の色か確かめる
bool is_expected_rectangle(const Image &image, int left, int right, int top, int bottom, Color inside, Color outside)
{
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            bool is_inside = left <= x && x <= right && top <= y && y <= bottom;
            Color expected = is_inside ? inside : outside;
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
    Color black = {0, 0, 0};
    Color red = {255, 0, 0};
    Color blue = {0, 0, 255};

    // カメラは原点から +z を見る（ワールドの座標 = カメラから見た座標）
    // 視野 90° なので、点 (x, y, z) は NDC で (x / z, y / z) になる
    // 8x8 の画像では、画面の位置は ((x / z + 1) * 4, (1 - y / z) * 4)
    const float near = 1.0f;
    const float far = 5.0f;
    Matrix4 view = look_at(Vector3{0, 0, 0}, Vector3{0, 0, 1}, Vector3{0, 1, 0});
    Matrix4 projection = perspective(PI / 2.0f, 1.0f, near, far);

    // near 面をまたぐ床: x は -4〜0、z は -2（カメラの後ろ）〜4、ワールド行列で y = -1 に下げる
    Mesh floor;
    floor.vertices = {{-4, 0, -2}, {0, 0, -2}, {0, 0, 4}, {-4, 0, 4}};
    floor.triangles = {{0, 1, 3, red}, {1, 2, 3, red}};
    Image floor_image(8, 8);
    DepthBuffer floor_depth(8, 8);
    draw_mesh(floor_image, floor_depth, floor, translation({0, -1, 0}), view, projection, near);

    // カメラの完全に後ろにある立方体（z は -3.5〜-2.5）
    Image behind_image(8, 8);
    DepthBuffer behind_depth(8, 8);
    draw_mesh(behind_image, behind_depth, make_cube(red), translation({0, 0, -3}), view, projection, near);

    // 手前（z = 2）の赤い 2x1 の四角形と、奥（z = 4）の青い 16x8 の四角形
    Mesh red_quad = make_quad(red);
    Mesh blue_quad = make_quad(blue);
    Matrix4 red_world = multiply(translation({0, 0, 2}), scaling({2, 1, 1}));
    Matrix4 blue_world = multiply(translation({0, 0, 4}), scaling({16, 8, 1}));

    // 赤を先に描く
    Image red_first_image(8, 8);
    DepthBuffer red_first_depth(8, 8);
    draw_mesh(red_first_image, red_first_depth, red_quad, red_world, view, projection, near);
    draw_mesh(red_first_image, red_first_depth, blue_quad, blue_world, view, projection, near);

    // 青を先に描く
    Image blue_first_image(8, 8);
    DepthBuffer blue_first_depth(8, 8);
    draw_mesh(blue_first_image, blue_first_depth, blue_quad, blue_world, view, projection, near);
    draw_mesh(blue_first_image, blue_first_depth, red_quad, red_world, view, projection, near);

    // 期待値
    // 手計算（床の範囲）: 奥の端 z = 4 は、画面の y = (1 + 1/4) * 4 = 5
    //         near 面で切った端 z = 1 は、画面の y = (1 + 1/1) * 4 = 8（画像の下の端）
    //         右の端 x = 0 は、画面の x = (0 + 1) * 4 = 4
    //         左の端 x = -4 は、z = 4 で画面の x = (-4/4 + 1) * 4 = 0、手前ほど左に出ていく
    //         → 列 0〜3、行 5〜7 だけが赤、ほかは黒
    // 手計算（床の深度）: NDC の z = (far + near) / (far - near) - 2 * far * near / (far - near) / z
    //                          = 6/4 - 10/4 / z = 1.5 - 2.5 / z
    //         床は y = -1 なので NDC の y = -1 / z → 1 / z = -(NDC の y)
    //         行 5 の中心 5.5 は NDC の y = 1 - 5.5 / 4 = -0.375 → 1.5 - 2.5 * 0.375 = 0.5625
    //         行 7 の中心 7.5 は NDC の y = 1 - 7.5 / 4 = -0.875 → 1.5 - 2.5 * 0.875 = -0.6875
    float floor_far_depth_expected = 0.5625f;
    float floor_near_depth_expected = -0.6875f;
    // 手計算（四角形）: 赤は x = ±1、y = ±0.5、z = 2 → 画面の x = (±0.5 + 1) * 4 = 2〜6、y = (1 ± 0.25) * 4 = 3〜5
    //         → 列 2〜5、行 3〜4 が赤
    //         青は x = ±8、y = ±4、z = 4 → 画面の x = (±2 + 1) * 4 = -4〜12、y = (1 ± 1) * 4 = 0〜8
    //         → 全画素を塗るので、赤でない画素は全部青

    // チェック（失敗した場所が分かるように戻り値を分ける）
    if (!is_expected_rectangle(floor_image, 0, 3, 5, 7, red, black))
    {
        return 1;
    }
    else if (!is_nearly_equal(floor_depth.get_depth(2, 5), floor_far_depth_expected))
    {
        return 2;
    }
    else if (!is_nearly_equal(floor_depth.get_depth(2, 7), floor_near_depth_expected))
    {
        return 3;
    }
    // 後ろの立方体は何も描かない（全画素が黒のまま）
    else if (!is_expected_rectangle(behind_image, 0, 7, 0, 7, black, black))
    {
        return 4;
    }
    else if (!is_expected_rectangle(red_first_image, 2, 5, 3, 4, red, blue))
    {
        return 5;
    }
    else if (!is_expected_rectangle(blue_first_image, 2, 5, 3, 4, red, blue))
    {
        return 6;
    }

    return 0;
}
