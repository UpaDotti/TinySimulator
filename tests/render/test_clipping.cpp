#include <vector>
#include "render/clipping.h"
#include "../test_utils.h"

// 三角形の3頂点が、順番も含めて同じか確かめる（順番が同じなら、回る向きも同じ）
bool is_same_triangle(const ViewTriangle &actual, const ViewTriangle &expected)
{
    return is_nearly_equal(actual.a, expected.a) && is_nearly_equal(actual.b, expected.b) && is_nearly_equal(actual.c, expected.c);
}

int main()
{
    // near 面は z = 1
    const float near = 1.0f;

    // 辺と near 面の交わる点
    Vector3 intersect_result = intersect_near({0, 0, 0}, {4, 8, 4}, near);

    // 3頂点とも奥
    std::vector<ViewTriangle> all_behind_near = clip_triangle_near({0, 0, 2}, {4, 0, 3}, {0, 4, 4}, near);

    // 3頂点とも手前（カメラの後ろ z < 0 も含む）
    std::vector<ViewTriangle> all_before_near = clip_triangle_near({0, 0, 0}, {4, 0, 0.5f}, {0, 4, -2}, near);

    // 1頂点（a）だけ手前
    std::vector<ViewTriangle> one_before_near = clip_triangle_near({0, 0, 0}, {4, 0, 2}, {0, 4, 4}, near);

    // 2頂点（a と c）が手前
    std::vector<ViewTriangle> two_before_near = clip_triangle_near({0, 0, 0}, {4, 0, 2}, {0, 4, -2}, near);

    // 3頂点ともちょうど near 面の上（z == near は残す側）
    std::vector<ViewTriangle> all_on_near = clip_triangle_near({0, 0, 1}, {4, 0, 1}, {0, 4, 1}, near);

    // a だけ near 面の上で、ほかは手前（残るのは点1つなので、三角形にならない）
    std::vector<ViewTriangle> touching_near = clip_triangle_near({0, 0, 1}, {4, 0, 0}, {0, 4, 0}, near);

    // 期待値
    // 手計算: t = (1 - 0) / (4 - 0) = 0.25 → (0.25 * 4, 0.25 * 8, 1) = (1, 2, 1)
    Vector3 intersect_expected = {1, 2, 1};
    // 手計算: 切らないので、元の三角形のまま
    ViewTriangle all_behind_expected = {{0, 0, 2}, {4, 0, 3}, {0, 4, 4}};
    // 手計算: 辺 a→b は t = (1 - 0) / (2 - 0) = 0.5 → p = (0.5 * 4, 0, 1) = (2, 0, 1)
    //         辺 c→a は t = (1 - 4) / (0 - 4) = 0.75 → q = (0, 4 + 0.75 * (0 - 4), 1) = (0, 1, 1)
    //         残る四角形は p → b → c → q。p から分けて、三角形 p b c と p c q
    ViewTriangle one_before_first_expected = {{2, 0, 1}, {4, 0, 2}, {0, 4, 4}};
    ViewTriangle one_before_second_expected = {{2, 0, 1}, {0, 4, 4}, {0, 1, 1}};
    // 手計算: 辺 a→b は上と同じで p = (2, 0, 1)
    //         辺 b→c は t = (1 - 2) / (-2 - 2) = 0.25 → r = (4 + 0.25 * (0 - 4), 0.25 * 4, 1) = (3, 1, 1)
    //         残る三角形は p → b → r
    ViewTriangle two_before_expected = {{2, 0, 1}, {4, 0, 2}, {3, 1, 1}};
    // 手計算: z == near は残す側なので、元の三角形のまま
    ViewTriangle all_on_expected = {{0, 0, 1}, {4, 0, 1}, {0, 4, 1}};

    // チェック（失敗した場所が分かるように戻り値を分ける）
    if (!is_nearly_equal(intersect_result, intersect_expected))
    {
        return 1;
    }
    else if (all_behind_near.size() != 1 || !is_same_triangle(all_behind_near[0], all_behind_expected))
    {
        return 2;
    }
    else if (all_before_near.size() != 0)
    {
        return 3;
    }
    else if (one_before_near.size() != 2)
    {
        return 4;
    }
    else if (!is_same_triangle(one_before_near[0], one_before_first_expected))
    {
        return 5;
    }
    else if (!is_same_triangle(one_before_near[1], one_before_second_expected))
    {
        return 6;
    }
    else if (two_before_near.size() != 1 || !is_same_triangle(two_before_near[0], two_before_expected))
    {
        return 7;
    }
    else if (all_on_near.size() != 1 || !is_same_triangle(all_on_near[0], all_on_expected))
    {
        return 8;
    }
    else if (touching_near.size() != 0)
    {
        return 9;
    }

    return 0;
}
