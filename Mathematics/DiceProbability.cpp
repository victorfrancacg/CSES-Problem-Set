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
	int n, a, b; cin >> n >> a >> b;
	vector<double> chance(10 * n + 1, 0.0);
	int lo = 0, hi = 0;
	
	chance[0] = 1.0;

	for(int i = 0; i < n; i++) {
		vector<double> aux(10 * n + 1, 0.0);
		int nhi = hi, nlo = 1000;
		for(int prev = hi; prev >= lo; prev--) {
			for(int face = 1; face <= 6; face++) {
				aux[prev + face] += ((double)1 / 6) * chance[prev];
				nhi = max(nhi, prev + face);
				nlo = min(nlo, prev + face);
			}
		}

		lo = nlo, hi = nhi;
		chance = aux;
	}

	double ans = 0;
	for(int i = a; i <= b; i++) {
		ans += chance[i];
	}

	cout << fixed << setprecision(6) << ans << '\n';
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

