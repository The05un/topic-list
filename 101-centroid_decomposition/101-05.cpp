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
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;

struct tedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int siz[N];
int vis[N];

void getsiz(int u, int fa) {
    siz[u] = 1;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == fa || vis[v]) continue;
        getsiz(v, u);
        siz[u] += siz[v];
    }
}

int getcen(int u, int fa) {
    getsiz(u, fa);
    int hf = siz[u] >> 1;
    int find = 0;
    while (!find) {
        find = 1;
        for (int i = head[u]; i; i = edge[i].nxt) {
            int v = edge[i].to;
            if (v == fa || vis[v]) continue;
            if (siz[v] > hf) {
                fa = u;
                u = v;
                find = 0;
                break;
            }
        }
    }
    return u;
}

struct pedge {
    int cen;
    int dis;
    int nxt;
}edgep[N * 20];
int headp[N], cntp;

void addEdgep(int u, int c, int d) {
    edgep[++cntp].cen = c;
    edgep[cntp].dis = d;
    edgep[cntp].nxt = headp[u];
    headp[u] = cntp;
}

void dfs(int u, int fa, int dis, int cen) {
    addEdgep(u, cen, dis);
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == fa || vis[v]) continue;
        dfs(v, u, dis + 1, cen);
    }
}

void compute(int u) {
    dfs(u, 0, 0, u);
    vis[u] = 1;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (vis[v]) continue;
        compute(getcen(v, u));
    }
}

int best[N];

void update(int u) {
    for (int i = headp[u]; i; i = edgep[i].nxt) {
        int cen = edgep[i].cen;
        int dis = edgep[i].dis;
        best[cen] = min(best[cen], dis);
    }
}

int query(int u) {
    int res = INF;
    for (int i = headp[u]; i; i = edgep[i].nxt) {
        int cen = edgep[i].cen;
        int dis = edgep[i].dis;
        res = min(best[cen] + dis, res);
    }
    return res;
}

void init() {
    for (int i = 1; i <= n; ++i) {
        vis[i] = 0;
        head[i] = 0;
        headp[i] = 0;
        best[i] = INF;
    }
    cnt = cntp = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }

    int cen = getcen(1, 0);
    compute(cen);
    update(1);

    for (int i = 1; i <= m; ++i) {
        int op, u;
        cin >> op >> u;
        if (op == 1) {
            update(u);
        } else {
            cout << query(u) << "\n";
        }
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
