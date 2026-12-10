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
const int M = 1e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, q, rt;
int arr[N];

struct tedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int st[20][N];
int dep[N], power;

int dfn[N], seg[N];
int siz[N];
int cntu;

int lg2(int n) {
    int res = 0;
    while ((1LL << res) <= (n >> 1)) {
        res++;
    }
    return res;
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    st[0][u] = fa;
    for (int i = 1; i <= power; ++i) {
        st[i][u] = st[i - 1][st[i - 1][u]];
    }
    dfn[u] = ++cntu;
    seg[cntu] = u;
    siz[u] = 1;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == fa) continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
}

int lca(int a, int b) {
    int d = abs(dep[a] - dep[b]);
    if (dep[a] > dep[b]) {
        for (int i = power; i >= 0; --i) {
            if ((1 << i) > d) continue;
            d -= (1 << i);
            a = st[i][a];
        }
    } else if (dep[a] < dep[b]) {
        for (int i = power; i >= 0; --i) {
            if ((1 << i) > d) continue;
            d -= (1 << i);
            b = st[i][b];
        }
    }
    if (a == b) return a;
    for (int i = power; i >= 0; --i) {
        if (st[i][a] == st[i][b]) continue;
        a = st[i][a];
        b = st[i][b];
    }
    return st[0][a];
}

bool cmp(int x, int y) {
    return dep[x] < dep[y];
}

int dmlca(int a, int b) {
    int ra = lca(rt, a);
    int rb = lca(rt, b);
    int ab = lca(a, b);
    return max({ra, rb, ab}, cmp);
}

struct sgt {
    int sum;
    int add;
}tr[N << 2];

int ls(int p) {return p << 1;}
int rs(int p) {return p << 1 | 1;}

void up(int p) {
    tr[p].sum = tr[ls(p)].sum + tr[rs(p)].sum;
}

void build(int p, int pl, int pr) {
    tr[p].add = 0;
    if (pl == pr) {
        tr[p].sum = arr[seg[pl]];
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
}

void addtag(int p, int pl, int pr, int v) {
    tr[p].add += v;
    tr[p].sum += (pr - pl + 1) * v;
}

void down(int p, int pl, int pr) {
    if (tr[p].add) {
        int mid = (pl + pr) >> 1;
        addtag(ls(p), pl, mid, tr[p].add);
        addtag(rs(p), mid + 1, pr, tr[p].add);
        tr[p].add = 0;
    }
}

void update(int p, int pl, int pr, int L, int R, int x) {
    if (L <= pl && pr <= R) {
        addtag(p, pl, pr, x);
    } else {
        down(p, pl, pr);
        int mid = (pl + pr) >> 1;
        if (L <= mid) update(ls(p), pl, mid, L, R, x);
        if (R > mid) update(rs(p), mid + 1, pr, L, R, x);
        up(p);
    }
}

int query(int p, int pl, int pr, int L, int R) {
    if (L <= pl && pr <= R) {
        return tr[p].sum;
    } else {
        down(p, pl, pr);
        int mid = (pl + pr) >> 1;
        int res = 0;
        if (L <= mid) res += query(ls(p), pl, mid, L, R);
        if (R > mid) res += query(rs(p), mid + 1, pr, L, R);
        return res;
    }
}

bool isans(int u) {
    return dfn[u] <= dfn[rt] && dfn[rt] + siz[rt] <= dfn[u] + siz[u];
}

int jump(int u) {
    int d = dep[rt] - dep[u] - 1;
    int t = rt;
    for (int i = power; i >= 0; --i) {
        if ((1 << i) > d) continue;
        d -= (1 << i);
        t = st[i][t];
    }
    return t;
}

int subquery(int u) {
    if (u == rt) {
        return tr[1].sum;
    } else if (!isans(u)) {
        return query(1, 1, n, dfn[u], dfn[u] + siz[u] - 1);
    } else {
        int p = jump(u);
        return tr[1].sum - query(1, 1, n, dfn[p], dfn[p] + siz[p] - 1);
    }
}

void subadd(int a, int b, int v) {
    int u = dmlca(a, b);
    if (u == rt) {
        addtag(1, 1, n, v);
    } else if (!isans(u)) {
        update(1, 1, n, dfn[u], dfn[u] + siz[u] - 1, v);
    } else {
        int p = jump(u);
        if (dfn[p] - 1) update(1, 1, n, 1, dfn[p] - 1, v);
        if (dfn[p] + siz[p] <= n) update(1, 1, n, dfn[p] + siz[p], n, v);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = cntu = 0;
    power = lg2(n);
    rt = 1;
}

void solve() {
    cin >> n >> q;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    dfs(1, 0);
    build(1, 1, n);
    for (int i = 1; i <= q; ++i) {
        int op; cin >> op;
        if (op == 1) {
            int v; cin >> v;
            rt = v;
        } else if (op == 2) {
            int a, b, x;
            cin >> a >> b >> x;
            subadd(a, b, x);
        } else {
            int v; cin >> v;
            cout << subquery(v) << "\n";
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
