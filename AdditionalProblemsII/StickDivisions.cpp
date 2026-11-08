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
	int x, n; cin >> x >> n;

	priority_queue<int, vector<int>, greater<>> pq;
	for(int i = 0; i < n; i++) {
		int x; cin >> x;
		pq.push(x);
	}
	
	ll out = 0;
	while(pq.size() > 1) {
		int x = pq.top(); pq.pop();
		int y = pq.top(); pq.pop();
		out += (x + y);
		pq.push(x + y);
	}
	cout << out << '\n';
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

