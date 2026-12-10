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

const int N = 2e6 + 5;
const int M = 2e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;

int fac[N], inv[N];

int fastpow(int a, int x) {
	int ans = 1;
	a %= mod;
	while (x) {
		if (x & 1) ans = ans * a % mod;
		a = a * a % mod;
		x >>= 1;
	}
	return ans;
}

void build() {
	fac[0] = inv[0] = 1;
	for (int i = 1; i < N; ++i) fac[i] = fac[i - 1] * i % mod;
	inv[N - 1] = fastpow(fac[N - 1], mod - 2);
	for(int i = N - 1; i >= 1; --i) inv[i - 1] = inv[i] * i % mod;
}

struct tedge {
	int to, nxt;
}edge[M];
int head[N], cnt;
int vis[N];

void addEdge(int u, int v) {
	edge[++cnt].to = v;
	edge[cnt].nxt = head[u];
	head[u] = cnt;
	vis[v] = 1;
}

int siz[N];
int dp[N];

void dfs(int u, int fa) {
//	debug("x");
	siz[u] = 0;
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == fa) continue;
		dfs(v, u);
		siz[u] += siz[v];
	}
//	pp(u, siz[u]);
	dp[u] = fac[siz[u]];
//	debug(dp[u]); 
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == fa) continue;
//		pp(inv[siz[v]], dp[v]);
		dp[u] = dp[u] * inv[siz[v]] % mod * dp[v] % mod;
	}
	siz[u] += u != n + 1;
//	debug(dp[u]);
}

void init() {
	for (int i = 0; i <= n + 1; ++i) {
		head[i] = 0;
		vis[i] = 0;
		dp[i] = 0;
	}
	cnt = 0;
}

void solve() {
	cin >> n >> m;
	init();
	build();
	for (int i = 1; i <= m; ++i) {
		int x, y;
		cin >> x >> y;
		addEdge(y, x);
	}
	for (int i = 1; i <= n; ++i) {
		if (!vis[i]) {
			addEdge(n + 1, i);
		}
	}
	dfs(n + 1, 0);
	cout << (siz[n + 1] == n ? dp[n + 1] : 0) << '\n';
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
