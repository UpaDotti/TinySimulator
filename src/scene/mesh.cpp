#include "mesh.h"

// 1辺が1の四角形
Mesh make_quad(Color color)
{
    Mesh mesh;

    // 頂点: 0=左下, 1=右下, 2=右上, 3=左上
    const float half = 0.5f;
    mesh.vertices.push_back({-half, -half, 0});
    mesh.vertices.push_back({half, -half, 0});
    mesh.vertices.push_back({half, half, 0});
    mesh.vertices.push_back({-half, half, 0});

    // 三角形: 1つの面を対角線で2つに分ける
    mesh.triangles.push_back({0, 1, 3, color});
    mesh.triangles.push_back({1, 2, 3, color});

    return mesh;
}

// 1辺が1の立方体（中心は原点）
Mesh make_cube(Color color)
{
    Mesh mesh;
    const float half = 0.5f;

    // 手前（z = -half）: 0=左下, 1=右下, 2=右上, 3=左上
    mesh.vertices.push_back({-half, -half, -half});
    mesh.vertices.push_back({half, -half, -half});
    mesh.vertices.push_back({half, half, -half});
    mesh.vertices.push_back({-half, half, -half});

    // 奥（z = half）: 4=左下, 5=右下, 6=右上, 7=左上
    mesh.vertices.push_back({-half, -half, half});
    mesh.vertices.push_back({half, -half, half});
    mesh.vertices.push_back({half, half, half});
    mesh.vertices.push_back({-half, half, half});

    // 6つの面（1面に三角形2個。対角線は2つめと4つめの角を結ぶ）
    // 手前: 0 → 1 → 2 → 3
    mesh.triangles.push_back({0, 1, 3, color});
    mesh.triangles.push_back({1, 2, 3, color});
    // 奥: 4 → 5 → 6 → 7
    mesh.triangles.push_back({4, 5, 7, color});
    mesh.triangles.push_back({5, 6, 7, color});
    // 左: 4 → 0 → 3 → 7
    mesh.triangles.push_back({4, 0, 7, color});
    mesh.triangles.push_back({0, 3, 7, color});
    // 右: 1 → 5 → 6 → 2
    mesh.triangles.push_back({1, 5, 2, color});
    mesh.triangles.push_back({5, 6, 2, color});
    // 下: 4 → 5 → 1 → 0
    mesh.triangles.push_back({4, 5, 0, color});
    mesh.triangles.push_back({5, 1, 0, color});
    // 上: 3 → 2 → 6 → 7
    mesh.triangles.push_back({3, 2, 7, color});
    mesh.triangles.push_back({2, 6, 7, color});

    return mesh;
}