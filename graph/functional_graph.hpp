/**
 * @file functional_graph.hpp
 * @brief Functional Graph
 * @author kwm_t
 * @see https://github.com/kwm-t/cp-library/blob/main/graph/functional_graph.hpp
 */
#ifndef KWM_T_GRAPH_FUNCTIONAL_GRAPH_HPP
#define KWM_T_GRAPH_FUNCTIONAL_GRAPH_HPP

#include <vector>
#include <queue>
#include <algorithm>

 /**
  * @brief Functional Graph（各頂点の出次数1）
  *
  * vector<int> to を受け取り、コンストラクタで全構築する immutable 設計。
  *
  * 機能:
  *  - 連結成分（= 同じcycleに流れ込む）
  *  - サイクル一覧
  *  - サイクルサイズ
  *  - サイクル内位置
  *  - サイクルまでの距離
  *  - サイクルを根とする森の情報
  *  - 木の走査順序（bottom-up / top-down）
  *  - k回遷移 (doubling)
  *
  * 計算量:
  *  - 構築: O(N log N)
  *  - クエリ: O(log N)
  *
  * @param to 各頂点の遷移先 (0-indexed)
  *
  * 制約 / 注意:
  *  - 0 <= to[i] < N
  *  - 各頂点の出次数は必ず1
  *  - jump の k は非負整数
  *
  * verified:
  *  https://atcoder.jp/contests/awc0030/submissions/74245105
  *  https://atcoder.jp/contests/awc0209/submissions/81093664
  */
namespace kwm_t::graph {

class FunctionalGraph {
private:
	int n;
	std::vector<int> to;
	std::vector<std::vector<int>> rev;

	std::vector<int> comp;
	std::vector<int> depth;
	std::vector<int> pos;
	std::vector<int> cycleSize;
	std::vector<int> rootVertex;

	std::vector<std::vector<int>> cycleList;

	std::vector<int> bottomUp;
	std::vector<int> topDown;

	static constexpr int LOG = 63;
	std::vector<std::vector<int>> up;

	void build_rev() {
		rev.assign(n, {});
		for (int i = 0; i < n; ++i) {
			rev[to[i]].push_back(i);
		}
	}

	void build() {
		comp.assign(n, -1);
		depth.assign(n, -1);
		pos.assign(n, -1);
		rootVertex.assign(n, -1);

		cycleSize.clear();
		cycleList.clear();

		std::vector<int> state(n, 0);
		int cid = 0;

		// サイクル検出
		for (int i = 0; i < n; ++i) {
			if (state[i]) continue;

			int v = i;
			std::vector<int> path;

			while (state[v] == 0) {
				state[v] = 1;
				path.push_back(v);
				v = to[v];
			}

			if (state[v] == 1) {
				std::vector<int> cyc;

				for (int j = (int)path.size() - 1; j >= 0; --j) {
					cyc.push_back(path[j]);
					if (path[j] == v) break;
				}

				std::reverse(cyc.begin(), cyc.end());

				int sz = (int)cyc.size();
				cycleSize.push_back(sz);
				cycleList.push_back(cyc);

				// サイクル頂点を根として登録
				for (int j = 0; j < sz; ++j) {
					int x = cyc[j];
					comp[x] = cid;
					depth[x] = 0;
					pos[x] = j;
					rootVertex[x] = x;
				}

				// サイクルから木部分へ BFS
				std::queue<int> q;
				for (int x : cyc) q.push(x);

				while (!q.empty()) {
					int cur = q.front();
					q.pop();

					for (int nx : rev[cur]) {
						if (comp[nx] != -1) continue;

						comp[nx] = cid;
						depth[nx] = depth[cur] + 1;
						rootVertex[nx] = rootVertex[cur];

						q.push(nx);
					}
				}

				++cid;
			}

			for (int x : path) state[x] = 2;
		}

		// 木部分の走査順序を構築
		// Kahn法により、葉からサイクル方向の順序を得る
		std::vector<int> indeg(n, 0);
		for (int v = 0; v < n; ++v) {
			++indeg[to[v]];
		}

		bottomUp.clear();
		std::queue<int> q;

		for (int v = 0; v < n; ++v) {
			if (indeg[v] == 0) q.push(v);
		}

		while (!q.empty()) {
			int v = q.front();
			q.pop();

			bottomUp.push_back(v);

			int p = to[v];
			if (--indeg[p] == 0) {
				q.push(p);
			}
		}

		// 逆順にすればサイクルから葉方向
		topDown = bottomUp;
		std::reverse(topDown.begin(), topDown.end());

		// Doubling
		up.assign(LOG, std::vector<int>(n));

		for (int i = 0; i < n; ++i) {
			up[0][i] = to[i];
		}

		for (int k = 1; k < LOG; ++k) {
			for (int i = 0; i < n; ++i) {
				up[k][i] = up[k - 1][up[k - 1][i]];
			}
		}
	}

public:
	explicit FunctionalGraph(const std::vector<int>& to)
		: n((int)to.size()), to(to) {
		build_rev();
		build();
	}

	// k回遷移
	int jump(int v, long long k) const {
		for (int i = 0; i < LOG; ++i) {
			if (k & (1LL << i)) {
				v = up[i][v];
			}
		}
		return v;
	}

	// 次の頂点
	int next(int v) const {
		return to[v];
	}

	// 同じ連結成分
	bool same_component(int a, int b) const {
		return comp[a] == comp[b];
	}

	// 連結成分ID
	int component(int v) const {
		return comp[v];
	}

	// サイクル一覧
	// 各サイクルは遷移方向の順序
	const std::vector<std::vector<int>>& cycles() const {
		return cycleList;
	}

	// サイクルサイズ
	int get_cycle_size(int v) const {
		return cycleSize[comp[v]];
	}

	// サイクルまでの距離
	int dist_to_cycle(int v) const {
		return depth[v];
	}

	// サイクル上か
	bool on_cycle(int v) const {
		return depth[v] == 0;
	}

	// サイクル内位置（サイクル外は -1）
	int cycle_pos(int v) const {
		return pos[v];
	}

	// 最初に到達するサイクル頂点
	int root(int v) const {
		return rootVertex[v];
	}

	// 葉からサイクル方向への走査順序
	// サイクル上の頂点は含まない
	const std::vector<int>& bottom_up_order() const {
		return bottomUp;
	}

	// サイクルから葉方向への走査順序
	// サイクル上の頂点は含まない
	const std::vector<int>& top_down_order() const {
		return topDown;
	}
};

}

#endif // KWM_T_GRAPH_FUNCTIONAL_GRAPH_HPP