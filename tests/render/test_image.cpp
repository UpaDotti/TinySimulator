#include "render/image.h"

// 色が同じか確かめる（色は整数なので許容誤差なしで比べる）
bool is_same_color(Color actual, Color expected)
{
    return actual.r == expected.r && actual.g == expected.g && actual.b == expected.b;
}

// 全画素が黒か確かめる
bool is_all_black(const Image &image)
{
    Color black = {0, 0, 0};
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            if (!is_same_color(image.get_pixel(x, y), black))
            {
                return false;
            }
        }
    }
    return true;
}

int main()
{
    Color red = {255, 0, 0};

    // 作った直後は全画素が黒
    Image new_image(3, 2);

    // 置いた色を同じ座標で読める
    Image set_image(3, 2);
    set_image.set_pixel(1, 1, red);

    // 右にはみ出した座標 (3, 0) に置いても、次の行の (0, 1) に回り込まない
    // 手計算: 回り込むと 0 * 3 + 3 = 3 番目 = (0, 1) に書いてしまう
    Image right_outside_image(3, 2);
    right_outside_image.set_pixel(3, 0, red);

    // マイナスの座標 (-1, 0) に置いても落ちず、ほかの画素も変わらない
    // 手計算: 回り込むと 0 * 3 + (-1) = -1 番目 = 配列の外に書いてしまう
    Image negative_image(3, 2);
    negative_image.set_pixel(-1, 0, red);

    // チェック
    if (!is_all_black(new_image))
    {
        return 1;
    }
    else if (!is_same_color(set_image.get_pixel(1, 1), red))
    {
        return 1;
    }
    else if (!is_all_black(right_outside_image))
    {
        return 1;
    }
    else if (!is_all_black(negative_image))
    {
        return 1;
    }

    return 0;
}
