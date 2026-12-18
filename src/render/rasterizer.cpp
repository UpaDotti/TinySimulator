#include "render/rasterizer.h"

// 点 p が辺 a→b のどちら側にあるか
float edge_function(const Vector3 &a, const Vector3 &b, const Vector3 &p)
{
    return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

// 点 p が三角形 abc の中にあるか
bool is_inside_triangle(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &p)
{
    float edge_ab = edge_function(a, b, p);
    float edge_bc = edge_function(b, c, p);
    float edge_ca = edge_function(c, a, p);

    bool all_positive = edge_ab >= 0 && edge_bc >= 0 && edge_ca >= 0;
    bool all_non_positive = edge_ab <= 0 && edge_bc <= 0 && edge_ca <= 0;

    return all_positive || all_non_positive;
}

// 三角形 abc の中の画素を color で塗る
void fill_triangle(Image &image, const Vector3 &a, const Vector3 &b, const Vector3 &c, Color color)
{
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            // 画素の中心
            Vector3 pixel_center = {x + 0.5f, y + 0.5f, 0.0f};

            // 中なら塗る
            if (is_inside_triangle(a, b, c, pixel_center))
            {
                image.set_pixel(x, y, color);
            }
        }
    }
}