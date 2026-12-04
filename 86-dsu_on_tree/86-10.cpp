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

int n, m;
int c[N];

struct tedge {
	int to, nxt;
}edge[N << 1];
int head[N], cnte;

void addEdge(int u, int v) {
	edge[++cnte].to = v;
	edge[cnte].nxt = head[u];
	head[u] = cnte;
}

struct qedge {
	int k, nxt;
	int id;
}edgeq[N];
int headq[N], cntq;

void addEdgeq(int v, int k, int id) {
	edgeq[++cntq].k = k;
	edgeq[cntq].id = id;
	edgeq[cntq].nxt = headq[v];
	headq[v] = cntq;
}

struct hld {
	int fa, son;
	int siz;
}tr[N];

void dfs(int u, int fa) {
	tr[u].siz = 1;
	tr[u].fa = fa;
	tr[u].son = 0;
	int tmp = 0;
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == fa) continue;
		dfs(v, u);
		if (tr[v].siz > tmp) {
			tmp = tr[v].siz;
			tr[u].son = v;
		}
		tr[u].siz += tr[v].siz;
	}
}

int ans[N];
int cnt[N];
int num[N];

void effe(int u) {
	++num[++cnt[c[u]]];
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == tr[u].fa) continue;
		effe(v);
	}
}

void canc(int u) {
	--num[cnt[c[u]]--];
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == tr[u].fa) continue;
		canc(v);
	}
}

void compute(int u, int p) {
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == tr[u].fa || v == tr[u].son) continue;
		compute(v, 0);
	}
	if (tr[u].son) {
		compute(tr[u].son, 1);
	}
	
	++num[++cnt[c[u]]];
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == tr[u].fa || v == tr[u].son) continue;
		effe(v);
	}
	
	for (int i = headq[u]; i; i = edgeq[i].nxt) {
		int k = edgeq[i].k;
		int id = edgeq[i].id;
		ans[id] = num[k];
	}
	
	if (!p) canc(u);
}


void init() {
	for (int i = 1; i <= max(m, n); ++i) {
		head[i] = 0;
		headq[i] = 0;
	}
	cntq = cnte = 0;
}

void solve() {
	cin >> n >> m;
	init();
	for (int i = 1; i <= n; ++i) {
		cin >> c[i];
	}
	for (int i = 1; i < n; ++i) {
		int a, b;
		cin >> a >> b;
		addEdge(a, b);
		addEdge(b, a);
	}
	for (int i = 1; i <= m; ++i) {
		int v, k;
		cin >> v >> k;
		addEdgeq(v, k, i);
	}
	
	dfs(1, 0);
	compute(1, 0);
	
	for (int i = 1; i <= m; ++i) {
		cout << ans[i] << "\n";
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
