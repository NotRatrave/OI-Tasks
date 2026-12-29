#include <bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);

	int n, m; cin >> n >> m;

	vector<pair<int, int>> counters(n);
	for (int i = 0; i < n; ++i) cin >> counters[i].first;
	for (int i = 0; i < n; ++i) cin >> counters[i].second;
	sort(counters.begin(), counters.end(), greater<pair<int, int>>());

	vector<int> currentStates(n);
	for (int i = 0; i < n; ++i) currentStates[i] = counters[i].second;
	vector<multiset<int>> states(m);
	for (int j = 0; j < m; ++j) {
		for (int i = 0; i < n; ++i) {
			int t; cin >> t;
			states[j].insert(t);
		}
	}
	for (int j = 0; j < m; ++j) {
		for (int i = 0; i < n; ++i) {
			auto it = states[j].lower_bound(currentStates[i]);
			if (it == states[j].end()) {
				cout << "NIE";
				return 0;
			}
			currentStates[i] = *it;
			states[j].erase(it);
		}
	}
	long long ans = 0;
	for (int i = 0; i < n; ++i) {
		ans += (long long) (currentStates[i] - counters[i].second) * counters[i].first;
	}
	cout << ans;
}
