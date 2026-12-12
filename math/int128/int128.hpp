/**
 * @file int128.hpp
 * @brief MSVC環境用の128bit符号付き整数型
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/math/int128/int128.hpp
 */
#ifndef KWM_T_MATH_INT128_INT128_HPP
#define KWM_T_MATH_INT128_INT128_HPP

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>

namespace kwm_t::math {

/**
 * @brief 128bit符号付き整数
 *
 * 典型用途:
 *  MSVC環境で __int128 相当の整数演算を行う。
 *
 * 計算量:
 *  - 加減算・比較・ビットシフト: O(1)
 *  - 乗算: O(1)
 *  - 除算・剰余: O(128)
 *  - 文字列変換: O(128^2) を上限とする。
 *
 * 制約 / 注意:
 *  - 2の補数表現を使用する。
 *  - 128bitの範囲を超える演算は剰余 2^128 で扱う。
 *  - 除数に0を指定しないこと。
 *  - 右シフトは符号拡張を行う。負数の右シフト結果は算術右シフト。
 *
 * 使用例:
 *  kwm_t::math::int128::Int128 x = 1;
 *  x <<= 100;
 *
 * verified:
 *  https://atcoder.jp/contests/abc488/submissions/81465450
 */
class Int128 {
private:
    using ull = std::uint64_t;

    ull hi = 0;
    ull lo = 0;

    static bool negative(const Int128& x) {
        return (x.hi >> 63) != 0;
    }

    static int compare_unsigned(const Int128& a, const Int128& b) {
        if (a.hi != b.hi) return a.hi < b.hi ? -1 : 1;
        if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
        return 0;
    }

    static Int128 negate(const Int128& x) {
        Int128 res;
        res.hi = ~x.hi;
        res.lo = ~x.lo + 1;
        if (res.lo == 0) ++res.hi;
        return res;
    }

    static Int128 abs_unsigned(const Int128& x) {
        return negative(x) ? negate(x) : x;
    }

    static std::pair<ull, ull> multiply_64(ull a, ull b) {
        const ull a0 = static_cast<std::uint32_t>(a);
        const ull a1 = a >> 32;
        const ull b0 = static_cast<std::uint32_t>(b);
        const ull b1 = b >> 32;

        ull t = a0 * b0;
        const ull w0 = static_cast<std::uint32_t>(t);
        ull k = t >> 32;

        t = a1 * b0 + k;
        const ull w1 = static_cast<std::uint32_t>(t);
        const ull w2 = t >> 32;

        t = a0 * b1 + w1;

        const ull low = (t << 32) | w0;
        const ull high = a1 * b1 + w2 + (t >> 32);

        return { high, low };
    }

    static void divmod_unsigned(
        const Int128& a,
        const Int128& b,
        Int128& q,
        Int128& r
    ) {
        q = 0;
        r = 0;

        for (int i = 127; i >= 0; --i) {
            const bool carry = (r.hi >> 63) != 0;

            r.hi = (r.hi << 1) | (r.lo >> 63);
            r.lo <<= 1;

            const bool bit = i >= 64
                ? ((a.hi >> (i - 64)) & 1)
                : ((a.lo >> i) & 1);

            r.lo |= static_cast<ull>(bit);

            if (carry || compare_unsigned(r, b) >= 0) {
                r -= b;

                if (i >= 64) {
                    q.hi |= ull(1) << (i - 64);
                }
                else {
                    q.lo |= ull(1) << i;
                }
            }
        }
    }

public:
    Int128() = default;

    template <
        typename T,
        typename = std::enable_if_t<
            std::is_integral_v<T> && (sizeof(T) <= 8)
        >
    >
    Int128(T x) {
        lo = static_cast<ull>(x);

        if constexpr (std::is_signed_v<T>) {
            hi = x < 0 ? ~ull(0) : 0;
        }
    }

    // 加減算

    Int128& operator+=(const Int128& x) {
        const ull old = lo;
        lo += x.lo;
        hi += x.hi + (lo < old);
        return *this;
    }

    Int128& operator-=(const Int128& x) {
        const ull old = lo;
        lo -= x.lo;
        hi -= x.hi + (old < x.lo);
        return *this;
    }

    friend Int128 operator+(Int128 a, const Int128& b) {
        return a += b;
    }

    friend Int128 operator-(Int128 a, const Int128& b) {
        return a -= b;
    }

    Int128 operator+() const {
        return *this;
    }

    Int128 operator-() const {
        return negate(*this);
    }

    // 乗算

    Int128& operator*=(const Int128& x) {
        const auto [h, l] = multiply_64(lo, x.lo);
        hi = h + hi * x.lo + lo * x.hi;
        lo = l;
        return *this;
    }

    friend Int128 operator*(Int128 a, const Int128& b) {
        return a *= b;
    }

    // 除算・剰余

    Int128& operator/=(const Int128& x) {
        const bool neg = negative(*this) != negative(x);

        Int128 q, r;
        divmod_unsigned(abs_unsigned(*this), abs_unsigned(x), q, r);

        *this = neg ? -q : q;
        return *this;
    }

    Int128& operator%=(const Int128& x) {
        const bool neg = negative(*this);

        Int128 q, r;
        divmod_unsigned(abs_unsigned(*this), abs_unsigned(x), q, r);

        *this = neg ? -r : r;
        return *this;
    }

    friend Int128 operator/(Int128 a, const Int128& b) {
        return a /= b;
    }

    friend Int128 operator%(Int128 a, const Int128& b) {
        return a %= b;
    }

