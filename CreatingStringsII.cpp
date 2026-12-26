#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(x) (x).begin(), (x).end()
#define fastio ios_base::sync_with_stdio(false), cin.tie(nullptr)
#define sz(x) (int)x.size()

/*
	"It is tempting, if the only tool you have is a hammer, to treat everything as if it were a nail."
*/

const ll mod = 1e9 + 7;

ll fast_pow(ll a, ll b) {
	ll res = 1;

	while(b) {
		if(b & 1) res = (res * a) % mod;
		a = (a * a) % mod;
		b >>= 1;
	}

	return res;
}

ll inv_mod(ll a) {
	return fast_pow(a, mod - 2);
}

vector<ll> fat;

void solve() {
	string s; cin >> s;
	map<char, ll> cnt;
	ll n = s.size();
	
	for(int i = 0; i < n; i++) {
		cnt[s[i]]++;
	}
		
	ll out = fat[n];

	for(auto [ch, v] : cnt) {
		out = (out * inv_mod(fat[v])) % mod;
	}
	cout << out << '\n';
}

int main() {
    fastio;
	fat.resize(1e6 + 1);
	fat[0] = 1;
	for(ll i = 1; i <= 1e6; i++) {
		fat[i] = (fat[i-1] * i) % mod;
	}
    int t = 1;
//    cin >> t;
    while(t--) {
	    solve();
    }

    return 0;
}

