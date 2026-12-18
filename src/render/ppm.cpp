#include <fstream>
#include <sstream>
#include "render/ppm.h"

// 画像を PPM（P3 形式）の文字列にする
std::string to_ppm(const Image &image)
{
    // 文字列をつなげて作る入れ物
    std::ostringstream text;

    // ヘッダー: 種類、幅と高さ、色の最大値
    text << "P3\n";
    text << image.width() << " " << image.height() << "\n";
    text << "255\n";

    // 画素
    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            Color color = image.get_pixel(x, y);

            int red = static_cast<int>(color.r);
            int green = static_cast<int>(color.g);
            int blue = static_cast<int>(color.b);

            text << red << " " << green << " " << blue << " ";
        }

        text << "\n";
    }

    return text.str();
}

// 画像を PPM ファイルに保存する。保存できなければ false を返す
bool save_ppm(const Image &image, const std::string &path)
{
    // ファイルを開く
    std::ofstream file(path);

    // 開けなければ失敗を返す
    if (!file)
    {
        return false;
    }

    // 文字列を書く
    file << to_ppm(image);

    return true;
}