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

const int N = 1e5 + 5;
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n;
int arr[N];
int suf[N];

struct psgt {
	int ls, rs;
	int v;
}tr[N * 36];
int root[N], cntg;

int clone(int p) {
	tr[++cntg] = tr[p];
	return cntg;
}

void up(int p) {
	tr[p].v = tr[tr[p].ls].v + tr[tr[p].rs].v;
}

int update(int p, int pl, int pr, int x, int val) {
	int rt = clone(p);
	if (pl == pr) {
		tr[rt].v = val;
	} else {
		int mid = (pl + pr) >> 1;
		if (x <= mid) tr[rt].ls = update(tr[rt].ls, pl, mid, x, val);
		if (x > mid) tr[rt].rs = update(tr[rt].rs, mid + 1, pr, x, val);
		up(rt);
	}
	return rt;
}

int kth(int p, int pl, int pr, int k) {
	if (pl == pr) {
		return pl;
	}
	int mid = (pl + pr) >> 1;
	int lnum = tr[tr[p].ls].v;
	if (lnum >= k) {
		return kth(tr[p].ls, pl, mid, k);
	} else {
		return kth(tr[p].rs, mid + 1, pr, k - lnum);
	}
}

void init() {
	for (int i = 1; i <= n + 1; ++i) {
		suf[i] = 0;
		root[i] = 0;
	}
	cntg = 0;
}

void solve() {
	cin >> n;
	init();
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
	}
	
	for (int i = n; i >= 1; --i) {
		int x = arr[i];
		root[i] = root[i + 1];
		if (suf[x]) root[i] = update(root[i], 1, n, suf[x], 0);
		root[i] = update(root[i], 1, n, i, 1);
		suf[x] = i;
	}
	
	for (int k = 1; k <= n; ++k) {
		int ans = 0;
		int l = 1;
		while (l <= n) {
			++ans;
			if (tr[root[l]].v <= k) break;
			l = kth(root[l], 1, n, k + 1);
		}
		cout << ans;
		if (k == n) {
			cout << "\n";
		} else {
			cout << " ";
		}
	}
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
