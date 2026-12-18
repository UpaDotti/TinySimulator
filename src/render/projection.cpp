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

// ワールドの点を、カメラと投影の行列で画面の画素の位置に変える
Vector3 project_to_screen(const Vector3 &world_point, const Matrix4 &view, const Matrix4 &projection, int width, int height)
{
    // 点を Vector4 にする
    Vector4 point = Vector4{world_point.x, world_point.y, world_point.z, 1};

    // ワールド → カメラから見た座標
    Vector4 view_point = multiply(view, point);

    // カメラから見た座標 → クリップ座標
    Vector4 clip_point = multiply(projection, view_point);

    // w で割って NDC（-1〜1）にする（遠いものほど小さくなる）
    Vector3 ndc = {clip_point.x / clip_point.w, clip_point.y / clip_point.w, clip_point.z / clip_point.w};

    // NDC → 画面の画素の位置
    return ndc_to_screen(ndc, width, height);
}