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
const int mod = 1e9;
const int INF = 1e18;
const f64 eps = 1e-9;

int n;
pir ans[N];

struct rng {
	int l, r;
	int id;
}a[N];
int sor[N << 1], cnt; 
bool cmp(const rng &a, const rng &b) {
	return a.l < b.l || (a.l == b.l && a.r > b.r);
}

int tr[N << 1];

int lowbit(int x) {
	return x & (-x);
}

void add(int x, int v) {
	for (int i = x; i <= cnt; i += lowbit(i)) {
		tr[i] += v;
	}
}

int query(int x) {
	int res = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		res += tr[i];
	}
	return res;
} 

void init() {
	memset(tr, 0, (cnt + 1) * sizeof(int)); 
} 

void solve() {
	cin >> n;
	for (int i = 1; i <= n; ++i){
		cin >> a[i].l >> a[i].r;
		a[i].id = i;
		sor[i] = a[i].l; sor[n + i] = a[i].r;
	}
	
	sort(sor + 1, sor + (n << 1) + 1);
	cnt = unique(sor + 1, sor + (n << 1) + 1) - (sor + 1);
	for (int i = 1; i <= n; ++i) {
		a[i].l = lower_bound(sor + 1, sor + cnt + 1, a[i].l) - sor;
		a[i].r = lower_bound(sor + 1, sor + cnt + 1, a[i].r) - sor;
	}
	
	init();
	sort(a + 1, a + n + 1, cmp);
	for (int i = 1; i <= n; ++i) {
		int r = a[i].r;
		int k = (i - 1) - query(r - 1);
		ans[a[i].id].se = k;
		add(a[i].r, 1);
	}
	init();
	for (int i = n; i >= 1; --i) {
		int r = a[i].r;
		int k = query(r);
		ans[a[i].id].fi = k;
		add(a[i].r, 1);
	}
	for (int i = 1; i <= n; ++i) {
		cout << ans[i].fi << (i == n ? "\n" : " ");
	}
	for (int i = 1; i <= n; ++i) {
		cout << ans[i].se << (i == n ? "\n" : " ");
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
