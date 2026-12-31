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

int N, K;


void solve() {
    cin >> N >> K;
    vi s(N, 0);
    while (K--) {
        int a, l, d; cin >> a >> l >> d;
        for (int i = a - 1; (i - a + 1) / d < l; i += d) {
            s[i]++;
        }
    }
    for (auto ligma : s) cout << ligma << ' ';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
