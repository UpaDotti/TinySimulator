#pragma once
#include <vector>
#include "math/vector3.h"
#include "render/image.h"

// 三角形
struct MeshTriangle
{
    int a = 0;
    int b = 0;
    int c = 0;
    Color color;
};

// メッシュ
struct Mesh
{
    std::vector<Vector3> vertices;
    std::vector<MeshTriangle> triangles;
};

// 1辺が1の四角形
Mesh make_quad(Color color);

// 1辺が1の立方体（中心は原点）
Mesh make_cube(Color color);