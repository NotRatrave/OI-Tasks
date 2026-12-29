#include <bits/stdc++.h>
using namespace std;

#define pb push_back

const int MAXN = 200067;

int n, ans = 1;
string a;
vector<int> mask(MAXN, 0);

bool possible(int length) {
	vector<bool> dp(MAXN, false); dp[0] = true;
	unordered_map<int, bool> allowed;
	for (int i = length; i <= n; ++i) {
		if (dp[i - length] == true) allowed[mask[i - length]] = true;
		if (allowed[mask[i]]) dp[i] = true;
		for (int letter = 0; letter <= 25; ++letter) {
			if (allowed[mask[i] ^ (1 << letter)]) dp[i] = true;
		}
	}
	return dp[n];
}

void reconstruct(int length) {
	vector<int> dp(MAXN, -1); dp[0] = 0;
	unordered_map<int, int> allowed;
	for (int i = length; i <= n; ++i) {
		if (dp[i - length] != -1) allowed[mask[i - length]] = i - length + 1;
		if (allowed[mask[i]] != 0) dp[i] = allowed[mask[i]] - 1;
		for (int letter = 0; letter <= 25; ++letter) {
			if (allowed[mask[i] ^ (1 << letter)] != 0) dp[i] = allowed[mask[i] ^ (1 << letter)] - 1;
		}
	}
	vector<pair<int, int>> ansList;
	int i = n;
	while (i > 1) {
		ansList.pb({dp[i] + 1, i});
		i = dp[i];
	}
	cout << "\n" << ansList.size() << "\n";
	for (int j = ansList.size() - 1; j >= 0; --j) {
		auto [a, b] = ansList[j];
		cout << a << ' ' << b << "\n";
	}
}

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cin >> n >> a;
	for (int i = 1; i <= n; ++i) {
		mask[i] = mask[i - 1] ^ (1 << (a[i - 1] - 'a'));
	}

	int L = 1, R = n;
	while (L <= R) {
		int M = (L + R) / 2;
		if (possible(M)) {
			ans = M;
			L = M + 1;
		}
		else R = M - 1;
	}
	cout << ans;
	reconstruct(ans);
}