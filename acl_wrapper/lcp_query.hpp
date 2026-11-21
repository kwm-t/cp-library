/**
 * @file lcp_query.hpp
 * @brief Suffix Array を用いた LCP Query
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/acl_wrapper/lcp_query.hpp
 */
#ifndef KWM_T_ACL_WRAPPER_LCP_QUERY_HPP
#define KWM_T_ACL_WRAPPER_LCP_QUERY_HPP

#include <algorithm>
#include <cassert>
#include <vector>

#include <atcoder/string>

#include "../datastructure/sparse_table.hpp"

namespace kwm_t::acl_wrapper {

namespace internal {

inline int lcp_query_op(int a, int b) {
    return std::min(a, b);
}

inline int lcp_query_e() {
    return 1 << 30;
}

using LCPQuerySparseTable =
    kwm_t::data_structure::SparseTable<int, lcp_query_op, lcp_query_e>;

} // namespace internal

/**
 * @brief Suffix Array を用いた LCP Query
 *
 * 整数列 A に対して、任意の2つの suffix A[i:], A[j:] の
 * 最長共通接頭辞（LCP）の長さを取得する。
 *
 * 典型用途:
 *   - 文字列・整数列の LCP Query
 *   - 部分列の一致判定
 *   - suffix を利用する文字列アルゴリズム
 *
 * 計算量:
 *   - 構築: O(N log N)
 *   - get: O(1)
 *   - 空間: O(N log N)
 *
 * @param a 対象の整数列
 *
 * 制約 / 注意:
 *   - get(i, j) の i, j は [0, N] の範囲
 *   - i == N または j == N の場合、0 を返す
 *   - i == j の場合、N - i を返す
 *   - Suffix Array の構築に AtCoder Library を使用する
 *
 * 使用例:
 *   std::vector<int> a = {1, 2, 1, 2, 3};
 *   kwm_t::acl_wrapper::LCPQuery lcp(a);
 *   int len = lcp.get(0, 2); // 2
 *
 * verified:
 *   https://atcoder.jp/contests/abc485/submissions/81021214
 */
class LCPQuery {
private:
    int n;
    internal::LCPQuerySparseTable st;

public:
    std::vector<int> sa;
    std::vector<int> rank;

    explicit LCPQuery(const std::vector<int>& a) {
        n = static_cast<int>(a.size());

        sa = atcoder::suffix_array(a);

        rank.resize(n);
        for (int i = 0; i < n; i++) {
            rank[sa[i]] = i;
        }

        std::vector<int> lcp = atcoder::lcp_array(a, sa);
        st.build(lcp);
    }

    /**
     * @brief 2つの suffix の LCP を取得する
     * @param i suffix A[i:] の開始位置
     * @param j suffix A[j:] の開始位置
     * @return LCP の長さ
     */
    int get(int i, int j) const {
        assert(0 <= i && i <= n);
        assert(0 <= j && j <= n);

        if (i == j) return n - i;
        if (i == n || j == n) return 0;

        int l = rank[i];
        int r = rank[j];

        if (l > r) std::swap(l, r);

        return st.prod(l, r);
    }
};

} // namespace kwm_t::acl_wrapper

#endif // KWM_T_ACL_WRAPPER_LCP_QUERY_HPP