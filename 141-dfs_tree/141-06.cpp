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
const int M = 1e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m, k;
int a[N], b[N];
int x[N], y[N];

struct gedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int dfn[N], low[N];
int belong[N], cnts;
int siz[N];
int cntu;
int sta[N], top;

void tarjan(int u, int in) {
    dfn[u] = low[u] = ++cntu;
    sta[++top] = u;
    for (int i = head[u]; i; i = edge[i].nxt) {
        if ((i ^ 1) == in) continue;
        int v = edge[i].to;
        if (!dfn[v]) {
            tarjan(v, i);
            low[u] = min(low[u], low[v]);
        } else {
            if (!belong[v]) {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }
    if (dfn[u] == low[u]) {
        cnts++;
        int v;
        do {
            v = sta[top--];
            belong[v] = cnts;
            siz[cnts]++;
        } while (top && v != u);
    }
}

struct tedge {
    int to, nxt;
}edget[N << 1];
int headt[N], cntt;

void addEdget(int u, int v) {
    edget[++cntt].to = v;
    edget[cntt].nxt = headt[u];
    headt[u] = cntt;
}

void build() {
    for (int i = 1; i <= m; ++i) {
        int ba = belong[a[i]];
        int bb = belong[b[i]];
        if (ba == bb) continue;
        addEdget(ba, bb);
        addEdget(bb, ba);
    }
}

int val[N];
int st[20][N];
int dep[N], power;
int p2[N];

int lg2(int n) {
    int ans = 0;
    while ((1 << ans) <= (n >> 1)) {
        ans++;
    }
    return ans;
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    st[0][u] = fa;
    for (int i = 1; i <= power; ++i) {
        st[i][u] = st[i - 1][st[i - 1][u]];
    }
    val[u] += siz[u] == 1 ? 0 : 1;
    for (int i = headt[u]; i; i = edget[i].nxt) {
        int v = edget[i].to;
        if (v == fa) continue;
        val[v] += val[u];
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

void init() {
    p2[0] = 1;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        headt[i] = 0;
        dfn[i] = low[i] = 0;
        belong[i] = 0;
        siz[i] = 0;
        val[i] = 0;
        p2[i] = p2[i - 1] * 2 % mod;
    }
    cnt = cntt = 1;
    cntu = cnts = 0;
    top = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i];
        addEdge(a[i], b[i]);
        addEdge(b[i], a[i]);
    }
    cin >> k;
    for (int i = 1; i <= k; ++i) {
        cin >> x[i] >> y[i];
    }
    tarjan(1, 0);
    power = lg2(cnts);
    build();
    dfs(1, 0);
    for (int i = 1; i <= k; ++i) {
        int a = belong[x[i]];
        int b = belong[y[i]];
        int f = lca(a, b);
        int v = val[a] + val[b] - 2 * val[f] + (siz[f] > 1);
        cout << p2[v] << "\n";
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