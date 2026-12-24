
/**
 * @file subset_sum_linear.hpp
 * @brief O(S) の部分和 DP と復元
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/algorithm/dp/subset_sum_linear.hpp
 */
#ifndef KWM_T_ALGORITHM_DP_SUBSET_SUM_LINEAR_HPP
#define KWM_T_ALGORITHM_DP_SUBSET_SUM_LINEAR_HPP

#include <vector>
#include <algorithm>
#include <cassert>

namespace kwm_t::algorithm::dp {

/**
 * @brief O(S) の subset sum DP
 *
 * 正整数列 a の部分集合で作れる和をすべて列挙する。
 * 各和について、最初に実現可能になった要素数を記録する。
 *
 * @param a 正整数列
 *
 * @return std::vector<int>
 *   dp[s] = s を初めて実現可能にした要素数（1-indexed）
 *   dp[s] = -1 の場合は実現不可能
 *   dp[0] = 0
 *
 * @note
 * - 計算量: O(S)
 * - 空間計算量: O(S)
 * - S は a の総和
 * - 記事の等差数列の開始位置を列挙する手法を使用
 *
 * @warning
 * - a の要素は正整数である必要がある
 * - 要素の総和が int の範囲に収まる必要がある
 *
 * 使用例:
 *   std::vector<int> a = {3, 5, 7};
 *   auto dp = subset_sum_linear(a);
 *   bool ok = (dp[8] != -1);
 *
 * verified:
 *  https://atcoder.jp/contests/ndpc/submissions/81641429
 */
inline std::vector<int> subset_sum_linear(const std::vector<int>& a) {
    int n = static_cast<int>(a.size());
    int total = 0;

    for (int x : a) {
        assert(x > 0);
        total += x;
    }

    std::vector<int> dp(total + 1, -1);
    dp[0] = 0;

    if (n == 0) return dp;

    dp[a[0]] = 1;

    // d = D_i
    std::vector<int> d = { a[0] };
    int sum = a[0];

    for (int i = 1; i < n; ++i) {
        std::vector<int> nd;

        for (int e : d) {
            // 等差数列の開始位置の候補
            int candidates[2] = {
                e + a[i - 1],
                sum + a[i] - e
            };

            for (int x : candidates) {
                // D_i に属する間、a[i-1] ずつ進める
                while (
                    x >= a[i] &&
                    x <= sum + a[i] &&
                    dp[x] == -1 &&
                    dp[x - a[i]] >= 0 &&
                    dp[x - a[i]] <= i
                ) {
                    nd.push_back(x);
                    dp[x] = i + 1;
                    x += a[i - 1];
                }
            }
        }

        d.swap(nd);
        sum += a[i];
    }

    return dp;
}

/**
 * @brief subset sum DP の結果から部分集合を復元
 *
 * subset_sum_linear で得られた dp を使い、
 * target を実現する部分集合のインデックスを復元する。
 *
 * @param target 復元する和
 * @param dp subset_sum_linear の戻り値
 * @param a 元の正整数列
 *
 * @return std::vector<int>
 *   使用した要素のインデックス（昇順）
 *   target が実現不可能な場合は空配列
 *
 * @note
 * - 計算量: O(n)
 * - 空間計算量: O(n)
 * - インデックスは 0-indexed
 *
 * @warning
 * - dp は a に対して計算されたものである必要がある
 *
 * 使用例:
 *   auto dp = subset_sum_linear(a);
 *   auto indices = subset_sum_linear_restore(10, dp, a);
 *
 * verified:
 * 未verified
 */
inline std::vector<int> subset_sum_linear_restore(
    int target,
    const std::vector<int>& dp,
    const std::vector<int>& a
) {
    assert(0 <= target && target < static_cast<int>(dp.size()));

    std::vector<int> res;

    if (dp[target] == -1) return res;

    while (target > 0) {
        int i = dp[target] - 1;

        assert(0 <= i && i < static_cast<int>(a.size()));

        res.push_back(i);
        target -= a[i];

        assert(target >= 0);
        assert(dp[target] >= 0);
        assert(dp[target] < i + 1);
    }

    std::reverse(res.begin(), res.end());
    return res;
}

} // namespace kwm_t::algorithm::dp

#endif // KWM_T_ALGORITHM_DP_SUBSET_SUM_LINEAR_HPP
