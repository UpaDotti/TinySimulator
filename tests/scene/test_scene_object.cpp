#include "scene/scene_object.h"
#include "math/vector3.h"
#include "math/vector4.h"
#include "math/matrix4.h"
#include "math/quaternion.h"
#include "math/math_utils.h"
#include "../test_utils.h"

// 物体の原点がワールドのどこにあるかを求める
Vector4 world_position(const SceneObject &object)
{
    return multiply(world_matrix(object), Vector4{0, 0, 0, 1});
}

int main()
{
    // 計算: 親の位置が子に足される
    SceneObject moved_parent;
    moved_parent.local_position = {2, 0, 0};
    SceneObject moved_child;
    moved_child.local_position = {1, 0, 0};
    moved_child.parent = &moved_parent;
    Vector4 moved_result = world_position(moved_child);

    // 計算: 親だけを (2, 0, 0) から (5, 0, 0) へ動かす
    moved_parent.local_position = {5, 0, 0};
    Vector4 moved_again_result = world_position(moved_child);

    // 計算: 親を Y 軸まわりに 90° 回す
    SceneObject rotated_parent;
    rotated_parent.local_position = {2, 0, 0};
    rotated_parent.local_rotation = axis_angle(Vector3{0, 1, 0}, PI / 2.0f);
    SceneObject rotated_child;
    rotated_child.local_position = {1, 0, 0};
    rotated_child.parent = &rotated_parent;
    Vector4 rotated_result = world_position(rotated_child);

    // 計算: 3段の親子
    SceneObject top;
    top.local_position = {1, 0, 0};
    SceneObject middle;
    middle.local_position = {1, 0, 0};
    SceneObject bottom;
    bottom.local_position = {1, 0, 0};
    middle.parent = &top;
    bottom.parent = &middle;
    Vector4 three_levels_result = world_position(bottom);

    // 計算: 親を2倍に拡大する
    SceneObject scaled_parent;
    scaled_parent.local_position = {2, 0, 0};
    scaled_parent.local_scale = {2, 2, 2};
    SceneObject scaled_child;
    scaled_child.local_position = {1, 0, 0};
    scaled_child.parent = &scaled_parent;
    Vector4 scaled_result = world_position(scaled_child);

    // 期待値（手計算）: 2 + 1 = 3
    Vector4 moved_expected = {3, 0, 0, 1};
    // 期待値（手計算）: 親が 3 動いたので、子も 3 動いて 3 + 3 = 6
    Vector4 moved_again_expected = {6, 0, 0, 1};
    // 期待値（Unity）: Quaternion.Euler(0, 90, 0) * Vector3.right = (0, 0, -1) に、親の位置 (2, 0, 0) を足す
    Vector4 rotated_expected = {2, 0, -1, 1};
    // 期待値（手計算）: 1 + 1 + 1 = 3
    Vector4 three_levels_expected = {3, 0, 0, 1};
    // 期待値（手計算）: 先に2倍して 1 × 2 = 2、次に親の位置を足して 2 + 2 = 4
    Vector4 scaled_expected = {4, 0, 0, 1};

    // チェック
    if (!is_nearly_equal(moved_result, moved_expected))
    {
        return 1;
    }
    if (!is_nearly_equal(moved_again_result, moved_again_expected))
    {
        return 2;
    }
    if (!is_nearly_equal(rotated_result, rotated_expected))
    {
        return 3;
    }
    if (!is_nearly_equal(three_levels_result, three_levels_expected))
    {
        return 4;
    }
    if (!is_nearly_equal(scaled_result, scaled_expected))
    {
        return 5;
    }

    return 0;
}
