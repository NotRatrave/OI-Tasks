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

void solve() {
    int seed; cin >> seed;
    mt19937 rng(seed);

    auto rnd = [&](int l, int r) {
        return uniform_int_distribution<int>(l, r)(rng);
    };
    int N = rnd(2, 10);
    int S = rnd(1, N);
    cout << N << ' ' << S << "\n";
    for (int i = 0; i < N - 1; ++i) {
        cout << rnd(0, 6) << ' ' << rnd(0, 6) << "\n";
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
