#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define pb push_back

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);

	int N, M; cin >> N >> M;
	string s; cin >> s;
	vector<bool> a(N);
	for (int i = 0; i < N; ++i) a[i] = (s[i] == '0' ? 0 : 1);

	int d = 1;
	int x = 1;
	while (x <= N) {
		d++;
		x *= 2;
	}

	vector<vector<int>> masks(d + 1, vector<int>((1 << (d)), 0));
	vector<int> count(d + 1, 0);

	for (int i = 0; i < N; ++i) {
		int currentMask = 0;
		for (int j = i; j - i < d && j < N; ++j) {
			currentMask <<= 1;
			if (a[j] == 1) currentMask |= 1;
			masks[j - i + 1][currentMask]++;
			if (masks[j - i + 1][currentMask] == 1)	count[j - i + 1]++;
		}
	}

	auto update = [&](int idx) {
		idx--;
		for (int l = max(0, idx - d); l <= idx; ++l) {
			int currentMask = 0;
			int oldMask = 0;
			for (int i = l; i - l < d && i < N; ++i) {
				currentMask <<= 1;
				oldMask <<= 1;
				if (a[i] == 1) oldMask |= 1;
				if ((a[i] == 1 && i != idx) || (i == idx && a[i] == 0)) currentMask |= 1;
				if (i >= idx) {
					masks[i - l + 1][oldMask]--;
					if (masks[i - l + 1][oldMask] == 0) count[i - l + 1]--;
					masks[i - l + 1][currentMask]++;
					if (masks[i - l + 1][currentMask] == 1) count[i - l + 1]++;
				}
			}
		}
		a[idx] = 1 - a[idx];
	};

	auto ans = [&]() -> int {
		int val = 2;
		for (int i = 1; i < count.size(); ++i) {
			if (count[i] < val) return i;
			val *= 2;
		}
		return -1;
	};

	//for (int x : count) cout << x << ' ';
	cout << ans() << "\n";


	for (int t = 0; t < M; ++t) {
		int idx; cin >> idx;
		update(idx);
		cout << ans();
		//for (int x : count) cout << x << ' ';
		cout << "\n";
	}
}