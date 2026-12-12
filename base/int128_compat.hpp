/**
 * @file int128_compat.hpp
 * @brief コンパイラ間の128bit整数型の差異を吸収する
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/base/int128_compat.hpp
 */
#ifndef KWM_T_BASE_INT128_COMPAT_HPP
#define KWM_T_BASE_INT128_COMPAT_HPP

#include <iostream>

#ifdef _MSC_VER
#include "../math/int128/int128.hpp"
using int128 = kwm_t::math::Int128;
#else
using int128 = __int128;

/**
 * @brief GCC/Clangの__int128をストリーム出力する。
 *
 * verified:
 *  未verified
 */
inline std::ostream& operator<<(std::ostream& dest, int128 value) {
    if (value == 0) return dest << 0;

    if (value < 0) {
        dest << '-';
        value = -value;
    }

    char buffer[128];
    char* p = buffer + sizeof(buffer);

    while (value > 0) {
        *--p = static_cast<char>('0' + value % 10);
        value /= 10;
    }

    return dest.write(p, buffer + sizeof(buffer) - p);
}
#endif

#endif // KWM_T_BASE_INT128_COMPAT_HPP
