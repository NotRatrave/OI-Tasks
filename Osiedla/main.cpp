#include <bits/stdc++.h>
using namespace std;

#define pb push_back
using ll = long long;

int N, M; 
vector<pair<int, int>> edges;
vector<vector<pair<int, int>>> graph;
vector<int> dist, low;
vector<int> ans;
int timer = 0;
int bridgesCount = 0;
int componentCount = 0;

void dfs(int u, int edgeIdx) {
	timer++;
	dist[u] = timer;
	low[u] = timer;
	
	for (auto [v, id] : graph[u]) {
		if (id == edgeIdx) continue;
		if (low[v] == -1) dfs(v, id);
		low[u] = min(low[u], low[v]);
		if (low[v] > dist[u]) bridgesCount++;
		if (ans[id] == -1) {
			if (u == edges[id].first) ans[id] = 1;
			else ans[id] = 0;
		}
	}
}

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cin >> N >> M;
	edges.resize(M);
	graph.resize(N);
	dist.resize(N, -1);
	low.resize(N, -1);
	ans.resize(M, -1);
	for (int i = 0; i < M; ++i) {
		int x, y; cin >> x >> y;
		x--;
		y--;
		edges[i] = {x, y};
		graph[x].pb({y, i});
		graph[y].pb({x, i});
	}

	for (int i = 0; i < N; ++i) {
		if (dist[i] == -1) {
			dfs(i, -1);
			componentCount++;
		}
	}
	//cout << bridgesCount;
	cout << bridgesCount + componentCount << "\n";
	for (int i = 0; i < M; ++i) {
		if (ans[i] == 0) cout << "<";
		else cout << ">";
	}
	//cout << "><>>><<";
}