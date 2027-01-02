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

    vector<int> directions(N, -67);
    directions[N - 1] = -69;
    ll totalCost = 0;
    if (S == 1) {
        directions[0] = 1;
        totalCost = costs[0].r;
    } else if (S == N) {
        directions[0] = 0;
        totalCost = costs[0].l;
    } else {
        ll costLeft = costs[0].l;
        int firstRightBetterIndex = -1;
        int minDifferenceLeft = 1e9 + 676766, minDifferenceIndexLeft = -1;
        for (int i = 1; i < S; ++i) {
            if (firstRightBetterIndex == -1 && costs[i].r < costs[i].l) firstRightBetterIndex = i;
            if (abs(costs[i].l - costs[i].r) < minDifferenceLeft) {
                minDifferenceLeft = abs(costs[i].l - costs[i].r);
                minDifferenceIndexLeft = i;
            }
        }
        for (int i = 1; i < N - 1; ++i) {
            if (i == minDifferenceIndexLeft && firstRightBetterIndex == -1) {
                    costLeft += costs[i].r;
                    continue;
                }
            costLeft += min(costs[i].l, costs[i].r);
        }

        ll costRight = costs[0].r;
        int firstLeftBetterIndex = -1;
        int minDifferenceRight = 1e9 + 676766, minDifferenceIndexRight = -1;
        for (int i = 1; i <= N - S; ++i) {
            if (firstLeftBetterIndex == -1 && costs[i].l <= costs[i].r) firstLeftBetterIndex = i;
            if (abs(costs[i].l - costs[i].r) < minDifferenceRight) {
                minDifferenceRight = abs(costs[i].l - costs[i].r);
                minDifferenceIndexRight = i;
            }
        }
        for (int i = 1; i < N - 1; ++i) {
            if (i == minDifferenceIndexRight && firstLeftBetterIndex == -1) {
                    costRight += costs[i].l;
                    continue;
                }
            costRight += min(costs[i].l, costs[i].r);
        }
        if (costLeft < costRight) {
            directions[0] = 0;
            totalCost = costs[0].l;
            if (firstRightBetterIndex == -1) {
                directions[minDifferenceIndexLeft] = 1;
                totalCost += costs[minDifferenceIndexLeft].r;
            }
        } else {
            directions[0] = 1;
            totalCost = costs[0].r;
            if (firstLeftBetterIndex == -1) {
                directions[minDifferenceIndexRight] = 0;
                totalCost += costs[minDifferenceIndexRight].l;
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        if (directions[i] == -67) {
            directions[i] = (costs[i].l > costs[i].r);
            totalCost += min(costs[i].l, costs[i].r);
        }
    }

    cout << totalCost << "\n";
    cout << S << ' ';
    deque<int> q, helperQ;
    for (int i = 1; i <= N; ++i) {
        if (i != S) q.pb(i);
    }

    int count = 0;
    for (int i = 0; i < N - 1; ++i) {
        if (directions[i] == 0) {
            if (directions[i + 1] == 0) count++;
            else {
                for (int j = 0; j <= count; ++j) {
                    helperQ.push_back(q.front());
                    q.pop_front();
                }
                for (int j = 0; j <= count; ++j) {
                    cout << helperQ.back() << ' ';
                    helperQ.pop_back();
                }
                count = 0;
            }
        } else {
            if (directions[i + 1] == 1) count++;
            else {
                for (int j = 0; j <= count; ++j) {
                    helperQ.push_back(q.back());
                    q.pop_back();
                }
                for (int j = 0; j <= count; ++j) {
                    cout << helperQ.back() << ' ';
                    helperQ.pop_back();
                }
                count = 0;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
