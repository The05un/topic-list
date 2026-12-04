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

int n, q;

struct tedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

struct tree {
    int fa, son;
    int dep, siz;
    int top, dfn;
}tr[N];
int seg[N], cntu;

void dfs1(int u, int fa) {
    tr[u].fa = fa;
    tr[u].dep = tr[fa].dep + 1;
    tr[u].siz = 1;
    tr[u].son = 0;
    int tmp = 0;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == fa) continue;
        dfs1(v, u);
        tr[u].siz += tr[v].siz;
        if (tr[v].siz > tmp) {
            tmp = tr[v].siz;
            tr[u].son = v;
        }
    }
}

void dfs2(int u, int t) {
    tr[u].top = t;
    tr[u].dfn = ++cntu;
    seg[cntu] = u;
    if (!tr[u].son) return;
    dfs2(tr[u].son, t);
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == tr[u].fa || v == tr[u].son) continue;
        dfs2(v, v);
    }
}

struct sgt {
    int mx;
    int add;
}t[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
    t[p].mx = max(t[ls(p)].mx, t[rs(p)].mx);
}

void build(int p, int pl, int pr) {
    t[p].add = 0;
    if (pl == pr) {
        t[p].mx = 0;
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
}

void addtag(int p, int v) {
    t[p].add += v;
    t[p].mx += v;
}

void down(int p) {
    if (t[p].add) {
        addtag(ls(p), t[p].add);
        addtag(rs(p), t[p].add);
        t[p].add = 0;
    }
}

void update(int p, int pl, int pr, int L, int R, int v) {
    if (L <= pl && pr <= R) {
        addtag(p, v);
    } else {
        down(p);
        int mid = (pl + pr) >> 1;
        if (L <= mid) update(ls(p), pl, mid, L, R, v);
        if (R > mid) update(rs(p), mid + 1, pr, L, R, v);
        up(p);
    }
}

int query(int p, int pl, int pr, int L, int R) {
    if (L <= pl && pr <= R) {
        return t[p].mx;
    } else {
        down(p);
        int mid = (pl + pr) >> 1;
        int res = -INF;
        if (L <= mid) res = max(res, query(ls(p), pl, mid, L, R));
        if (R > mid) res = max(res, query(rs(p), mid + 1, pr, L, R));
        return res;
    }
}

void subadd(int x, int v) {
    update(1, 1, n, tr[x].dfn, tr[x].dfn + tr[x].siz - 1, v);
}

int pathquery(int a, int b) {
    int res = -INF;
    while (tr[a].top != tr[b].top) {
        if (tr[tr[a].top].dep >= tr[tr[b].top].dep) {
            res = max(res, query(1, 1, n, tr[tr[a].top].dfn, tr[a].dfn));
            a = tr[tr[a].top].fa;
        } else {
            res = max(res, query(1, 1, n, tr[tr[b].top].dfn, tr[b].dfn));
            b = tr[tr[b].top].fa;
        }
    }
    res = max(res, query(1, 1, n, min(tr[a].dfn, tr[b].dfn), max(tr[a].dfn, tr[b].dfn)));
    return res;
}


void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = cntu = 0;
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }

    dfs1(1, 0);
    dfs2(1, 1);
    build(1, 1, n);

    cin >> q;
    for (int i = 1; i <= q; ++i) {
        string s;
        cin >> s;
        if (s == "add") {
            int x, v;
            cin >> x >> v;
            subadd(x, v);
        } else {
            int a, b;
            cin >> a >> b;
            cout << pathquery(a, b) << "\n";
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
