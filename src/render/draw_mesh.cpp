#include "render/draw_mesh.h"
#include <vector>
#include "math/vector3.h"
#include "math/vector4.h"
#include "render/clipping.h"
#include "render/projection.h"
#include "render/rasterizer.h"

// メッシュの頂点を、カメラから見た座標（ビュー空間）に変える
static Vector3 mesh_to_view(const Vector3 &vertex, const Matrix4 &world, const Matrix4 &view)
{
    // メッシュの座標 → ワールド（位置なので w = 1）
    Vector4 world_point = multiply(world, Vector4{vertex.x, vertex.y, vertex.z, 1});

    // ワールド → カメラから見た座標
    return world_to_view({world_point.x, world_point.y, world_point.z}, view);
}

// メッシュを1つ、画像と深度バッファに描く
void draw_mesh(Image &image, DepthBuffer &depth_buffer, const Mesh &mesh, const Matrix4 &world, const Matrix4 &view, const Matrix4 &projection, float near)
{
    for (const MeshTriangle &triangle : mesh.triangles)
    {
        // 3頂点をカメラから見た座標に変える
        Vector3 view_a = mesh_to_view(mesh.vertices[triangle.a], world, view);
        Vector3 view_b = mesh_to_view(mesh.vertices[triangle.b], world, view);
        Vector3 view_c = mesh_to_view(mesh.vertices[triangle.c], world, view);

        // near 面より手前を切り落とす（残るのは三角形0〜2個）
        // 画面の位置に変えるときに z で割るので、z が 0 以下の頂点が残らないように先に切る
        std::vector<ViewTriangle> clipped_triangles = clip_triangle_near(view_a, view_b, view_c, near);

        // 残った三角形を画面の位置に変えて塗る
        for (const ViewTriangle &clipped : clipped_triangles)
        {
            Vector3 screen_a = view_to_screen(clipped.a, projection, image.width(), image.height());
            Vector3 screen_b = view_to_screen(clipped.b, projection, image.width(), image.height());
            Vector3 screen_c = view_to_screen(clipped.c, projection, image.width(), image.height());
            fill_triangle(image, depth_buffer, screen_a, screen_b, screen_c, triangle.color);
        }
    }
}
