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

const int N = 5e5 + 5;
const int M = 2e5 + 5;
const int mod = 1e9;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q;
int arr[N];

struct sgt {
	int sum;
	int cng, jdg;
}tr[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
	tr[p].sum = tr[ls(p)].sum + tr[rs(p)].sum;
	tr[p].jdg = tr[ls(p)].jdg &&  tr[rs(p)].jdg && tr[ls(p)].cng == tr[rs(p)].cng;
	if (tr[p].jdg) tr[p].cng = tr[ls(p)].cng;
}

void build(int p, int pl, int pr) {
	if (pl == pr) {
		tr[p].sum = tr[p].cng = arr[pl];
		tr[p].jdg = 1;
	} else {
		int mid = (pl + pr) >> 1;
		build(ls(p), pl, mid);
		build(rs(p), mid + 1, pr);
		up(p);
	}
}

void addtag(int p, int pl, int pr, int v) {
	tr[p].jdg = 1;
	tr[p].cng = v;
	tr[p].sum = (pr - pl + 1) * v;
}

void down(int p, int pl, int pr) {
	if (tr[p].jdg) {
		int mid = (pl + pr) >> 1;
		addtag(ls(p), pl, mid, tr[p].cng);
		addtag(rs(p), mid + 1, pr, tr[p].cng);
		tr[p].jdg = 0;
	}
}

void Cng(int p, int pl, int pr, int L, int R, int v) {
	if (L <= pl && pr <= R) {
		addtag(p, pl, pr, v);
	} else {
		down(p, pl, pr);
		int mid = (pl + pr) >> 1;
		if (L <= mid) Cng(ls(p), pl, mid, L, R, v);
		if (R > mid) Cng(rs(p), mid + 1, pr, L, R, v);
		up(p);
	}
}

void update(int p, int pl, int pr, int L, int R, int x) {
	if (!tr[p].sum) {
		return;
	}
	if (L <= pl && pr <= R && tr[p].jdg) {
		addtag(p, pl, pr, tr[p].cng / x);
		return;
	}
	down(p, pl, pr);
	int mid = (pl + pr) >> 1;
	if (L <= mid) update(ls(p), pl, mid, L, R, x);
	if (R > mid) update(rs(p), mid + 1, pr, L, R, x);
	up(p);
}

int query(int p, int pl, int pr, int L, int R) {
	if (L <= pl && pr <= R) {
		return tr[p].sum;
	} else {
		down(p, pl, pr);
		int mid = (pl + pr) >> 1;
		int res = 0;
		if (L <= mid) res += query(ls(p), pl, mid, L, R);
		if (R > mid) res += query(rs(p), mid + 1, pr, L, R);
		return res;
	}
}

void solve() {
	cin >> n >> q;
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
	}
	build(1, 1, n);
	for (int i = 1; i <= q; ++i) {
		int op; cin >> op;
		if (op == 1) {
			int l, r, x;
			cin >> l >> r >> x;
			update(1, 1, n, l, r, x);
		} else if (op == 2) {
			int l, r, y;
			cin >> l >> r >> y;
			Cng(1, 1, n, l, r, y);
		} else {
			int l, r;
			cin >> l >> r;
			cout << query(1, 1, n, l, r) << "\n";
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
