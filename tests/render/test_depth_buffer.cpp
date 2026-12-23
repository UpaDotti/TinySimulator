#include "render/depth_buffer.h"
#include "../test_utils.h"

// 全画素が 1.0 か確かめる
bool is_all_one(const DepthBuffer &depth_buffer)
{
    for (int y = 0; y < depth_buffer.height(); y++)
    {
        for (int x = 0; x < depth_buffer.width(); x++)
        {
            if (!is_nearly_equal(depth_buffer.get_depth(x, y), 1.0f))
            {
                return false;
            }
        }
    }
    return true;
}

int main()
{
    // 作った直後は全画素が 1.0
    DepthBuffer new_buffer(3, 2);

    // 書いた値を同じ座標で読める
    DepthBuffer set_buffer(3, 2);
    set_buffer.set_depth(0, 1, 0.5f);

    // 右にはみ出した座標 (3, 0) に書いても、次の行の (0, 1) に回り込まない
    // 手計算: 回り込むと 0 * 3 + 3 = 3 番目 = (0, 1) に書いてしまう
    DepthBuffer right_outside_buffer(3, 2);
    right_outside_buffer.set_depth(3, 0, 0.5f);

    // マイナスの座標 (-1, 0) に書いても落ちず、ほかの画素も変わらない
    // 手計算: 回り込むと 0 * 3 + (-1) = -1 番目 = 配列の外に書いてしまう
    DepthBuffer negative_buffer(3, 2);
    negative_buffer.set_depth(-1, 0, 0.5f);

    // チェック（失敗した場所が分かるように、戻り値を分ける）
    if (!is_all_one(new_buffer))
    {
        return 1;
    }
    else if (!is_nearly_equal(set_buffer.get_depth(0, 1), 0.5f))
    {
        return 2;
    }
    else if (!is_all_one(right_outside_buffer))
    {
        return 3;
    }
    else if (!is_all_one(negative_buffer))
    {
        return 4;
    }
    // 範囲外の (3, 0) を読むと 1.0（回り込むと (0, 1) の 0.5 を読んでしまう）
    else if (!is_nearly_equal(set_buffer.get_depth(3, 0), 1.0f))
    {
        return 5;
    }
    // マイナスの座標を読んでも 1.0
    else if (!is_nearly_equal(set_buffer.get_depth(-1, 0), 1.0f))
    {
        return 6;
    }

    return 0;
}
