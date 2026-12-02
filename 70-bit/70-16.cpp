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

int n;
struct inf {
	int a, b, c;
}a[N];
int sor[N];

bool cmp(const inf &a, const inf &b) {
	return a.a > b.a;
}

bool pmc(int i, int j) {
	return i > j;
}

int tr[N];

int lowbit(int x) {
	return x & (-x);
}

void add(int x, int v) {
	for (int i = x; i <= n; i += lowbit(i)) {
		tr[i] = max(tr[i], v);
	}
}

int query(int x) {
	int res = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		res = max(res, tr[i]);
	}
	return res;
}

void init() {
	memset(tr, 0, (n + 1) * sizeof(int));
	a[0].a = a[0].b = a[0].c = -1;
}

void solve() {
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i].a;
	for (int i = 1; i <= n; ++i) { cin >> a[i].b; sor[i] = a[i].b; }
	for (int i = 1; i <= n; ++i) cin >> a[i].c;
	
	sort(sor + 1, sor + n + 1, pmc);
	int uni = unique(sor + 1, sor + n + 1) - (sor + 1);
	for (int i = 1; i <= n; ++i) {
		a[i].b = lower_bound(sor + 1, sor + uni + 1, a[i].b, pmc) - sor;
	}
	
	sort(a + 1, a + n + 1, cmp);
	int pre = 0;
	int cnt = 0;
	for (int i = 1; i <= n; ++i) {
		if (a[i].a != a[i - 1].a) {
			while (pre + 1 < i) {
				pre++;
				add(a[pre].b, a[pre].c);
			}
		}
		if (query(a[i].b - 1) > a[i].c) cnt++;
	}
	cout << cnt << "\n"; 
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
