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
const int M = 1e7 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;

int fa[N];
int sz[N];

int find(int x) {
	return fa[x] = fa[x] == x ? x : find(fa[x]);
}

void init() {
	for (int i = 1; i <= n; ++i) {
		fa[i] = i;
		sz[i] = 1;
	}
}

void solve() {
	cin >> n >> m;
	init();
	int cnt = n, ans = 1;
	for (int i = 1; i <= m; ++i) {
		int x, y;
		cin >> x >> y;
		int fx = find(x);
		int fy = find(y);
		if (fx != fy) {
			fa[fx] = fy;
			sz[fy] += sz[fx];
			ans = max(ans, sz[fy]);
			cnt--;
		}
		cout << cnt << " " << ans << "\n";
	}
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
//    cin >> T;
	while (T--) {
		solve();
	}
    return 0;
}
