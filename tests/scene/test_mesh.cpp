#include "scene/mesh.h"

int main()
{
    // 計算: 赤い立方体を作る
    Color red = {255, 0, 0};
    Mesh cube = make_cube(red);

    // 期待値（手計算）: 角の数は 2 × 2 × 2 = 8
    std::size_t vertex_count_expected = 8;
    // 期待値（手計算）: 6面 × 1面に三角形2個 = 12
    std::size_t triangle_count_expected = 12;

    // チェック
    if (cube.vertices.size() != vertex_count_expected)
    {
        return 1;
    }
    if (cube.triangles.size() != triangle_count_expected)
    {
        return 2;
    }

    return 0;
}
