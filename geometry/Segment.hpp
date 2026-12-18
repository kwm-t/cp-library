/**
 * @file segment.hpp
 * @brief 線分
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/geometry/segment.hpp
 */
#ifndef KWM_T_GEOMETRY_SEGMENT_HPP
#define KWM_T_GEOMETRY_SEGMENT_HPP

#include <tuple>
#include <vector>
#include <numeric>
#include <type_traits>
#include <cstdlib>

 #include "point.hpp"

/**
 * @brief Line utilities (integer normalized form)
 *
 * 直線を
 *
 *      ax + by + c = 0
 *
 * の整数正規形で扱う。
 *
 * 正規化条件:
 *   gcd(|a|,|b|,|c|) = 1
 *   a > 0  または
 *   a = 0 かつ b > 0
 *   a = b = 0 の場合は c >= 0
 *
 * 同一直線なら必ず同じ (a,b,c) を返す。  
 */

namespace kwm_t::geometry {

/**
 * @brief 直線を正規化する
 *
 * ax + by + c = 0 を正規化して返す。
 *
 * @tparam T 整数型
 *
 * @param a,b,c 直線係数
 *
 * @return 正規化後の (a,b,c)
 */
template<class T>
inline std::tuple<T, T, T>
normalize_line(T a, T b, T c) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	T g = std::gcd(std::abs(a),
		std::gcd(std::abs(b), std::abs(c)));

	if (g != 0) {
		a /= g;
		b /= g;
		c /= g;
	}

	if (a < 0 || (a == 0 && b < 0) || (a == 0 && b == 0 && c < 0)) {
		a = -a;
		b = -b;
		c = -c;
	}

	return { a, b, c };
}

/**
 * @brief 2点を通る直線（正規化）
 */
template<class T>
inline std::tuple<T, T, T>
line_from_points(const Point<T>& p1, const Point<T>& p2) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	T a = p2.y - p1.y;
	T b = p1.x - p2.x;
	T c = p1.y * p2.x - p1.x * p2.y;

	return normalize_line(a, b, c);
}

/**
 * @brief 2点を結ぶ線分の垂直二等分線（正規化）
 *
 * p1 != p2 を仮定。
 * verify
 *  https://atcoder.jp/contests/abc467/submissions/77650914
 */
template<class T>
inline std::tuple<T, T, T>
perpendicular_bisector(const Point<T>& p1, const Point<T>& p2) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	T dx = p2.x - p1.x;
	T dy = p2.y - p1.y;

	return normalize_line(
		dx * 2,
		dy * 2,
		-(dx * (p1.x + p2.x) + dy * (p1.y + p2.y))
	);
}

/**
 * @brief 2直線が交点を持つか判定
 *
 * @tparam IncludeCoincident
 *   true  : 同一直線も true
 *   false : 一意な交点を持つ場合のみ true
 *
 * 正規化済みである必要はない。
 *
 * verify
 *  https://atcoder.jp/contests/abc467/submissions/77650914
 */
template<bool IncludeCoincident = true, class T>
inline bool
has_intersection(const std::tuple<T, T, T>& l1,
	const std::tuple<T, T, T>& l2) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	const auto& [a1, b1, c1] = l1;
	const auto& [a2, b2, c2] = l2;

	const T det = a1 * b2 - a2 * b1;

	if (det != 0) return true;

	if constexpr (!IncludeCoincident) {
		return false;
	}

	return
		a1 * c2 == a2 * c1 &&
		b1 * c2 == b2 * c1;
}

/**
 * @brief 線分と直線が交点を持つか判定
 *
 * 直線 ax + by + c = 0 と線分 p1-p2 の交差判定。
 * 線分の端点が直線上にある場合も true。
 *
 * @tparam T 整数型
 *
 * @param line 直線の係数 (a,b,c)
 * @param p1 線分の端点
 * @param p2 線分の端点
 *
 * @return 交点を持つ場合 true
 *
 * 計算量:
 *   O(1)
 */
template<class T>
inline bool
has_intersection(
	const std::tuple<T, T, T>& line,
	const Point<T>& p1,
	const Point<T>& p2) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	const auto& [a, b, c] = line;

	const T f1 = a * p1.x + b * p1.y + c;
	const T f2 = a * p2.x + b * p2.y + c;

	return
		(f1 <= 0 && f2 >= 0) ||
		(f1 >= 0 && f2 <= 0);
}

