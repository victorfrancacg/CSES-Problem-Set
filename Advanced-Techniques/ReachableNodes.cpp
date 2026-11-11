#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(x) (x).begin(), (x).end()
#define fastio ios_base::sync_with_stdio(false), cin.tie(nullptr)
#define sz(x) (int)x.size()

/*
	"It is tempting, if the only tool you have is a hammer, to treat everything as if it were a nail."
*/

void solve() {
	int n; cin >> n; int m; cin >> m;
	vector<vector<int>> adj(n);
	vector<int> deg(n);

	vector<bitset<50000>> out(n);

	for(int i = 0; i < m; i++) {
		int a, b; cin >> a >> b; a--; b--;
		adj[b].push_back(a);
		deg[a]++;
	}

	queue<int> f;
	for(int i = 0; i < n; i++) {
		out[i][i] = 1;
		if(!deg[i]) f.push(i);
	}

	while(!f.empty()) {
		auto v = f.front(); f.pop();

		for(auto& viz : adj[v]) {
			deg[viz]--;
			out[viz] |= out[v];
			if(!deg[viz]) {
				f.push(viz);
			}
		}
	}

	for(int i = 0; i < n; i++) {
		cout << out[i].count() << " ";
	}
	cout << '\n';
}

int main() {
    fastio;
    int t = 1;
    //cin >> t;
    while(t--) {
	    solve();
    }

    return 0;
}

