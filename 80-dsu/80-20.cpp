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
const int M = 5e4 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;
int arr[N];
struct inf {
	int a, b;
	int w;
}a[N];

int fa[N];

int find(int x) {
	return fa[x] = fa[x] == x ? x : find(fa[x]);
}

void init() {
	for (int i = 1; i <= n; ++i) {
		fa[i] = i;
	}
}

bool check(int mid) {
	init();
	for (int i = 1; i <= m; ++i) {
		if (a[i].w >= mid) {
			int fx = find(a[i].a);
			int fy = find(a[i].b);
			fa[fx] = fy;
		}
	}
	for (int i = 1; i <= n; ++i) {
		if (find(arr[i]) != find(i)) return 0;
	}
	return 1;
}

void solve() {
	cin >> n >> m;
	int jdg = 1;
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
		if (arr[i] != i) jdg = 0;
	}
	for (int i = 1; i <= m; ++i) {
		cin >> a[i].a >> a[i].b >> a[i].w;
	}
	if (jdg) {
		cout << -1 << "\n";
		return;
	}
	int l = 0, r = 1e9 + 1, mid;
	while(l + 1 < r) {
		mid = (l + r) >> 1;
		if (check(mid)) {
			l = mid;
		} else {
			r = mid;
		}
	}
	cout << l << "\n";
}

signed main() {
	freopen("wormsort.in", "r", stdin);
	freopen("wormsort.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
//    cin >> T;
	while (T--) {
		solve();
	}
    return 0;
}
