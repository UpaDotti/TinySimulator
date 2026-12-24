#include "render/projection.h"

// NDC（-1〜1）の点を、画面の画素の位置に変える（y は下向き）
Vector3 ndc_to_screen(const Vector3 &ndc, int width, int height)
{
    // x は左端 -1 → 0、右端 1 → width
    float screen_x = (ndc.x + 1.0f) / 2.0f * width;

    // y は上下を反対にする
    float screen_y = (1.0f - ndc.y) / 2.0f * height;

    return {screen_x, screen_y, ndc.z};
}

// ワールドの点を、カメラから見た座標（ビュー空間）に変える
Vector3 world_to_view(const Vector3 &world_point, const Matrix4 &view)
{
    // 点を Vector4 にする
    Vector4 point = Vector4{world_point.x, world_point.y, world_point.z, 1};

    // ワールド → カメラから見た座標
    Vector4 view_point = multiply(view, point);

    // ビュー行列は回転と移動だけなので w は 1 のまま。x, y, z だけ返せばよい
    return {view_point.x, view_point.y, view_point.z};
}

// カメラから見た座標の点を、投影の行列で画面の画素の位置に変える
Vector3 view_to_screen(const Vector3 &view_point, const Matrix4 &projection, int width, int height)
{
    // 点を Vector4 にする
    Vector4 point = Vector4{view_point.x, view_point.y, view_point.z, 1};

    // カメラから見た座標 → クリップ座標
    Vector4 clip_point = multiply(projection, point);

    // w で割って NDC（-1〜1）にする（遠いものほど小さくなる）
    Vector3 ndc = {clip_point.x / clip_point.w, clip_point.y / clip_point.w, clip_point.z / clip_point.w};

    // NDC → 画面の画素の位置
    return ndc_to_screen(ndc, width, height);
}

// ワールドの点を、カメラと投影の行列で画面の画素の位置に変える
Vector3 project_to_screen(const Vector3 &world_point, const Matrix4 &view, const Matrix4 &projection, int width, int height)
{
    Vector3 view_point = world_to_view(world_point, view);
    return view_to_screen(view_point, projection, width, height);
}
