
/**
 * @file integer_sqrt.hpp
 * @brief 整数平方根
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/math/integer_sqrt.hpp
 */
#ifndef KWM_T_MATH_INTEGER_SQRT_HPP
#define KWM_T_MATH_INTEGER_SQRT_HPP

#include <cassert>

namespace kwm_t::math {

/**
 * @brief 整数平方根を求める。
 *
 * 典型用途:
 *  整数 n に対して floor(sqrt(n)) を求める。
 *
 * 計算量:
 *  O(log n)（最大32反復）
 *
 * @param n 非負整数
 * @return floor(sqrt(n))
 *
 * 制約 / 注意:
 *  - n >= 0
 *  - 負数を渡した場合は assert で検出する。
 *  - 戻り値は long long。
 *
 * 使用例:
 *  long long r = kwm_t::math::isqrt(1000000000LL); // 31622
 *
 * verified:
 *  https://atcoder.jp/contests/abc488/submissions/81465450
 */
inline long long isqrt(long long n) {
    assert(n >= 0);

    unsigned long long x = static_cast<unsigned long long>(n);
    unsigned long long res = 0;
    unsigned long long bit = 1ULL << 62;

    while (bit > x) bit >>= 2;

    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        }
        else {
            res >>= 1;
        }
        bit >>= 2;
    }

    return static_cast<long long>(res);
}

} // namespace kwm_t::math

#endif // KWM_T_MATH_INTEGER_SQRT_HPP
