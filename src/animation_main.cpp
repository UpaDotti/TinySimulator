#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include "math/math_utils.h"
#include "math/matrix4.h"
#include "math/quaternion.h"
#include "math/vector3.h"
#include "render/camera.h"
#include "render/depth_buffer.h"
#include "render/draw_mesh.h"
#include "render/image.h"
#include "render/ppm.h"
#include "scene/clock.h"
#include "scene/mesh.h"
#include "scene/scene_object.h"

// 色を percent % の明るさにする
Color darken(Color color, int percent)
{
    Color result;
    result.r = static_cast<std::uint8_t>(color.r * percent / 100);
    result.g = static_cast<std::uint8_t>(color.g * percent / 100);
    result.b = static_cast<std::uint8_t>(color.b * percent / 100);
    return result;
}

// 面の境目が分かるように、面ごとに明るさを変えた立方体を作る（光の計算ではなく、決めておいた明るさ）
Mesh make_shaded_cube(Color color)
{
    Mesh cube = make_cube(color);

    // make_cube の面の順: 手前、奥、左、右、下、上
    const int face_percents[6] = {100, 60, 70, 80, 50, 90};

    for (std::size_t i = 0; i < cube.triangles.size(); i++)
    {
        // 1面に三角形2個なので、2で割ると面の番号になる
        std::size_t face = i / 2;
        cube.triangles[i].color = darken(color, face_percents[face]);
    }

    return cube;
}

// 画像の番号からファイル名を作る（0 → frame_000.ppm）
std::string frame_path(int frame)
{
    std::ostringstream text;
    text << "frame_" << std::setw(3) << std::setfill('0') << frame << ".ppm";
    return text.str();
}

int main()
{
    const int width = 200;
    const int height = 200;
    const int frame_count = 60;

    // カメラ: (0, 2, -5) から原点を見る
    Matrix4 view = look_at(Vector3{0, 2, -5}, Vector3{0, 0, 0}, Vector3{0, 1, 0});

    // 投影: 視野 60°、正方形、near 0.1、far 100
    const float near = 0.1f;
    const float far = 100.0f;
    Matrix4 projection = perspective(PI / 3.0f, 1.0f, near, far);

    // 形: 親は赤、子は青
    Mesh parent_mesh = make_shaded_cube(Color{255, 0, 0});
    Mesh child_mesh = make_shaded_cube(Color{0, 0, 255});

    // 物体を全部作ってから、親をつなぐ
    SceneObject parent;
    SceneObject child;
    child.local_position = {2, 0, 0};
    child.local_scale = {0.5f, 0.5f, 0.5f};
    child.parent = &parent;

    // 親は Y 軸まわりに1秒で 90°（π/2 ラジアン）回る
    const float angular_speed = PI / 2.0f;

    Clock clock;
    for (int frame = 0; frame < frame_count; frame++)
    {
        // 時間を 1/30 秒進めて、親を回す。子は動かさなくても、親につられて回る
        step(clock);
        parent.local_rotation = axis_angle(Vector3{0, 1, 0}, angular_speed * elapsed_time(clock));

        // 前の絵が残らないように、画像と深度バッファを毎回新しく作る
        Image image(width, height);
        DepthBuffer depth_buffer(width, height);
        draw_mesh(image, depth_buffer, parent_mesh, world_matrix(parent), view, projection, near);
        draw_mesh(image, depth_buffer, child_mesh, world_matrix(child), view, projection, near);

        // ファイルに保存する。失敗したら知らせて終わる
        std::string path = frame_path(frame);
        if (!save_ppm(image, path))
        {
            std::cerr << path << " を保存できませんでした\n";
            return 1;
        }
    }

    std::cout << "frame_000.ppm から " << frame_path(frame_count - 1) << " まで保存しました\n";
    return 0;
}
