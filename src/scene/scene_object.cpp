#include "scene/scene_object.h"

// 親から見た自分の行列
Matrix4 local_matrix(const SceneObject &object)
{
    Matrix4 translation_matrix = translation(object.local_position);
    Matrix4 rotation_matrix = to_matrix(object.local_rotation);
    Matrix4 scaling_matrix = scaling(object.local_scale);

    // 拡大縮小 → 回転 → 平行移動の順に効かせる（先にする動きほど右）
    return multiply(translation_matrix, multiply(rotation_matrix, scaling_matrix));
}

// ワールドから見た自分の行列
Matrix4 world_matrix(const SceneObject &object)
{
    const SceneObject *parent = object.parent;

    if (parent == nullptr)
    {
        return local_matrix(object);
    }

    Matrix4 own_local_matrix = local_matrix(object);
    Matrix4 parent_matrix = world_matrix(*parent);

    return multiply(parent_matrix, own_local_matrix);
}