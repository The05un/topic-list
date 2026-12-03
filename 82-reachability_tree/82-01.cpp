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
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m, q;
struct edge {
	int frm, to;
	int id;
}e[M];

int fa[N << 1];

int find(int x) {
	return fa[x] = fa[x] == x ? x : find(fa[x]);
}

struct kru {
	int to, nxt;
}edge[N << 1];
int key[N << 1];
int head[N << 1], cnt;
int tot;

void addEdge(int u, int v) {
	edge[++cnt].to = v;
	edge[cnt].nxt = head[u];
	head[u] = cnt;
}

void kruskalRebuild() {
	for (int i = 1; i <= m; ++i) {
		int fx = find(e[i].frm);
		int fy = find(e[i].to);
		if (fx == fy) continue;
		fa[fx] = fa[fy] = ++tot;
		key[tot] = e[i].id;
		addEdge(tot, fx);
		addEdge(tot, fy);
	}
}

int st[20][N << 1];
int dep[N << 1], power;
int lg2[N << 1];

void lg() {
	lg2[1] = 0;
	for (int i = 2; i <= n; ++i) {
		lg2[i] = lg2[i >> 1] + 1;
	}
}

int dfn[N << 1], seg[N << 1];
int cntu;

void dfs(int u, int fa) {
	dfn[u] = ++cntu;
	seg[cntu] = u;
	dep[u] = dep[fa] + 1;
	st[0][u] = fa;
	for (int i = 1; i <= power; ++i) {
		st[i][u] = st[i - 1][st[i - 1][u]];
	}
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		dfs(v, u);
	}
}

int lca(int a, int b) {
	int d = abs(dep[a] - dep[b]);
	if (dep[a] < dep[b]) {
		for (int i = power; i >= 0; --i) {
			if ((1 << i) > d) continue;
			d -= (1 << i);
			b = st[i][b];
		}
	} else if (dep[a] > dep[b]) {
		for (int i = power; i >= 0; --i) {
			if ((1 << i) > d) continue;
			d -= (1 << i);
			a = st[i][a];
		}
	}
	if (a == b) {
		return a;
	}
	for (int i = power; i >= 0; --i) {
		if (st[i][a] == st[i][b]) continue;
		a = st[i][a];
		b = st[i][b];
	}
	return st[0][a];
}

int stmn[20][N << 1];
int stmx[20][N << 1];

void prepare() {
	for (int i = 1; i <= n; ++i) {
		stmn[0][i] = stmx[0][i] = dfn[i];
	}
	for (int i = 1; i <= power; ++i) {
		for (int j = 1; j + (1 << i) - 1 <= n; ++j) {
			stmn[i][j] = min(stmn[i - 1][j], stmn[i - 1][j + (1 << (i - 1))]);
			stmx[i][j] = max(stmx[i - 1][j], stmx[i - 1][j + (1 << (i - 1))]);
		}
	}
}

int query(int l, int r) {
	int p = lg2[r - l + 1];
	int mn = min(stmn[p][l], stmn[p][r - (1 << p) + 1]);
	int mx = max(stmx[p][l], stmx[p][r - (1 << p) + 1]);
	return key[lca(seg[mn], seg[mx])];
}

void init() {
	for (int i = 1; i <= n << 1; ++i) {
		fa[i] = i;
		head[i] = key[i] = 0;
	}
	cnt = cntu = 0;
	tot = n;
}

void solve() {
	cin >> n >> m >> q;
	init();
	for (int i = 1; i <= m; ++i) {
		cin >> e[i].frm >> e[i].to;
		e[i].id = i;
	}
	
	kruskalRebuild();
	lg();
	power = lg2[n];
	dfs(tot, 0);
	prepare();
	
	for (int i = 1; i <= q; ++i) {
		int l, r;
		cin >> l >> r;
		cout << query(l, r) << (i == q ? "\n" : " ");
	}
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
    cin >> T;
	while (T--) {
		solve();
	}
    return 0;
}
