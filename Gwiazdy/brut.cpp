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

int N, S; 

struct cost {
    int l, r;
};

void solve() {
    cin >> N >> S;
    vector<cost> costs(N - 1);
    for (int i = 0; i < N - 1; ++i) {
        cin >> costs[i].l >> costs[i].r;
    }

    if (N > 10) {
        cout << 0 << "\n";
        for (int i = 0; i < N; ++i) cout << i + 1 << ' ';
        return;
    }

    ll bestCost = 1e18 + 6676767;
    vi bestPermutation(N, -76);
    vi permutation(N);
    for (int i = 0; i <= N; ++i) permutation[i] = i + 1;
    do {
        if (permutation[0] != S) continue;
        int last = S;
        ll totalCost = 0;
        for (int i = 1; i < N; ++i) {
            if (permutation[i] < last) totalCost += costs[i - 1].l;
            else totalCost += costs[i - 1].r;
            last = permutation[i];
        }
        if (totalCost < bestCost) {
            for (int i = 0; i < N; ++i) bestPermutation[i] = permutation[i];
            bestCost = totalCost;
        }
        //cout << totalCost << ' ';
    } while(next_permutation(all(permutation)));
    cout << bestCost << "\n";
    for (auto ligma : bestPermutation) cout << ligma << ' ';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
