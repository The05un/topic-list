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
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q, x;
int arr[N];

struct sgt {
	int ls, rs;
	int cnt;
}tr[N * 55];
int root[N], cntg;
int sor[N];

void up(int p) {
	tr[p].cnt = tr[tr[p].ls].cnt + tr[tr[p].rs].cnt;
}

int add(int p, int pl, int pr, int x) {
	int rt = p;
	if (!rt) {
		rt = ++cntg;
		tr[rt] = {};
	}
	if (pl == pr) {
		tr[rt].cnt = 1;
	} else {
		int mid = (pl + pr) >> 1;
		if (x <= mid) tr[rt].ls = add(tr[rt].ls, pl, mid, x);
		else tr[rt].rs = add(tr[rt].rs, mid + 1, pr, x);
		up(rt);
	}
	return rt;
}

int merge(int p1, int p2, int pl, int pr) {
	if (!p1 || !p2) {
		return p1 + p2;
	}
	int mid = (pl + pr) >> 1;
	tr[p1].ls = merge(tr[p1].ls, tr[p2].ls, pl, mid);
	tr[p1].rs = merge(tr[p1].rs, tr[p2].rs, mid + 1, pr);
	up(p1);
	return p1;
}

pir split(int p, int pl, int pr, int k) {
	if (k == tr[p].cnt) {
		return {p, 0};
	}
	if (k == 0) {
		return {0, p};
	}
	int q = ++cntg;
	tr[q] = {};
	int mid = (pl + pr) >> 1;
	int lnum = tr[tr[p].ls].cnt;
	if (k < lnum) {
		auto [a, b] = split(tr[p].ls, pl, mid, k);
		tr[q].ls = b;
		tr[q].rs = tr[p].rs;
		tr[p].ls = a;
		tr[p].rs = 0;
	} else if (k == lnum) {
		tr[q].rs = tr[p].rs;
		tr[p].rs = 0;
	} else {
		auto [a, b] = split(tr[p].rs, mid + 1, pr, k - lnum);
		tr[p].rs = a;
		tr[q].rs = b;
	}
	up(p); up(q);
	return {p, q};
}

int rankof(int p, int pl, int pr, int x) {
	if (!p) return 0;
	if (pl == pr) {
		return 1;
	}
	int mid = (pl + pr) >> 1;
	int lnum = tr[tr[p].ls].cnt;
	if (x <= mid) return rankof(tr[p].ls, pl, mid, x);
	int k = rankof(tr[p].rs, mid + 1, pr, x);
	if (!k) return 0;
	return lnum + k;
}

set<int> s;

set<int>::iterator cut(int pos) {
	auto it = s.lower_bound(pos);
	if (*it == pos) return it;
	int l = *prev(it);
	int k = pos - l;
	int m = tr[root[l]].cnt;
	sor[pos] = sor[l];
	if (sor[l] == 1) {
		auto [a, b] = split(root[l], 1, n, k);
		root[l] = a;
		root[pos] = b;
	} else {
		auto [a, b] = split(root[l], 1, n, m - k);
		root[l] = b;
		root[pos] = a;
	}
	return s.insert(it, pos);
}

void init() {
	for (int i = 1; i <= n; ++i) {
		root[i] = 0;
		sor[i] = 0;
	}
	cntg = 0;
	s.clear();
}

void solve() {
	cin >> n >> q >> x;
	init();
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
		root[i] = add(root[i], 1, n, arr[i]);
		sor[i] = 1;
		s.insert(i);
	}
	s.insert(n + 1);
	
	for (int i = 1; i <= q; ++i) {
		int c, l, r;
		cin >> c >> l >> r;
		auto it = cut(l);
		auto ed = cut(r + 1);
		int rt = 0;
		while (it != ed) {
			rt = merge(rt, root[*it], 1, n);
			it = s.erase(it); 
		}
		root[l] = rt;
		sor[l] = c;
		s.insert(ed, l); 
	}
	
	for (int i : s) {
		if (i == n + 1) break;
		int k = rankof(root[i], 1, n, x);
		if (!k) continue;
		if (sor[i] == 1) {
			cout << i + k - 1 << "\n"; 
		} else {
			cout << i + tr[root[i]].cnt - k << "\n"; 
		}
		return;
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
