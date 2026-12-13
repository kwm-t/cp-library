
/**
 * @file floor_sum.hpp
 * @brief Floor Sum
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/math/mint/floor_sum.hpp
 */
#ifndef KWM_T_MATH_MINT_FLOOR_SUM_HPP
#define KWM_T_MATH_FLOOR_SUKWM_T_MATH_MINT_FLOOR_SUM_HPPM_HPP

#include <algorithm>
#include <cassert>

#include "../../base/int128_compat.hpp"

namespace kwm_t::math::mint {

/**
 * @brief Floor Sum を法 Mint::mod() で計算する。
 *
 * sum_{i=0}^{n-1} floor((a * i + b) / m)
 *
 * 典型用途:
 *  - 整数列の床関数の総和
 *  - 格子点の個数え上げ
 *
 * 計算量:
 *  - O(log m)
 *
 * @tparam Mint 剰余演算を行う型
 *
 * @param n 総和の項数
 * @param m 分母
 * @param a 係数
 * @param b 定数項
 * @return 総和を Mint::mod() で割った余り
 *
 * 制約 / 注意:
 *  - n >= 0
 *  - m > 0
 *  - a >= 0
 *  - b >= 0
 *  - 中間計算が int128 の範囲に収まること
 *  - Mint は static mod() を持つこと
 *
 * 使用例:
 *  using mint = atcoder::modint998244353;
 *  mint ans = kwm_t::math::floor_sum<mint>(n, m, a, b);
 *
 * verified:
 *  https://atcoder.jp/contests/abc488/submissions/81472025
 */
template <class Mint>
Mint floor_sum(long long n, long long m, long long a, long long b) {
    assert(n >= 0);
    assert(m > 0);
    assert(a >= 0);
    assert(b >= 0);

    int128 nn = n;
    int128 mm = m;
    int128 aa = a;
    int128 bb = b;

    Mint ans = 0;
    const Mint inv2 = Mint(2).inv();

    while (true) {
        if (aa >= mm) {
            int128 x = aa / mm;
            aa %= mm;

            Mint t = Mint(static_cast<long long>(nn % Mint::mod()));
            Mint tri = t
                * Mint(static_cast<long long>((nn - 1) % Mint::mod()))
                * inv2;

            ans += Mint(static_cast<long long>(x % Mint::mod())) * tri;
        }

        if (bb >= mm) {
            int128 x = bb / mm;
            bb %= mm;

            ans += Mint(static_cast<long long>(x % Mint::mod()))
                * Mint(static_cast<long long>(nn % Mint::mod()));
        }

        int128 y = aa * nn + bb;
        if (y < mm) break;

        nn = y / mm;
        bb = y % mm;
        std::swap(mm, aa);
    }

    return ans;
}

} // namespace kwm_t::math::mint

#endif // KWM_T_MATH_MINT_FLOOR_SUM_HPP
