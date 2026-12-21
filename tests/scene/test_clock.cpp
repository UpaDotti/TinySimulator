#include "scene/clock.h"
#include "scene/scene_object.h"
#include "math/vector3.h"
#include "math/quaternion.h"
#include "math/math_utils.h"
#include "../test_utils.h"

int main()
{
    // 計算: dt = 1/30 秒で30回進める
    Clock clock;
    for (int i = 0; i < 30; i++)
    {
        step(clock);
    }
    float elapsed_result = elapsed_time(clock);

    // 計算: 1秒に 90° 回る物体を、dt = 1/30 秒で30回進める
    Clock rotation_clock;
    SceneObject spinning_object;
    float angular_speed = PI / 2.0f;                       // 1秒に 90°（π/2 ラジアン）
    float step_angle = angular_speed * rotation_clock.dt;  // 1回ぶんの角度
    Quaternion step_rotation = axis_angle(Vector3{0, 1, 0}, step_angle);
    for (int i = 0; i < 30; i++)
    {
        step(rotation_clock);
        spinning_object.local_rotation = multiply(step_rotation, spinning_object.local_rotation);
    }
    Quaternion rotation_result = spinning_object.local_rotation;

    // 期待値（手計算）: 1/30 × 30 = 1
    float elapsed_expected = 1.0f;
    // 期待値（手計算）: 90° × 1秒 = 90° なので、Y 軸まわりに 90° 回した回転
    Quaternion rotation_expected = axis_angle(Vector3{0, 1, 0}, PI / 2.0f);

    // チェック
    if (!is_nearly_equal(elapsed_result, elapsed_expected))
    {
        return 1;
    }
    if (!is_nearly_equal(rotation_result, rotation_expected))
    {
        return 2;
    }

    return 0;
}
