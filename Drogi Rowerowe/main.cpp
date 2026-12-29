#include <bits/stdc++.h>
using namespace std;

#define pb push_back
using ll = long long;

void dfs1(int v, vector<vector<int>> &a, vector<bool> &visited, vector<int> &order) {
	visited[v] = 1;
	for (int u : a[v]) {
		if (visited[u]) continue;
		dfs1(u, a, visited, order);
	}
	order.pb(v);
}

void dfs2(int v, vector<vector<int>> &reverseA, vector<bool> &visited, vector<int> &component, int &c) {
	visited[v] = 1;
	component[v] = c;
	for (int u : reverseA[v]) {
		if (visited[u]) continue;
		dfs2(u, reverseA, visited, component, c);
	}
}

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);

	int N, M; cin >> N >> M;
	vector<vector<int>> a(N + 1, vector<int>()), reverseA(N + 1, vector<int>());

	for (int i = 0; i < M; ++i) {
		int x, y; cin >> x >> y;
		a[x].pb(y);
		reverseA[y].pb(x);
	}

	vector<bool> visited(N + 1, 0);
	vector<int> order;
	for (int i = 1; i <= N; ++i) {
		if (visited[i]) continue;
		dfs1(i, a, visited, order);
	}

	// for (int skibidi : order) cout << skibidi << ' ';

	vector<int> component(N + 1, -1);
	fill(visited.begin(), visited.end(), 0);
	int c = 0;
	for (int i = N - 1; i >= 0; --i) {
		if (visited[order[i]]) continue;
		dfs2(order[i], reverseA, visited, component, c);
		c++;
	}
	// cout << "\n";
	// for (int skibidi : component) cout << skibidi << ' ';

	vector<vector<int>> dag(c);
	vector<int> componentSizes(c, 0);
	for (int v = 1; v <= N; ++v) {
		componentSizes[component[v]]++;
		for (int u : a[v]) {
			if (component[v] != component[u]) {
				dag[component[v]].pb(component[u]);
			}
		}
	}
	// cout << "\n";
	// for (int i = 0; i < dag.size(); ++i) {
	// 	cout << i << ':';
	// 	for (int v : dag[i]) cout << v << ' ';
	// 	cout << "\n";
	// }
	// for (int x : componentSizes) cout << x << ' ';
	vector<int> dp(c, -1);
	for (int i = c - 1; i >= 0; --i) {
		dp[i] = componentSizes[i];
		for (int v : dag[i]) {
			dp[i] += dp[v];
		}
	}
	// cout << "\n";
	// for (int v : dp) cout << v << ' ';
	//cout << "\n\n\n";
	for (int i = 1; i <= N; ++i) {
		cout << dp[component[i]] - 1 << "\n";
	}
}