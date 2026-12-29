#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>; 
using pll = pair<ll, ll>;

#define pb push_back

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);

	ll n, k; cin >> n >> k;
	multiset<pll> m;
	ll sum = 0;
	for (int i = 0; i < n; ++i) {
		ll t; cin >> t;
		sum += t;
		m.insert({t, i});
	}
	if (sum > n * k) {
		cout << "NIE";
		return 0;
	}

	vector<vector<ll>> a(n);
	int x = 0;
	while (!m.empty()) {
		if (m.begin() -> first > k) {
			cout << "NIE";
			return 0;
		}
		if (m.begin() -> first == k) {
			a[x].pb(1);
			a[x].pb((m.begin() -> second) + 1);
			a[x].pb(k);
			m.erase(m.begin());
		} else {
			 if (m.size() == 1) {
                a[x].pb(1);
				a[x].pb((m.begin() -> second) + 1);
				a[x].pb(m.begin() -> first);
				m.erase(m.begin());
            } else {
				a[x].pb(2);
				a[x].pb((m.begin() -> second) + 1);
				a[x].pb(m.begin() -> first);
				auto [v, y] = *m.begin();
				auto [z, w] = *m.rbegin();
				a[x].pb((m.rbegin() -> second) + 1);
				a[x].pb(min(k - v, z));
				m.erase(m.begin());
				m.erase(prev(m.end()));
				if (z + v > k) m.insert({z - k + v, w});
			}

		}
		x++;
	}
	while (x < n) {
		a[x].pb(0);
		x++;
	}
	cout << "TAK" << "\n";
	for (int i = 0; i < a.size(); ++i) {
		for (int j = 0; j < a[i].size(); ++j) {
			cout << a[i][j] << ' ';
		}
		cout << "\n";
	}
}