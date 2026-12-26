
/**
 * @file pava_l1.hpp
 * @brief L1 isotonic regression using the Pool Adjacent Violators Algorithm.
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/algorithm/pava_l1.hpp
 */
#ifndef KWM_T_ALGORITHM_PAVA_L1_HPP
#define KWM_T_ALGORITHM_PAVA_L1_HPP

#include <algorithm>
#include <cassert>
#include <vector>

namespace kwm_t::algorithm {

/**
 * @brief L1 isotonic regression for multiple sorted sequences.
 *
 * 登録した各数列に定数 shift[i] を加え、
 * 各数列に対して一つの値 x[i] を割り当てる。
 *
 * 次の条件のもとで L1 誤差の総和を最小化する。
 *
 *   minimize sum |a[i][j] + shift[i] - x[i]|
 *   subject to x[0] <= x[1] <= ... .
 *
 * 典型用途:
 * - 複数のソート済み数列に対する L1 isotonic regression
 * - PAVA による単調制約付き L1 最適化
 *
 * 計算量:
 * - add(a): O(|a|)
 * - solve(): O(K^2 log(M + 1) log V)
 * - solve(shift): O(K^2 log(M + 1) log V)
 * - solve(order, shift): O(K^2 log(M + 1) log V)
 *
 * K: 登録した数列の個数
 * M: 全数列の要素数の合計
 * V: マージ時の中央値探索における値の範囲
 *
 * @tparam なし
 *
 * @param a 非減少にソート済みの数列
 * @param shift 各数列に加える定数
 * @param order 数列を処理する順序
 *
 * 制約 / 注意:
 * - add() に渡す数列は非減少にソートされていること。
 * - order は登録済み数列の添字の順列であること。
 * - shift の要素数は登録済み数列の個数と一致すること。
 * - 空の数列も登録可能。
 * - 計算途中の値および目的関数の値は T の範囲内であること。
 * - 中央値探索における hi - lo も T の範囲内であること。
 *
 * 使用例:
 *
 * kwm_t::algorithm::PavaL1 pava;
 * pava.add({1, 3, 5});
 * pava.add({2, 4, 6});
 * pava.add({0, 7, 8});
 *
 * long long ans1 = pava.solve();
 * long long ans2 = pava.solve({0, -2, 3});
 * long long ans3 = pava.solve({2, 0, 1}, {3, 0, -2});
 *
 * verified:
 * https://atcoder.jp/contests/abc490/submissions/81715457
 */
class PavaL1 {
public:
    using T = long long;

private:
    struct Data {
        std::vector<T> a;
        std::vector<T> sum;
    };

    struct Block {
        int l, r;
        int size;
        T median;
    };

    std::vector<Data> data;

    /**
     * @brief Count elements <= x in a sorted sequence.
     */
    static int argub(const std::vector<T>& a, T x) {
        return (int)(
            std::upper_bound(a.begin(), a.end(), x) - a.begin()
        );
    }

    /**
     * @brief Count elements <= x in the specified block.
     */
    int count_le(
        const std::vector<int>& order,
        const std::vector<T>& shift,
        int l, int r, T x
    ) const {
        int ret = 0;

        for (int i = l; i < r; ++i) {
            ret += argub(data[order[i]].a, x - shift[i]);
        }

        return ret;
    }

    /**
     * @brief Calculate the L1 cost of one sequence.
     */
    T cost(int id, T shift, T x) const {
        const auto& a = data[id].a;
        const auto& sum = data[id].sum;

        T y = x - shift;
        int k = argub(a, y);
        int n = (int)a.size();

        return y * k - sum[k]
            + sum[n] - sum[k] - y * (n - k);
    }

    /**
     * @brief Solve using the specified order and shifts.
     */
    T solve_impl(
        const std::vector<int>& order,
        const std::vector<T>& shift
    ) const {
        int n = (int)order.size();

        std::vector<Block> st;
        st.reserve(n);

        for (int i = 0; i < n; ++i) {
            int id = order[i];
            const auto& a = data[id].a;

            if (a.empty()) continue;

            T m = a[(a.size() - 1) / 2] + shift[i];

            int l = i;
            int block_size = (int)a.size();

            while (!st.empty() && st.back().median > m) {
                const Block b = st.back();
                st.pop_back();

                l = b.l;
                block_size += b.size;

                int need = (block_size + 1) / 2;

                T lo = m;
                T hi = b.median;

                if (count_le(order, shift, l, i + 1, lo) >= need) {
                    hi = lo;
                }

                while (hi - lo > 1) {
                    T mid = lo + (hi - lo) / 2;

                    if (count_le(order, shift, l, i + 1, mid) >= need) {
                        hi = mid;
                    }
                    else {
                        lo = mid;
                    }
                }

                m = hi;
            }

            st.push_back({l, i + 1, block_size, m});
        }

        T ret = 0;

        for (const Block& b : st) {
            for (int i = b.l; i < b.r; ++i) {
                ret += cost(order[i], shift[i], b.median);
            }
        }

        return ret;
    }

public:
    /**
     * @brief Get the number of registered sequences.
     */
    int size() const {
        return (int)data.size();
    }

    /**
     * @brief Remove all registered sequences.
     */
    void clear() {
        data.clear();
    }

    /**
     * @brief Register a sorted sequence.
     *
     * @param a Nondecreasing sequence.
     */
    void add(const std::vector<T>& a) {
        assert(std::is_sorted(a.begin(), a.end()));

        Data d;
        d.a = a;
        d.sum.resize(a.size() + 1);

        for (int i = 0; i < (int)a.size(); ++i) {
            d.sum[i + 1] = d.sum[i] + a[i];
        }

        data.push_back(std::move(d));
    }

    /**
     * @brief Solve without shifts, using insertion order.
     *
     * @return Minimum L1 cost.
     */
    T solve() const {
        return solve(std::vector<T>(size(), 0));
    }

    /**
     * @brief Solve with shifts, using insertion order.
     *
     * @param shift Additive shift for each registered sequence.
     * @return Minimum L1 cost.
     */
    T solve(const std::vector<T>& shift) const {
        int n = size();
        assert((int)shift.size() == n);

        std::vector<int> order(n);
        for (int i = 0; i < n; ++i) {
            order[i] = i;
        }

        return solve_impl(order, shift);
    }

    /**
     * @brief Solve with a specified order and shifts.
     *
     * @param order Permutation of registered sequence indices.
     * @param shift Additive shift in the specified order.
     * @return Minimum L1 cost.
     */
    T solve(
        const std::vector<int>& order,
        const std::vector<T>& shift
    ) const {
        int n = size();

        assert((int)order.size() == n);
        assert((int)shift.size() == n);

        std::vector<bool> used(n, false);

        for (int id : order) {
            assert(0 <= id && id < n);
            assert(!used[id]);
            used[id] = true;
        }

        return solve_impl(order, shift);
    }
};

} // namespace kwm_t::algorithm

#endif // KWM_T_ALGORITHM_PAVA_L1_HPP
