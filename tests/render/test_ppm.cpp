#include <string>
#include "render/image.h"
#include "render/ppm.h"

int main()
{
    Color red = {255, 0, 0};
    Color green = {0, 255, 0};

    // 幅2・高さ1の画像を PPM の文字列にする
    Image image(2, 1);
    image.set_pixel(0, 0, red);
    image.set_pixel(1, 0, green);
    std::string ppm_result = to_ppm(image);

    // 期待値
    // 手計算: ヘッダー3行（種類、幅と高さ、色の最大値）+ 画素1行（各画素の後ろに空白）
    std::string ppm_expected = "P3\n2 1\n255\n255 0 0 0 255 0 \n";

    // チェック
    if (ppm_result != ppm_expected)
    {
        return 1;
    }

    return 0;
}
