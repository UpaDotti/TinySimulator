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

// 三角形 abc の3頂点の z から、点 p の z を求める
float interpolate_depth(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &p)
{
    // 辺関数の値は、辺と点が作る三角形の面積の2倍（符号は回る向きで決まる）
    float area_abc = edge_function(a, b, c);

    // 頂点の重み = 向かいの辺と p が作る三角形の面積 / 全体の面積
    // p が頂点 a に近いほど、向かいの辺 bc から離れて三角形 bcp が大きくなり、a の重みが増える
    // 逆回りでは分子も分母も符号が逆になるので、割ると同じ重みになる
    float weight_a = edge_function(b, c, p) / area_abc;
    float weight_b = edge_function(c, a, p) / area_abc;
    float weight_c = edge_function(a, b, p) / area_abc;

    return weight_a * a.z + weight_b * b.z + weight_c * c.z;
}

// 三角形 abc の中で、覚えている深度より手前の画素だけを color で塗る
void fill_triangle(Image &image, DepthBuffer &depth_buffer, const Vector3 &a, const Vector3 &b, const Vector3 &c, Color color)
{
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            // 画素の中心
            Vector3 pixel_center = {x + 0.5f, y + 0.5f, 0.0f};

            if (is_inside_triangle(a, b, c, pixel_center))
            {
                // 今までより手前なら、色と深度を書く
                // 面積0の三角形では z が NaN（数でない値）になり、比較が false なので塗らない
                float z = interpolate_depth(a, b, c, pixel_center);
                if (z < depth_buffer.get_depth(x, y))
                {
                    image.set_pixel(x, y, color);
                    depth_buffer.set_depth(x, y, z);
                }
            }
        }
    }
}
