/**
 * @file integer_sqrt128.hpp
 * @brief 128bit整数の整数平方根
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/math/int128/integer_sqrt128.hpp
 */
#ifndef KWM_T_MATH_INT128_INTEGER_SQRT128_HPP
#define KWM_T_MATH_INT128_INTEGER_SQRT128_HPP

#include <cassert>
#include "../../base/int128_compat.hpp"

namespace kwm_t::math {

/**
 * @brief 128bit整数の整数平方根を求める。
 *
 * 典型用途:
 *  floor(sqrt(n)) の計算。
 *
 * 計算量:
 *  O(128)
 *
 * @param n 非負の128bit整数
 * @return floor(sqrt(n))
 *
 * 制約 / 注意:
 *  - n >= 0
 *  - 負数を渡した場合はassertで検出する。
 *
 * 使用例:
 *  int128 x = 1000000000000000000LL;
 *  int128 r = kwm_t::math::isqrt128(x);
 *
 * verified:
 *  https://atcoder.jp/contests/abc488/submissions/81465450
 */
inline int128 isqrt128(int128 n) {
    assert(n >= 0);

    int128 res = 0;
    int128 bit = int128(1) << 126;

    while (bit > n) bit >>= 2;

    while (bit != 0) {
        if (n >= res + bit) {
            n -= res + bit;
            res = (res >> 1) + bit;
        }
        else {
            res >>= 1;
        }
        bit >>= 2;
    }

    return res;
}

} // namespace kwm_t::math

#endif // KWM_T_MATH_INT128_INTEGER_SQRT128_HPP
