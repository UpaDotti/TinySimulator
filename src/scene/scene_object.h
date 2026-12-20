#pragma once
#include "math/vector3.h"
#include "math/quaternion.h"
#include "math/matrix4.h"

// シーンの中の物体
struct SceneObject
{
    Vector3 local_position = {0, 0, 0};
    Quaternion local_rotation = {0, 0, 0, 1};
    Vector3 local_scale = {1, 1, 1};
    const SceneObject *parent = nullptr;
};

// 親から見た自分の行列
Matrix4 local_matrix(const SceneObject &object);

// ワールドから見た自分の行列
Matrix4 world_matrix(const SceneObject &object);