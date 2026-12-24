#include "render/clipping.h"

// 辺 a→b が near 面（z = near）と交わる点を求める
Vector3 intersect_near(const Vector3 &a, const Vector3 &b, float near)
{
    // 辺の上の点は a + t * (b - a) と書ける（t = 0 で a、t = 1 で b）
    // z が near になる t を求める:
    //   a.z + t * (b.z - a.z) = near
    //   t * (b.z - a.z) = near - a.z
    //   t = (near - a.z) / (b.z - a.z)
    // a と b は near 面をはさむので a.z と b.z はちがう値になり、0 で割ることはない
    float t = (near - a.z) / (b.z - a.z);

    // x と y も同じ t で進める。z は near と決まっているので、計算の誤差が出ないようにそのまま入れる
    return {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), near};
}

// ビュー空間の三角形 abc を near 面で切り、奥に残った部分を三角形0〜2個で返す
std::vector<ViewTriangle> clip_triangle_near(const Vector3 &a, const Vector3 &b, const Vector3 &c, float near)
{
    const Vector3 vertices[3] = {a, b, c};

    // 残る部分の頂点。a → b → c → a の順にたどって入れるので、回る向きは元と同じになる
    std::vector<Vector3> kept;
    for (int i = 0; i < 3; i++)
    {
        Vector3 current = vertices[i];
        Vector3 next = vertices[(i + 1) % 3]; // c の次は a に戻る

        // 手前（z < near）でない頂点は残す（z == near も残す）
        if (!(current.z < near))
        {
            kept.push_back(current);
        }

        // 辺が near 面をまたぐなら、交わる点を足す
        // 端がちょうど near 面の上なら、その頂点が交わる点なので、新しく作らない
        bool goes_out = current.z > near && next.z < near;
        bool comes_in = current.z < near && next.z > near;
        if (goes_out || comes_in)
        {
            kept.push_back(intersect_near(current, next, near));
        }
    }

    // 残った頂点を、最初の頂点から三角形に分ける
    // 3個 → 三角形1個、4個（四角形） → 三角形2個、2個以下 → 三角形0個
    std::vector<ViewTriangle> triangles;
    for (std::size_t i = 2; i < kept.size(); i++)
    {
        triangles.push_back({kept[0], kept[i - 1], kept[i]});
    }

    return triangles;
}
