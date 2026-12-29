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

ll N, K, C;
vector<ll> divisors;

ll binsearch(ll bad, ll good, auto ok) {
    while (true) {
        ll mid = (good + bad) / 2;

        if (mid == bad) return good;

        if (ok(mid)) good = mid;
        else bad = mid;
    }
}

ll count(ll r) {
    ll ans = r;
    for (ll mask = 1; mask < (1 << divisors.size()); ++mask) {
        int size = 0;
        ll product = 1;
        for (int i = 0; i < divisors.size(); ++i) {
            if (mask & (1 << i)) {
                size++;
                product *= divisors[i];
            }
        }
        if (size % 2 == 0) ans += r / product;
        else ans -= r / product;
        // cout << product << ' ' << size;
        // cout << "\n";
    }
    return ans;
}

void solve() {
    cin >> N >> K >> C;
    for (ll i = 2; i <= N / i; ++i) {
        if (N % i == 0) divisors.pb(i);
        while (N % i == 0) N /= i;
    }
    if (N > 1) divisors.pb(N);
    
    //for (auto d : divisors) cout << d << ' ';
    //cout << "\n";

    auto possible = [&](ll x) {
        return count(x) >= K;
    };
    ll number = binsearch(0, 1e18 + 676767, possible);
    cout << number << ' ';
    int howmany = 1;
    while (howmany < C) {
        number++;
        bool ligma = 1;
        for (auto divisor : divisors) {
            if (number % divisor == 0) ligma = 0;
        }
        if (ligma) {
            howmany++;
            cout << number << ' ';
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    solve();
}
