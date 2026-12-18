#pragma once
#include <string>
#include "render/image.h"

// 画像を PPM（P3 形式）の文字列にする
std::string to_ppm(const Image &image);

// 画像を PPM ファイルに保存する。保存できなければ false を返す
bool save_ppm(const Image &image, const std::string &path);