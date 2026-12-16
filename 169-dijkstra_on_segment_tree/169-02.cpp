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

const int MAXN = N * 5;
int n, k;

struct rev {
    int to, nxt;
    int w;
}er[M * 30];
int headr[MAXN], cntr;

void addEdge(int u, int v, int w) {
    er[++cntr] = {u, headr[v], w};
    headr[v] = cntr;
}

struct sgt {
    int ls, rs;
}tr[MAXN];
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

int dis1[MAXN];
int vis1[MAXN];
int disn[MAXN];
int visn[MAXN];
int dist[MAXN];
int vist[MAXN];
priority_queue<pir, vector<pir>, greater<pir>> heap;

void dijkstraRev(int *dis, int *vis) {
    while (!heap.empty()) {
        pir t = heap.top(); heap.pop();
        int u = t.se;
        int d = t.fi;
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = headr[u]; i; i = er[i].nxt) {
            int v = er[i].to;
            int w = er[i].w;
            if (vis[v]) continue;
            if (dis[v] > d + w) {
                dis[v] = d + w;
                heap.push({dis[v], v});
            }
        }
    }
}

void init() {
    int v = 3 * n - 2 + 2 * k;
    for (int i = 1; i <= v; ++i) {
        headr[i] = 0;
        vis1[i] = visn[i] = vist[i] = 0;
        dis1[i] = disn[i] = dist[i] = INF;
    }
    cntr = 0;
    cntt = n;
}

void solve() {
    cin >> n >> k;
    init();
    rtout = buildOut(1, n);
    rtin = buildIn(1, n);
    for (int i = 1; i <= k; ++i) {
        int c, p, a, b;
        cin >> c >> p >> a >> b;
        rtr(c, c, a, b, p);
    }
    heap.push({0, 1});
    dis1[1] = 0;
    dijkstraRev(dis1, vis1);
    heap.push({0, n});
    disn[n] = 0;
    dijkstraRev(disn, visn);
    for (int i = 1; i <= cntt; ++i) {
        if (dis1[i] == INF || disn[i] == INF) continue;
        dist[i] = dis1[i] + disn[i];
        heap.push({dist[i], i});
    }
    dijkstraRev(dist, vist);
    for (int i = 1; i <= n; ++i) {
        cout << (dist[i] == INF ? -1 : dist[i]) << "\n";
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