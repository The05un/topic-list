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

const int N = 75000 + 5;
const int M = 2e5 + 5;
const int mod = 1e9;
const int INF = 1e18;
const f64 eps = 1e-9;

const int ln = 2e5 + 1;
int n, m;
struct inf {
	int x1, x2;
	int y1, y2;
	int a, b;
}a[N];
int pre[N];

struct sgt {
	int ls, rs;
	int numa, numb;
}tr[N * 55];
int root[N], cntg;

int clone(int p) {
	tr[++cntg] = tr[p];
	return cntg;
}

void up(int p) {
	tr[p].numa = tr[tr[p].ls].numa + tr[tr[p].rs].numa;
	tr[p].numb = tr[tr[p].ls].numb + tr[tr[p].rs].numb;
}

int add(int p, int pl, int pr, int x, int v1, int v2) {
	int rt = clone(p);
	if (pl == pr) {
		tr[rt].numa += v1;
		tr[rt].numb += v2;
	} else {
		int mid = (pl + pr) >> 1;
		if (x <= mid) tr[rt].ls = add(tr[rt].ls, pl, mid, x, v1, v2);
		else tr[rt].rs = add(tr[rt].rs, mid + 1, pr, x, v1, v2);
		up(rt);
	}
	return rt;
}

pir operator+ (const pir &a, const pir &b) {
	pir res = {};
	res.fi = a.fi + b.fi;
	res.se = a.se + b.se;
	return res;
}

pir query(int p1, int p2, int pl, int pr, int L, int R) {
	if (!p1 && !p2) {
		return {0, 0};
	}
	if (L <= pl && pr <= R) {
		return {tr[p2].numa - tr[p1].numa, tr[p2].numb - tr[p1].numb};
	} else {
		int mid = (pl + pr) >> 1;
		pir res = {};
		if (L <= mid) res = res + query(tr[p1].ls, tr[p2].ls, pl, mid, L, R);
		if (R > mid) res = res + query(tr[p1].rs, tr[p2].rs, mid + 1, pr, L, R);
		return res;
	}
}

void init() {
	for (int i = 1; i <= n; ++i) {
		root[i] = 0;
	}
	cntg = 0;
}

void solve() {
	cin >> n;
	init();
	for (int i = 1; i <= n; ++i) {
		cin >> a[i].x1 >> a[i].x2 >> a[i].y1 >> a[i].a >> a[i].b >> a[i].y2;
		pre[i] = pre[i - 1] + a[i].y1;
		root[i] = root[i - 1];
		root[i] = add(root[i], 1, ln, a[i].x1 + 1, a[i].a, a[i].b - a[i].y1);
		root[i] = add(root[i], 1, ln, a[i].x2 + 1, -a[i].a, a[i].y2 - a[i].b);
	}
	cin >> m;
	int lstans = 0;
	for (int i = 1; i <= m; ++i) {
		int l, r, x;
		cin >> l >> r >> x;
		x = (x + lstans) % mod;
		pir t = query(root[l - 1], root[r], 1, ln, 1, x);
		lstans = t.fi * x + t.se + pre[r] - pre[l - 1];
		cout << lstans << "\n";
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
