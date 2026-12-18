#include "math/math_utils.h"

// 3を二乗して9を返すか確認
int main()
{
    int result = square(3);

    // 期待値 9 は 3 × 3 の手計算
    if (9 == result)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}