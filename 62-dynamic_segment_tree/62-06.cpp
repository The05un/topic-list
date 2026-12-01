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

int n;
char c[N];
int l[N], p[N], r[N];
int sor[N << 1];

struct sgt {
	int ls, rs;
	int mx, mn;
	int add;
}tr[N << 4];
int root, cntg;

void up(int p) {
	tr[p].mx = max(tr[tr[p].ls].mx, tr[tr[p].rs].mx);
	tr[p].mn = min(tr[tr[p].ls].mn, tr[tr[p].rs].mn);
}

int addtag(int p, int pl, int pr, int v) {
	int rt = p;
	if (!rt) {
		rt = ++cntg;
		tr[rt]= {};
	}
	tr[rt].mx += v;
	tr[rt].mn += v;
	tr[rt].add += v;
	return rt;
}

void down(int p, int pl, int pr) {
	if (tr[p].add) {
		int mid = (pl + pr) >> 1;
		tr[p].ls = addtag(tr[p].ls, pl, mid, tr[p].add);
		tr[p].rs = addtag(tr[p].rs, mid + 1, pr, tr[p].add);
		tr[p].add = 0;
	} 
}

int add(int p, int pl, int pr, int L, int R, int v) {
	int rt = p;
	if (!rt) {
		rt = ++cntg;
		tr[rt]= {};
	}
	if (L <= pl && pr <= R) {
		addtag(rt, pl, pr, v);
	} else {
		down(rt, pl, pr);
		int mid = (pl + pr) >> 1;
		if (L <= mid) tr[rt].ls = add(tr[rt].ls, pl, mid, L, R, v);
		if (R > mid) tr[rt].rs = add(tr[rt].rs, mid + 1, pr, L, R, v);
		up(rt); 
	}
	return rt;
}

void jdg(int p, int pl, int pr, int L, int R, pir &pair) {
	if (!p) {
		pair.fi = max(pair.fi, 0LL);
		pair.se = min(pair.se, 0LL);
	}
	if (L <= pl && pr <= R) {
		pair.fi = max(pair.fi, tr[p].mx);
		pair.se = min(pair.se, tr[p].mn);
	} else {
		down(p, pl, pr);
		int mid = (pl + pr) >> 1;
		if (L <= mid) jdg(tr[p].ls, pl, mid, L, R, pair);
		if (R > mid) jdg(tr[p].rs, mid + 1, pr, L, R, pair);
	}
}

void init() {
	root = cntg = 0;
}

void solve() {
	cin >> n;
	string ans;
	init();
	for (int i = 1; i <= n; ++i) {
		cin >> c[i] >> l[i] >> p[i];
		r[i] = c[i] == '|' ? p[i] + 1 : l[i] + p[i];
		sor[i] = p[i]; sor[n + i] = r[i];
	}
	
	sort(sor + 1, sor + n * 2 + 1);
	int cnt = unique(sor + 1, sor + n * 2 + 1) - (sor + 1);
	for (int i = 1; i <= n; ++i) {
		p[i] = lower_bound(sor + 1, sor + cnt + 1, p[i]) - sor;
		r[i] = lower_bound(sor + 1, sor + cnt + 1, r[i]) - sor;
	}
	
	for (int i = 1; i <= n; ++i) {
		int lf = p[i], ri = r[i] - 1;
		if (c[i] == '|') {
			ans.push_back('S');
			root = add(root, 1, cnt, lf, ri, l[i]);
		} else {
			pir pr = {-INF, INF};
			jdg(root, 1, cnt, lf, ri, pr);
			if (pr.fi != pr.se) {
				ans.push_back('U');
			} else {
				ans.push_back('S');
				root = add(root, 1, cnt, lf, ri, 1);
			}
		}
	}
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
