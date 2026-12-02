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
const int mod = 1e9;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;
int arr[N];

struct sgt {
	int sum;
	int mx;
}tr[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
	tr[p].sum = tr[ls(p)].sum + tr[rs(p)].sum;
	tr[p].mx = max(tr[ls(p)].mx, tr[rs(p)].mx);
}

void build(int p, int pl, int pr) {
	if (pl == pr) {
		tr[p].sum = tr[p].mx = arr[pl];
	} else {
		int mid = (pl + pr) >> 1;
		build(ls(p), pl, mid);
		build(rs(p), mid + 1, pr);
		up(p);
	}
}

void uprng(int p, int pl, int pr, int L, int R, int x) {
	if (tr[p].mx < x) {
		return;
	}
	if (pl == pr) {
		tr[p].sum %= x;
		tr[p].mx %= x;
	} else {
		int mid = (pl + pr) >> 1;
		if (L <= mid) uprng(ls(p), pl, mid, L, R, x);
		if (R > mid) uprng(rs(p), mid + 1, pr, L, R, x);
		up(p);
	}
}

void upx(int p, int pl, int pr, int x, int v) {
	if (pl == pr) {
		tr[p].mx = tr[p].sum = v;
	} else {
		int mid = (pl + pr) >> 1;
		if (x <= mid) upx(ls(p), pl, mid, x, v);
		else upx(rs(p), mid + 1, pr, x, v);
		up(p);
	}
}

int query(int p, int pl, int pr, int L, int R) {
	if (L <= pl && pr <= R) {
		return tr[p].sum;
	} else {
		int mid = (pl + pr) >> 1;
		int res = 0;
		if (L <= mid) res += query(ls(p), pl, mid, L, R);
		if (R > mid) res += query(rs(p), mid + 1, pr, L, R);
		return res;
	}
}

void solve() {
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
	}
	build(1, 1, n);
	for (int i = 1; i <= m; ++i) {
		int op; cin >> op;
		if (op == 1) {
			int l, r;
			cin >> l >> r;
			cout << query(1, 1, n, l, r) << "\n";
		} else if (op == 2) {
			int l, r, x;
			cin >> l >> r >> x;
			uprng(1, 1, n, l, r, x);
		} else {
			int k, x;
			cin >> k >> x;
			upx(1, 1, n, k, x);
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
