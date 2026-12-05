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
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q;
int a[N], b[N];

struct tedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

struct hld {
    int fa, son;
    int siz, dep;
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
    pir f;
    pir b;
}t[N << 2];

pir join(pir a, pir b) {
    return {b.fi * a.fi % mod, (b.fi * a.se % mod + b.se) % mod};
}

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
    t[p].f = join(t[ls(p)].f, t[rs(p)].f);
    t[p].b = join(t[rs(p)].b, t[ls(p)].b);
}

void build(int p, int pl, int pr) {
    if (pl == pr) {
        t[p].b = t[p].f = {a[seg[pl]], b[seg[pl]]};
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
}

void update(int p, int pl, int pr, int x, int a, int b) {
    if (pl == pr) {
        t[p].f = t[p].b = {a, b};
    } else {
        int mid = (pl + pr) >> 1;
        if (x <= mid) update(ls(p), pl, mid, x, a, b);
        else update(rs(p), mid + 1, pr, x, a, b);
        up(p);
    }
}

void query1(int p, int pl, int pr, int L, int R, pir &r) {
    if (L <= pl && pr <= R) {
        r = join(r, t[p].f);
    } else {
        int mid = (pl + pr) >> 1;
        if (L <= mid) query1(ls(p), pl, mid, L, R, r);
        if (R > mid) query1(rs(p), mid + 1, pr, L, R, r);
    }
}

void query2(int p, int pl, int pr, int L, int R, pir &l) {
    if (L <= pl && pr <= R) {
        l = join(t[p].b, l);
    } else {
        int mid = (pl + pr) >> 1;
        if (L <= mid) query2(ls(p), pl, mid, L, R, l);
        if (R > mid) query2(rs(p), mid + 1, pr, L, R, l);
    }
}

int querypath(int a, int b, int x) {
    pir l = {1, 0};
    pir r = {1, 0};
    while (tr[a].top != tr[b].top) {
        pir tmp = {1, 0};
        if (tr[tr[a].top].dep >= tr[tr[b].top].dep) {
            query2(1, 1, n, tr[tr[a].top].dfn, tr[a].dfn, tmp);
            l = join(l, tmp);
            a = tr[tr[a].top].fa;
        } else {
            query1(1, 1, n, tr[tr[b].top].dfn, tr[b].dfn, tmp);
            r = join(tmp, r);
            b = tr[tr[b].top].fa;
        }
    }
    pir tmp = {1, 0};
    if (tr[a].dep < tr[b].dep) {
        query1(1, 1, n, min(tr[a].dfn, tr[b].dfn), max(tr[a].dfn, tr[b].dfn), tmp);
    } else {
        query2(1, 1, n, min(tr[a].dfn, tr[b].dfn), max(tr[a].dfn, tr[b].dfn), tmp);
    }
    l = join(l, tmp);
    pir res = join(l, r);
    return (res.fi * x % mod + res.se) % mod;
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = cntu = 0;
}

void solve() {
    cin >> n >> q;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> b[i];
    }
    for (int i = 1; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        x++; y++;
        addEdge(x, y);
        addEdge(y, x);
    }

    dfs1(1, 0);
    dfs2(1, 1);
    build(1, 1, n);

    for (int i = 1; i <= q; ++i) {
        int op; cin >> op;
        if (op) {
            int a, b, x;
            cin >> a >> b >> x;
            a++; b++;
            cout << querypath(a, b, x) << "\n";
        } else {
            int p, a, b;
            cin >> p >> a >> b;
            p++;
            update(1, 1 ,n, tr[p].dfn, a, b);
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