    // 比較

    friend bool operator==(const Int128& a, const Int128& b) {
        return a.hi == b.hi && a.lo == b.lo;
    }

    friend bool operator!=(const Int128& a, const Int128& b) {
        return !(a == b);
    }

    friend bool operator<(const Int128& a, const Int128& b) {
        if (negative(a) != negative(b)) return negative(a);
        return compare_unsigned(a, b) < 0;
    }

    friend bool operator>(const Int128& a, const Int128& b) {
        return b < a;
    }

    friend bool operator<=(const Int128& a, const Int128& b) {
        return !(b < a);
    }

    friend bool operator>=(const Int128& a, const Int128& b) {
        return !(a < b);
    }

    // インクリメント・デクリメント

    Int128& operator++() {
        return *this += 1;
    }

    Int128 operator++(int) {
        Int128 res = *this;
        ++*this;
        return res;
    }

    Int128& operator--() {
        return *this -= 1;
    }

    Int128 operator--(int) {
        Int128 res = *this;
        --*this;
        return res;
    }

    // 変換

    explicit operator bool() const {
        return hi != 0 || lo != 0;
    }

    explicit operator long long() const {
        return static_cast<long long>(lo);
    }

    explicit operator unsigned long long() const {
        return lo;
    }

    // 文字列変換

    std::string to_string() const {
        if (*this == 0) return "0";

        const bool neg = negative(*this);
        Int128 x = abs_unsigned(*this);

        std::string s;

        while (x != 0) {
            Int128 q, r;
            divmod_unsigned(x, Int128(10), q, r);
            s.push_back(static_cast<char>('0' + r.lo));
            x = q;
        }

        if (neg) s.push_back('-');

        std::reverse(s.begin(), s.end());
        return s;
    }

    friend std::ostream& operator<<(std::ostream& os, const Int128& x) {
        return os << x.to_string();
    }

    friend std::istream& operator>>(std::istream& is, Int128& x) {
        std::string s;
        is >> s;

        if (!is) return is;
        if (s.empty()) {
            is.setstate(std::ios::failbit);
            return is;
        }

        bool neg = false;
        std::size_t i = 0;

        if (s[i] == '+' || s[i] == '-') {
            neg = s[i] == '-';
            ++i;
        }

        if (i == s.size()) {
            is.setstate(std::ios::failbit);
            return is;
        }

        Int128 res = 0;

        for (; i < s.size(); ++i) {
            if (s[i] < '0' || s[i] > '9') {
                is.setstate(std::ios::failbit);
                return is;
            }
            res = res * 10 + (s[i] - '0');
        }

        x = neg ? -res : res;
        return is;
    }

    // ビットシフト

    Int128& operator<<=(int n) {
        if (n <= 0) return *this;
        if (n >= 128) {
            hi = 0;
            lo = 0;
        }
        else if (n >= 64) {
            hi = lo << (n - 64);
            lo = 0;
        }
        else {
            hi = (hi << n) | (lo >> (64 - n));
            lo <<= n;
        }
        return *this;
    }

    Int128& operator>>=(int n) {
        if (n <= 0) return *this;
        if (n >= 128) {
            const ull fill = negative(*this) ? ~ull(0) : 0;
            hi = fill;
            lo = fill;
        }
        else if (n >= 64) {
            lo = static_cast<ull>(
                static_cast<long long>(hi) >> (n - 64)
            );
            hi = negative(*this) ? ~ull(0) : 0;
        }
        else {
            lo = (lo >> n) | (hi << (64 - n));
            hi = static_cast<ull>(
                static_cast<long long>(hi) >> n
            );
        }
        return *this;
    }

    friend Int128 operator<<(Int128 a, int n) {
        return a <<= n;
    }

    friend Int128 operator>>(Int128 a, int n) {
        return a >>= n;
    }
};

/**
 * @brief 最大公約数
 *
 * 計算量:
 *  O(log min(|a|, |b|)) 回の剰余演算。
 *
 * 制約 / 注意:
 *  - 128bitの最小値の絶対値は符号付き128bitに表現できない。
 *
 * verified:
 *  未verified
 */
inline Int128 gcd(Int128 a, Int128 b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;

    while (b != 0) {
        Int128 r = a % b;
        a = b;
        b = r;
    }
    return a;
}

/**
 * @brief 最小公倍数
 *
 * 計算量:
 *  O(log min(|a|, |b|)) 回の剰余演算。
 *
 * 制約 / 注意:
 *  - 結果が128bit符号付き整数の範囲に収まること。
 *
 * verified:
 *  未verified
 */
inline Int128 lcm(Int128 a, Int128 b) {
    if (a == 0 || b == 0) return 0;
    return (a / gcd(a, b)) * b;
}

/**
 * @brief 絶対値
 *
 * 制約 / 注意:
 *  - 128bitの最小値の絶対値は符号付き128bitに表現できない。
 *
 * verified:
 *  未verified
 */
inline Int128 abs(Int128 x) {
    return x < 0 ? -x : x;
}

/**
 * @brief 2つの値の最小値
 *
 * verified:
 *  未verified
 */
inline Int128 min(Int128 a, Int128 b) {
    return a < b ? a : b;
}

/**
 * @brief 2つの値の最大値
 *
 * verified:
 *  未verified
 */
inline Int128 max(Int128 a, Int128 b) {
    return a < b ? b : a;
}

} // namespace kwm_t::math::int128

#endif // KWM_T_MATH_INT128_INT128_HPP
