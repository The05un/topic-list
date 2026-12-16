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

int n, q, s;

struct edge {
    int to, nxt;
    int w;
}e[M * 30];
int head[N * 10], cnt;

void addEdge(int u, int v, int w) {
    e[++cnt] = {v, head[u], w};
    head[u] = cnt;
}

struct sgt {
    int ls, rs;
}tr[N * 10];
int rtin, rtout;
int cntt;

int buildOut(int pl, int pr) {
    int rt;
    if (pl == pr) {
        rt = pl;
    } else {
        rt = ++cntt;
        int mid = (pl + pr) >> 1;
        tr[rt].ls = buildOut(pl, mid);
        tr[rt].rs = buildOut(mid + 1, pr);
        addEdge(tr[rt].ls, rt, 0);
        addEdge(tr[rt].rs, rt, 0);
    }
    return rt;
}

int buildIn(int pl, int pr) {
    int rt;
    if (pl == pr) {
        rt = pl;
    } else {
        rt = ++cntt;
        int mid = (pl + pr) >> 1;
        tr[rt].ls = buildIn(pl, mid);
        tr[rt].rs = buildIn(mid + 1, pr);
        addEdge(rt, tr[rt].ls, 0);
        addEdge(rt, tr[rt].rs, 0);
    }
    return rt;
}

void xtr(int p, int pl, int pr, int x, int L, int R, int w) {
    if (L <= pl && pr <= R) {
        addEdge(x, p, w);
    } else {
        int mid = (pl + pr) >> 1;
        if (L <= mid) xtr(tr[p].ls, pl, mid, x, L, R, w);
        if (R > mid) xtr(tr[p].rs, mid + 1, pr, x, L, R, w);
    }
}

void rtx(int p, int pl, int pr, int L, int R, int x, int w) {
    if (L <= pl && pr <= R) {
        addEdge(p, x, w);
    } else {
        int mid = (pl + pr) >> 1;
        if (L <= mid) rtx(tr[p].ls, pl, mid, L, R, x, w);
        if (R > mid) rtx(tr[p].rs, mid + 1, pr, L, R, x, w);
    }
}

void rtr(int a, int b, int c, int d, int w) {
    int x = ++cntt;
    int y = ++cntt;
    rtx(rtout, 1, n, a, b, x, 0);
    xtr(rtin, 1, n, y, c, d, 0);
    addEdge(x, y, w);
}

int dis[N * 10];
int vis[N * 10];
priority_queue<pir, vector<pir>, greater<pir>> heap;

void dijkstra() {
    heap.push({0, s});
    dis[s] = 0;
    while (!heap.empty()) {
        pir t = heap.top(); heap.pop();
        int u = t.se;
        int d = t.fi;
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = head[u]; i; i = e[i].nxt) {
            int v = e[i].to;
            int w = e[i].w;
            if (vis[v]) continue;
            if (dis[v] > d + w) {
                dis[v] = d + w;
                heap.push({dis[v], v});
            }
        }
    }
}

void init() {
    for (int i = 1; i <= n * 10; ++i) {
        head[i] = 0;
        vis[i] = 0;
        dis[i] = INF;
    }
    cnt = 0;
    cntt = n;
}

void solve() {
    cin >> n >> q >> s;
    init();
    rtout = buildOut(1, n);
    rtin = buildIn(1, n);
    for (int i = 1; i <= q; ++i) {
        int t; cin >> t;
        if (t == 1) {
            int a, b, c;
            cin >> a >> b >> c;
            addEdge(a, b, c);
        } else if (t == 2) {
            int a, b, c, d;
            cin >> a >> b >> c >> d;
            xtr(rtin, 1, n, a, b, c, d);
        } else {
            int a, b, c, d;
            cin >> a >> b >> c >> d;
            rtx(rtout, 1, n, b, c, a, d);
        }
    }
    dijkstra();
    for (int i = 1; i <= n; ++i) {
        cout << (dis[i] == INF ? -1 : dis[i]) << (i == n ? "\n" : " ");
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