/**
 * @brief 2線分が交点を持つか判定
 *
 * 線分 p1-p2 と q1-q2 の交差判定。
 * 端点での接触や、線分が重なる場合も true。
 *
 * @tparam T 整数型
 *
 * @param p1,p2 1つ目の線分の端点
 * @param q1,q2 2つ目の線分の端点
 *
 * @return 交点を持つ場合 true
 *
 * 計算量:
 *   O(1)
 */
template<class T>
inline bool
has_intersection(
	const Point<T>& p1,
	const Point<T>& p2,
	const Point<T>& q1,
	const Point<T>& q2) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	auto cross = [](const Point<T>& a,
		const Point<T>& b,
		const Point<T>& c) -> T {
		return (b.x - a.x) * (c.y - a.y)
			- (b.y - a.y) * (c.x - a.x);
	};

	T c1 = cross(p1, p2, q1);
	T c2 = cross(p1, p2, q2);
	T c3 = cross(q1, q2, p1);
	T c4 = cross(q1, q2, p2);

	if (c1 == 0 && c2 == 0 && c3 == 0 && c4 == 0) {
		auto overlap = [](T a, T b, T c, T d) {
			if (a > b) std::swap(a, b);
			if (c > d) std::swap(c, d);
			return std::max(a, c) <= std::min(b, d);
		};

		return overlap(p1.x, p2.x, q1.x, q2.x) &&
			overlap(p1.y, p2.y, q1.y, q2.y);
	}

	return
		((c1 <= 0 && c2 >= 0) || (c1 >= 0 && c2 <= 0)) &&
		((c3 <= 0 && c4 >= 0) || (c3 >= 0 && c4 <= 0));
}

/**
 * @brief 全点が同一直線上にあるか判定
 *
 * 点数が 0,1,2 の場合は true を返す。
 *
 * 計算量:
 *   O(N)
 */
template<class T>
inline bool
is_collinear(const std::vector<Point<T>>& points) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	const int n = (int)points.size();

	if (n <= 2) return true;

	int j = -1;

	for (int i = 1; i < n; ++i) {
		if (points[i].x != points[0].x ||
			points[i].y != points[0].y) {
			j = i;
			break;
		}
	}

	// 全点一致
	if (j == -1) return true;

	const auto& p0 = points[0];
	const auto& p1 = points[j];

	T dx = p1.x - p0.x;
	T dy = p1.y - p0.y;

	for (int i = 0; i < n; ++i) {

		T dx2 = points[i].x - p0.x;
		T dy2 = points[i].y - p0.y;

		if (dx * dy2 - dy * dx2 != 0) {
			return false;
		}
	}

	return true;
}

/**
 * @brief 点と線分の最小距離の2乗（分子・分母）
 *
 * 線分 a-b と点 p の最小距離の2乗を分数で返す。
 *
 * 戻り値 {num, den} は num / den を表す。
 * 線分の端点が最短点の場合は den = 1。
 *
 * @tparam T 整数型
 *
 * @param a,b 線分の端点
 * @param p 点
 *
 * @return 最小距離の2乗 {分子, 分母}
 *
 * 計算量:
 *   O(1)
 */
template<class T>
inline std::pair<T, T>
min_dist2_segment_point(
	const Point<T>& a,
	const Point<T>& b,
	const Point<T>& p) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	const Point<T> v = b - a;
	const Point<T> w = p - a;

	const T len2 = v.norm2();
	const T dot = w.dot(v);

	// 線分が点に退化
	if (len2 == 0) {
		return { p.dist(a), 1 };
	}

	// 射影が a より手前
	if (dot <= 0) {
		return { p.dist(a), 1 };
	}

	// 射影が b より先
	if (dot >= len2) {
		return { p.dist(b), 1 };
	}

	// 射影が線分内部
	const T cr = v.cross(w);

	return { cr * cr, len2 };
}

/**
 * @brief 点と線分の最大距離の2乗
 *
 * 線分 a-b と点 p の最大距離の2乗を返す。
 *
 * @tparam T 整数型
 *
 * @param a,b 線分の端点
 * @param p 点
 *
 * @return 最大距離の2乗
 *
 * 計算量:
 *   O(1)
 */
template<class T>
inline T
max_dist2_segment_point(
	const Point<T>& a,
	const Point<T>& b,
	const Point<T>& p) {

	static_assert(std::is_integral_v<T>, "T must be integral");

	return std::max(p.dist(a), p.dist(b));
}

} // namespace kwm_t::geometry

#endif // KWM_T_GEOMETRY_SEGMENT_HPP