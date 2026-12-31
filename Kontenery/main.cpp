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

ll N, K;

struct query {
    ll a, l, d;
};

void solve() {
    cin >> N >> K;
    vector<query> queries(K);
    for (int i = 0; i < K; ++i) {
        query ligma; cin >> ligma.a >> ligma.l >> ligma.d;
        queries[i] = ligma;
    }
    int cutoff = 316;
    vector<vector<vi>> ansSmall(cutoff);
    for (int i = 1; i < cutoff; ++i) {
        ansSmall[i].resize(i, vi(N / i + 1, 0));
    }
    vi ansBig(N, 0);
    for (auto &[a, l, d] : queries) {
        a--;
        if (d >= cutoff) {
            for (int i = a; (i - a + 1) / d < l; i += d) {
                ansBig[i]++;
            }
            continue;
        }
        ansSmall[d][a % d][a / d]++;
        if (sz(ansSmall[d][a % d]) > a / d + l) ansSmall[d][a % d][a / d + l]--;
    }
    for (int i = 1; i < cutoff; ++i) {
        for (int j = 0; j < i; ++j) {
            for (int e = 1; e < sz(ansSmall[i][j]); ++e) {
                ansSmall[i][j][e] += ansSmall[i][j][e - 1];
            }
        }
    }
    for (int i = 0; i < N; ++i) {
        int currentAns = 0;
        for (int j = 1; j < cutoff; ++j) {
            currentAns += ansSmall[j][i % j][i / j];
        }
        cout << ansBig[i] + currentAns << ' ';
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
