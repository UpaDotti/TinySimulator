#pragma once

// 決まった間隔で進む時計
struct Clock
{
    float dt = 1.0f / 30.0f; // 1回に進める時間（秒）
    int step_count = 0;      // 何回進めたか
};

// 時計を1回ぶん進める
void step(Clock &clock);

// 始めてから何秒たったか
float elapsed_time(const Clock &clock);