#include <iostream>
#include "render/image.h"
#include "math/vector3.h"
#include "math/matrix4.h"
#include "math/math_utils.h"
#include "render/camera.h"
#include "render/rasterizer.h"
#include "render/projection.h"
#include "render/ppm.h"

int main()
{
    // 200×200 の黒い画像を作る
    Image image(200, 200);

    // 3D の三角形の頂点
    Vector3 top = {0, 1, 0};
    Vector3 bottom_right = {1, -1, 0};
    Vector3 bottom_left = {-1, -1, 0};

    // カメラ: z = -3 から原点を見る
    Matrix4 view = look_at(Vector3{0, 0, -3}, Vector3{0, 0, 0}, Vector3{0, 1, 0});

    // 投影: 視野 60°、正方形、near 0.1、far 100
    Matrix4 projection = perspective(PI / 3.0f, 1, 0.1, 100);

    // 3D の頂点を画面の位置に変える
    Vector3 screen_top = project_to_screen(top, view, projection, 200, 200);
    Vector3 screen_right = project_to_screen(bottom_right, view, projection, 200, 200);
    Vector3 screen_left = project_to_screen(bottom_left, view, projection, 200, 200);

    // 赤で塗る
    Color red = {255, 0, 0};
    fill_triangle(image, screen_top, screen_right, screen_left, red);

    // ファイルに保存する。失敗したら知らせて終わる
    if (!save_ppm(image, "triangle.ppm"))
    {
        std::cerr << "triangle.ppm を保存できませんでした\n";
        return 1;
    }

    std::cout << "triangle.ppm を保存しました\n";
    return 0;
}