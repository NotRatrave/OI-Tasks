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

bool maxPair(pii x, pii y) {
    if (x.first < y.first) return 0;
    if (x.first > y.first) return 1;
    if (x.second > y.second) return 0;
    else return 1;
}

int N, Q;
vi A;

void solve() {
    cin >> N;
    A.resize(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    cin >> Q;
    while (Q--) {
        int k; cin >> k;
        deque<pii> q;
        q.push_front({0, A[0]});
        vi dp(N, -1);
        dp[0] = 0;
        for (int i = 1; i < N; ++i) {
            dp[i] = q.front().first + (q.front().second <= A[i]);
            while (true) {
                if (!maxPair({dp[i], A[i]}, q.back())) {
                    q.pop_back();
                } else {
                    q.push_back({dp[i], A[i]});
                    break;
                }
            }
            if (i >= k) {
                if (q.front().first == dp[i - k] && q.front().second == A[i - k]) q.pop_front();
            }
        }
        cout << dp[N - 1] << "\n";
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
