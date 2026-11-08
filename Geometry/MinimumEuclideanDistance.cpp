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
	int n; cin >> n;
	vector<pair<ll, ll>> pt(n);
	
	auto pit = [&](pair<ll, ll> p, pair<ll, ll> q) -> ll {
		ll dx = p.first - q.first, dy = p.second - q.second;

		return dx * dx + dy * dy;
	};

	for(int i = 0; i < n; i++) {
		cin >> pt[i].first >> pt[i].second;
	}

	sort(all(pt));

	ll best = LLONG_MAX;
	set<pair<ll, ll>> s;

	int j = 0;
	for(int i = 0; i < n; i++) {
		auto [x, y] = pt[i];

		while(j < i && (x - pt[j].first) * (x-pt[j].first) >= best) {
			s.erase({pt[j].second, pt[j].first});
			j++;
		}

		ll d = (ll)sqrtl((long double)best) + 1;
	
		auto lo = s.lower_bound({y -d, LLONG_MIN});
		auto hi = s.upper_bound({y + d, LLONG_MAX});
		
		for(auto it = lo; it != hi; ++it) {
			best = min(best, pit({x, y}, {it->second, it->first}));
		}

		s.insert({y, x});
	}

	cout << best << '\n';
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

