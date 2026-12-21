#include "scene/clock.h"

// 時計を1回ぶん進める
void step(Clock &clock)
{
    clock.step_count++;
}

// 始めてから何秒たったか
float elapsed_time(const Clock &clock)
{
    return clock.step_count * clock.dt;
}