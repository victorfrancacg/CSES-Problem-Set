#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(x) (x).begin(), (x).end()
#define fastio ios_base::sync_with_stdio(false), cin.tie(nullptr)
#define sz(x) (int)x.size()

/*
	"It is tempting, if the only tool you have is a hammer, to treat everything as if it were a nail."
*/

const int INF = 1e9 + 10;

struct dinitz {
	const bool scaling = false;

	int lim;

	struct edge {
		int to, cap, rev, flow;
		bool res;
		edge(int to_, int cap_, int rev_, bool res_) 
			: to(to_), cap(cap_), rev(rev_), flow(0), res(res_) {}
	};

	vector<vector<edge>> g;

	vector<int> lev, beg;
	ll F;

	dinitz(int n) : g(n), F(0) {}

	void add(int a, int b, int c) {
		g[a].emplace_back(b, c, g[b].size(), false);
		g[b].emplace_back(a, 0, g[a].size() - 1, true);
	}

	bool bfs(int s, int t) {
		lev = vector<int>(g.size(), -1); lev[s] = 0;
		beg = vector<int>(g.size(), 0);

		queue<int> q; q.push(s);

		while(q.size()) {
			int u = q.front(); q.pop();

			for(auto& i : g[u]) {
				if(lev[i.to] != -1 or (i.flow == i.cap)) continue;
				if(scaling and i.cap - i.flow < lim) continue;
				lev[i.to] = lev[u] + 1;
				q.push(i.to);
			}
		}

		return lev[t] != -1;
	}

	int dfs(int v, int t , int f = INF) {
		if(!f or v == t) return f;
		for(int& i = beg[v]; i < g[v].size(); i++) {
			auto& e = g[v][i];
			if(lev[e.to] != lev[v] + 1) continue;

			int foi = dfs(e.to, t, min(f, e.cap-e.flow));
			if(!foi) continue;

			e.flow += foi, g[e.to][e.rev].flow -= foi;

			return foi;
		}

		return 0;
	}

	ll max_flow(int s, int t) {
		for(lim = scaling ? (1<<30) : 1; lim; lim /= 2)
			while(bfs(s, t)) while(int ff = dfs(s, t)) F += ff;
		return F;
	}	
};

int n, m;

pair<vector<pair<int, int>>, ll> get_pairs(dinitz& g, int s, int t) {
	ll res = g.max_flow(s, t);

	vector<pair<int, int>> cut;

	for(int i = 0; i < n; i++) {
		for(auto e : g.g[i]) if(e.flow == 1 and !e.res)
			cut.emplace_back(i, e.to);
	}
	
	return {cut, res};
}

void solve() {
	int k; cin >> n >> m >> k;

	dinitz d(n + m + 2);

	for(int i = 0; i < k; i++) {
		ll a, b; cin >> a >> b; a--; b--; b += n;

		d.add(a, b, 1);
	}

	for(int i = 0; i < n; i++) {
		d.add(n + m, i, 1);
	}

	for(int i = 0; i < m; i++) {
		int aux = i + n;
		d.add(aux, n + m + 1, 1);
	}

	auto [cut, mf] = get_pairs(d, n + m, n + m + 1);

	cout << mf << '\n';

	for(auto [u, v] : cut) {
		u++; v++;
		if(u > n) u -= n;
		if(v > n) v -= n;
		cout << u << " " << v << '\n';
	}
}

int main() {
    fastio;
    int t = 1;
//    cin >> t;
    while(t--) {
	    solve();
    }

    return 0;
}

