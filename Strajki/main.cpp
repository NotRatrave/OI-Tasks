#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

#define pb push_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#else
#define dbg(x) ((void)0)
#endif

int N, M;
vector<vector<int>> A;
vi B;

void solve() {
    cin >> N;
    A.resize(N);
    for (int i = 0; i < N - 1; ++i) {
        int x, y; cin >> x >> y;
        x--; y--;
        A[x].pb(y);
        A[y].pb(x);
    }

    vector<bool> visited(N, 0);
    visited[0] = 1;
    vi preorder(N), parent(N, -1);
    queue<int> q;
    q.push(0); 
    int timer = 0;
    while(!q.empty()) {
        int u = q.front();
        q.pop();
        preorder[u] = timer;
        for (auto v : A[u]) {
            if (visited[v]) continue;
            parent[v] = u;
            visited[v] = 1;
            q.push(v);
        }
        timer++;
    }
    // for (auto ligma : parent) {
    //     cout << ligma << ' ';
    // }
    // cout << "\n";

    cin >> M;
    int ans = 1;
    vector<bool> blocked(N, 0);
    vi sums(N, 0);
    for (int i = 0; i < M; ++i) {
        int x; cin >> x;
        if (x > 0) {
            x--;
            blocked[x] = 1;
            int count;
            if (parent[x] != -1) {
                sums[parent[x]]++;
                count = blocked[parent[x]] + sums[x];
            } else {
                count = sums[x];
            }
            count = A[x].size() - count;
            
            ans += count - 1;
            cout << ans << "\n";
        } else {
            x++;
            x = -x;
            blocked[x] = 0;
            int count;
            if (parent[x] != -1) {
                sums[parent[x]]--;
                count = blocked[parent[x]] + sums[x];
            } else {
                count = sums[x];
            }
            count = A[x].size() - count;

            ans -= count - 1;
            cout << ans << "\n";
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
