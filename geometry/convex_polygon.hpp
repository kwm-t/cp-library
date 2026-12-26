
/**
 * @file convex_polygon.hpp
 * @brief 凸多角形に対する幾何処理
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/geometry/convex_polygon.hpp
 */
#ifndef KWM_T_GEOMETRY_CONVEX_POLYGON_HPP
#define KWM_T_GEOMETRY_CONVEX_POLYGON_HPP

#include <vector>
#include <utility>
#include <algorithm>
#include <cmath>
#include <limits>
#include "point.hpp"

namespace kwm_t::geometry {

/**
 * @brief 凸多角形に対する各種処理
 *
 * 共通制約:
 *   - 頂点は反時計回り (CCW) に並んでいること
 *   - 連続する3頂点が同一直線上にないこと
 *   - 頂点数は3以上
 *   - 頂点列の開始位置は任意
 *
 * 座標は整数型を想定する。
 * 座標の絶対値が 1e9 以下なら、外積・内積・距離の二乗は
 * long long で計算できる。
 */

/**
 * @brief 外積を long long で計算する。
 */
template <class T>
long long convex_polygon_cross(
    const Point<T>& a,
    const Point<T>& b
) {
    const long long ax = static_cast<long long>(a.x);
    const long long ay = static_cast<long long>(a.y);
    const long long bx = static_cast<long long>(b.x);
    const long long by = static_cast<long long>(b.y);

    return ax * by - ay * bx;
}

/**
 * @brief ベクトル a, b の外積を long long で計算する。
 */
template <class T>
long long convex_polygon_cross(
    const Point<T>& o,
    const Point<T>& a,
    const Point<T>& b
) {
    const long long ax = static_cast<long long>(a.x) - o.x;
    const long long ay = static_cast<long long>(a.y) - o.y;
    const long long bx = static_cast<long long>(b.x) - o.x;
    const long long by = static_cast<long long>(b.y) - o.y;

    return ax * by - ay * bx;
}

/**
 * @brief ベクトル a, b の内積を long long で計算する。
 */
template <class T>
long long convex_polygon_dot(
    const Point<T>& a,
    const Point<T>& b
) {
    return static_cast<long long>(a.x) * b.x
        + static_cast<long long>(a.y) * b.y;
}

/**
 * @brief 2点間の距離の二乗を long long で計算する。
 */
template <class T>
long long convex_polygon_dist2(
    const Point<T>& a,
    const Point<T>& b
) {
    const long long dx = static_cast<long long>(a.x) - b.x;
    const long long dy = static_cast<long long>(a.y) - b.y;

    return dx * dx + dy * dy;
}

/**
 * @brief 線分上に点が存在するか判定する。
 *
 * @tparam T 座標型
 * @param a 線分の始点
 * @param b 線分の終点
 * @param p 判定する点
 * @return 線分上に存在するなら true
 */
template <class T>
bool point_on_segment(
    const Point<T>& a,
    const Point<T>& b,
    const Point<T>& p
) {
    return convex_polygon_cross(a, b, p) == 0
        && convex_polygon_dot(p - a, p - b) <= 0;
}

/**
 * @brief 点と凸多角形の位置関係を判定する。
 *
 * 計算量: O(log N)
 *
 * @tparam T 座標型
 * @param polygon 反時計回りの凸多角形
 * @param p 判定する点
 * @return
 *   -1 : 外部
 *    0 : 境界上
 *    1 : 内部
 */
template <class T>
int point_in_convex_polygon(
    const std::vector<Point<T>>& polygon,
    const Point<T>& p
) {
    const int n = static_cast<int>(polygon.size());

    const Point<T>& o = polygon[0];

    const long long c1 = convex_polygon_cross(o, polygon[1], p);
    const long long c2 = convex_polygon_cross(o, polygon[n - 1], p);

    if (c1 < 0 || c2 > 0) return -1;

    if (c1 == 0) {
        return point_on_segment(o, polygon[1], p) ? 0 : -1;
    }
    if (c2 == 0) {
        return point_on_segment(o, polygon[n - 1], p) ? 0 : -1;
    }

    int l = 1;
    int r = n - 1;

    while (r - l > 1) {
        const int m = (l + r) / 2;

        if (convex_polygon_cross(o, polygon[m], p) >= 0) {
            l = m;
        }
        else {
            r = m;
        }
    }

    const long long cr = convex_polygon_cross(polygon[l], polygon[r], p);

    if (cr < 0) return -1;
    if (cr == 0) return 0;
    return 1;
}

/**
 * @brief 点が凸多角形の内部または境界上にあるか判定する。
 *
 * 計算量: O(log N)
 *
 * @tparam T 座標型
 * @param polygon 反時計回りの凸多角形
 * @param p 判定する点
 * @return 内部または境界上なら true
 */
template <class T>
bool convex_polygon_contains(
    const std::vector<Point<T>>& polygon,
    const Point<T>& p
) {
    return point_in_convex_polygon(polygon, p) >= 0;
}

/**
 * @brief 外部の点から見える辺と接線を求める。
 *
 * 計算量: O(N)
 *
 * @tparam T 座標型
 *
 * @param polygon 反時計回りの凸多角形
 * @param p 多角形の外部の点
 *
 * @return
 *   visible_edges : 見える辺の添字。CCW 順。
 *   tangent_start : 見える辺列の始点の頂点添字。
 *   tangent_end   : 見える辺列の終点の頂点添字。
 *
 * 辺 i は polygon[i] -> polygon[(i+1)%N] を表す。
 *
 * 制約 / 注意:
 *   - p は多角形の厳密な外部にあること
 *   - 接線上にある辺は visible_edges に含めない
 */
struct ConvexPolygonTangents {
    std::vector<int> visible_edges;
    int tangent_start = -1;
    int tangent_end = -1;
};

template <class T>
ConvexPolygonTangents convex_polygon_tangents(
    const std::vector<Point<T>>& polygon,
    const Point<T>& p
) {
    const int n = static_cast<int>(polygon.size());

    std::vector<bool> visible(n);

    for (int i = 0; i < n; ++i) {
        visible[i] =
            convex_polygon_cross(
                polygon[i],
                polygon[(i + 1) % n],
                p
            ) < 0;
    }

    ConvexPolygonTangents res;

    int start = -1;
    int end = -1;

    for (int i = 0; i < n; ++i) {
        if (!visible[i]) continue;

        if (!visible[(i + n - 1) % n]) {
            start = i;
        }
        if (!visible[(i + 1) % n]) {
            end = i;
        }
    }

    if (start == -1) return res;

    res.tangent_start = start;
    res.tangent_end = (end + 1) % n;

    for (int i = start;; i = (i + 1) % n) {
        res.visible_edges.push_back(i);
        if (i == end) break;
    }

    return res;
}

/**
 * @brief 点と線分の距離の二乗を求める。
 *
 * 計算量: O(1)
 *
 * @tparam T 座標型
 * @param a 線分の始点
 * @param b 線分の終点
 * @param p 点
 * @return 距離の二乗
 */
template <class T>
double point_segment_dist2(
    const Point<T>& a,
    const Point<T>& b,
    const Point<T>& p
) {
    const long long dx = static_cast<long long>(b.x) - a.x;
    const long long dy = static_cast<long long>(b.y) - a.y;
    const long long px = static_cast<long long>(p.x) - a.x;
    const long long py = static_cast<long long>(p.y) - a.y;

    const long long len2 = dx * dx + dy * dy;
    const long long dot = px * dx + py * dy;

    if (dot <= 0) {
        return static_cast<double>(px * px + py * py);
    }
    if (dot >= len2) {
        const long long qx = static_cast<long long>(p.x) - b.x;
        const long long qy = static_cast<long long>(p.y) - b.y;
        return static_cast<double>(qx * qx + qy * qy);
    }

    const long long cr = dx * py - dy * px;

    return static_cast<double>(cr) * cr / len2;
}

/**
 * @brief 点と凸多角形の距離の二乗を求める。
 *
 * 点が多角形の内部または境界上にある場合は 0 を返す。
 *
 * 計算量: O(N)
 *
 * @tparam T 座標型
 * @param polygon 反時計回りの凸多角形
 * @param p 点
 * @return 距離の二乗
 */
template <class T>
double convex_polygon_distance2(
    const std::vector<Point<T>>& polygon,
    const Point<T>& p
) {
    if (convex_polygon_contains(polygon, p)) return 0;

    const int n = static_cast<int>(polygon.size());

    double res = std::numeric_limits<double>::infinity();

    for (int i = 0; i < n; ++i) {
        res = std::min(
            res,
            point_segment_dist2(
                polygon[i],
                polygon[(i + 1) % n],
                p
            )
        );
    }

    return res;
}

/**
 * @brief 点と凸多角形の距離を求める。
 *
 * 計算量: O(N)
 *
 * @tparam T 座標型
 * @param polygon 反時計回りの凸多角形
 * @param p 点
 * @return 距離
 */
template <class T>
double convex_polygon_distance(
    const std::vector<Point<T>>& polygon,
    const Point<T>& p
) {
    return std::sqrt(convex_polygon_distance2(polygon, p));
}

/**
 * @brief 凸多角形の頂点との内積の最小値・最大値を求める。
 *
 * 計算量: O(N)
 *
 * @tparam T 座標型
 * @param polygon 反時計回りの凸多角形
 * @param v 内積を取るベクトル
 * @return {最小値, 最大値}
 */
template <class T>
std::pair<long long, long long> convex_polygon_dot_minmax(
    const std::vector<Point<T>>& polygon,
    const Point<T>& v
) {
    long long mn = convex_polygon_dot(polygon[0], v);
    long long mx = mn;

    for (const Point<T>& p : polygon) {
        const long long d = convex_polygon_dot(p, v);
        mn = std::min(mn, d);
        mx = std::max(mx, d);
    }

    return { mn, mx };
}

/**
 * @brief 各辺から最も遠い頂点の添字を求める。
 *
 * 計算量: O(N)
 *
 * @tparam T 座標型
 * @param polygon 反時計回りの凸多角形
 * @return res[i] は辺 i から最も遠い頂点の添字
 *
 * 注意:
 *   同じ距離となる頂点が複数ある場合は、そのうちの一つを返す。
 */
template <class T>
std::vector<int> convex_polygon_farthest_vertices(
    const std::vector<Point<T>>& polygon
) {
    const int n = static_cast<int>(polygon.size());

    std::vector<int> res(n);

    auto area = [&](int i, int j) {
        return convex_polygon_cross(
            polygon[i],
            polygon[(i + 1) % n],
            polygon[j % n]
        );
    };

    int j = 1;

    for (int i = 0; i < n; ++i) {
        j = std::max(j, i + 1);

        while (j + 1 < i + n
            && area(i, j + 1) > area(i, j)) {
            ++j;
        }

        res[i] = j % n;
    }

    return res;
}

/**
 * @brief 凸多角形の直径を求める。
 *
 * 直径は、凸多角形の頂点間距離の最大値。
 *
 * 計算量: O(N)
 *
 * @tparam T 座標型
 *
 * @return
 *   first  : 直径を実現する頂点の添字
 *   second : 直径を実現する頂点の添字
 *   dist2  : 直径の二乗
 */
struct ConvexPolygonDiameter {
    int first = -1;
    int second = -1;
    long long dist2 = 0;
};

template <class T>
ConvexPolygonDiameter convex_polygon_diameter(
    const std::vector<Point<T>>& polygon
) {
    const int n = static_cast<int>(polygon.size());

    ConvexPolygonDiameter res;

    auto area = [&](int i, int j) {
        return convex_polygon_cross(
            polygon[i],
            polygon[(i + 1) % n],
            polygon[j % n]
        );
    };

    auto update = [&](int i, int j) {
        const int a = i % n;
        const int b = j % n;

        const long long d = convex_polygon_dist2(
            polygon[a],
            polygon[b]
        );

        if (d > res.dist2) {
            res.dist2 = d;
            res.first = a;
            res.second = b;
        }
    };

    int j = 1;

    for (int i = 0; i < n; ++i) {
        j = std::max(j, i + 1);

        while (j + 1 < i + n
            && area(i, j + 1) > area(i, j)) {
            ++j;
        }

        update(i, j);
        update(i + 1, j);

        if (j + 1 < i + n
            && area(i, j + 1) == area(i, j)) {
            update(i, j + 1);
            update(i + 1, j + 1);
        }
    }

    return res;
}

/**
 * @brief 凸多角形の幅を求める。
 *
 * 幅は、平行な2直線で凸多角形を挟んだときの
 * 直線間距離の最小値。
 *
 * 計算量: O(N)
 *
 * @tparam T 座標型
 * @param polygon 反時計回りの凸多角形
 * @return 幅
 */
template <class T>
double convex_polygon_width(
    const std::vector<Point<T>>& polygon
) {
    const int n = static_cast<int>(polygon.size());

    auto area = [&](int i, int j) {
        return convex_polygon_cross(
            polygon[i],
            polygon[(i + 1) % n],
            polygon[j % n]
        );
    };

    double res = std::numeric_limits<double>::infinity();

    int j = 1;

    for (int i = 0; i < n; ++i) {
        j = std::max(j, i + 1);

        while (j + 1 < i + n
            && area(i, j + 1) > area(i, j)) {
            ++j;
        }

        const Point<T> edge =
            polygon[(i + 1) % n] - polygon[i];

        const double dx = static_cast<double>(edge.x);
        const double dy = static_cast<double>(edge.y);
        const double len = std::sqrt(dx * dx + dy * dy);

        const double h = static_cast<double>(area(i, j));

        res = std::min(res, h / len);
    }

    return res;
}

} // namespace kwm_t::geometry

#endif // KWM_T_GEOMETRY_CONVEX_POLYGON_HPP
