#include<bits/stdc++.h>
using namespace std;

#define debug(x) cout << #x" = " << (x) << "\n"
#define pp(x, y) cout << "pp: " << (x) << " " << (y) << "\n"

#define int long long

#define fi first
#define se second
#define pir pair<int, int>
#define i64 long long
#define u64 unsigned long long
#define u32 unsigned
#define i128 __int128
#define u128 unsigned __int128
#define f64 double
#define ld long double

const int N = 2e5 + 5;
const int M = 1e6 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

const int bit = 31;
int n;
int arr[N << 1];

struct trie {
	int s[2];
}tr[N << 6];
int cntg;

void insert(int x) {
	int u = 0;
	for (int i = bit; i >= 0; --i) {
		int ch = (x >> i) & 1;
		if (!tr[u].s[ch]) {
			tr[u].s[ch] = ++cntg;
			tr[cntg] = {};
		}
		u = tr[u].s[ch];
	}
}

int query(int x) {
	int u = 0;
	int res = 0;
	for (int i = bit; i >= 0; --i) {
		int ch = (x >> i) & 1;
		int son = tr[u].s[ch];
		if (!son) {
			son = tr[u].s[ch ^ 1];
			res |= (1 << i);
		}
		u = son;
	}
	return res;
}

void init() {
	cntg = 0;
	tr[0] = {};
}

int ans;

void devide(int l, int r, int k) {
	if (k < 0 || l >= r) return;
	int lf = l - 1, ri = r + 1, mid;
	while (lf + 1 < ri) {
		mid = (lf + ri) >> 1;
		if ((arr[mid] >> k) & 1) {
			ri = mid;
		} else {
			lf = mid;
		}
	}
	if ((r - ri + 1) % 2 == 0) {
		devide(l, ri - 1, k - 1);
		devide(ri, r, k - 1);
	} else {
		init();
		int res = INF;
		for (int i = l; i < ri; ++i) {
			insert(arr[i]);
		}
		for (int i = ri; i <= r; ++i) {
			res = min(res, query(arr[i]));
		}
		ans = max(ans, res);
	}
}

void solve() {
	cin >> n;
	init();
	for (int i = 1; i <= n << 1; ++i) {
		cin >> arr[i];
	}
	sort(arr + 1, arr + (n << 1) + 1);
	ans = 0;
	devide(1, (n << 1), 29);
	cout << ans << "\n";
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
    // cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
