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

const int N = 4e5 + 5;
const int M = 4e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;
int a[M], b[M];

struct gedge {
    int to, nxt;
}edge[M << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int dfn[N], low[N];
int cntu;
int belong[N], cnts;
int siz[N];
int sta[N], top;
int res, idx;

void tarjan(int u, int pre) {
    dfn[u] = low[u] = ++cntu;
    sta[++top] = u;
    for (int i = head[u]; i; i = edge[i].nxt) {
        if ((i ^ 1) == pre) continue;
        int v = edge[i].to;
        if (!dfn[v]) {
            tarjan(v, i);
            low[u] = min(low[u], low[v]);
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        ++cnts;
        int t;
        do {
            t = sta[top--];
            siz[cnts]++;
            belong[t] = cnts;
        } while (top && t != u);
        if (siz[cnts] > res) { res = siz[cnts]; idx = cnts; }
    }
}

struct tedge {
    int to, nxt;
    int id;
}edget[M << 1];
int headt[N], cntt;

void addEdget(int u, int v, int i) {
    edget[++cntt].to = v;
    edget[cntt].id = i;
    edget[cntt].nxt = headt[u];
    headt[u] = cntt;
}

pir ans[N];

void dfs(int u, int pre) {
    dfn[u] = ++cntu;
    for (int i = head[u]; i; i = edge[i].nxt) {
        if ((i ^ 1) == pre) continue;
        int v = edge[i].to;
        if (belong[u] != belong[v]) continue;
        if (!dfn[v]) {
            dfs(v, i);
            ans[i >> 1] = {u, v};
        } else if (dfn[v] < dfn[u]) {
            ans[i >> 1] = {u, v};
        }
    }
}

void dfst(int u, int fa) {
    for (int i = headt[u]; i; i = edget[i].nxt) {
        int v = edget[i].to;
        int id = edget[i].id;
        if (v == fa) continue;
        int x = a[id], y = b[id];
        if (belong[x] != v) swap(x, y);
        ans[id] = {x, y};
        dfst(v, u);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = headt[i] = 0;
        dfn[i] = 0;
        siz[i] = 0;
    }
    cnt = cntt = 1;
    cntu = cnts = 0;
    top = 0;
    res = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i];
        addEdge(a[i], b[i]);
        addEdge(b[i], a[i]);
    }
    tarjan(1, 0);
    for (int i = 1; i <= m; ++i) {
        int ba = belong[a[i]];
        int bb = belong[b[i]];
        if (ba == bb) continue;
        addEdget(ba, bb, i);
        addEdget(bb, ba, i);
    }
    cntu = 0;
    memset(dfn, 0, (n + 1) * sizeof(int));
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) dfs(i, 0);
    }
    dfst(idx, 0);
    cout << res << "\n";
    for (int i = 1; i <= m; ++i) {
        cout << ans[i].fi << " " << ans[i].se << "\n";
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