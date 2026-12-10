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

const int bit = 31;
int q;
struct inf {
    int a, b;
    int t;
}a[N];
int cntq, cntu;

struct tedge {
    int to, nxt;
    int w;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v, int w) {
    edge[++cnt].to = v;
    edge[cnt].w = w;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int rox[N];
int dfn[N], seg[N];
int siz[N];
int ccnt;

void dfs(int u, int fa, int pre) {
    dfn[u] = ++ccnt;
    seg[ccnt] = u;
    siz[u] = 1;
    rox[u] = rox[fa] ^ pre;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        int w = edge[i].w;
        if (v == fa) continue;
        dfs(v, u, w);
        siz[u] += siz[v];
    }
}

struct sgt {
    int ls, rs;
    int val;
}trs[N << 6];
int cnts;

void up(int p) {
    trs[p].val = min(trs[trs[p].ls].val, trs[trs[p].rs].val);
}

int build(int p, int pl, int pr, vector<pir> & vp) {
    int rt = ++cnts;
    if (pl == pr) {
        trs[rt].val = vp[pl - 1].se;
    } else {
        int mid = (pl + pr) >> 1;
        trs[rt].ls = build(trs[rt].ls, pl, mid, vp);
        trs[rt].rs = build(trs[rt].rs, mid + 1, pr, vp);
        up(rt);
    }
    return rt;
}

int query(int p, int pl, int pr, int L, int R) {
    if (L <= pl && pr <= R) {
        return trs[p].val;
    } else {
        int mid = (pl + pr) >> 1;
        int res = INF;
        if (L <= mid) res = min(res, query(trs[p].ls, pl, mid, L, R));
        if (R > mid) res = min(res, query(trs[p].rs, mid + 1, pr, L, R));
        return res;
    }
}

struct trie {
    int s[2];
    int rt;
    vector<pir> vp;
}tr[N << 4];
int cntt;

void insert(int v) {
    int u = 0;
    int x = rox[v];
    for (int i = bit; i >= 0; --i) {
        int b = (x >> i) & 1;
        if (!tr[u].s[b]) {
            tr[u].s[b] = ++cntt;
            tr[cntt] = {};
        }
        u = tr[u].s[b];
        tr[u].vp.push_back({dfn[v], v});
    }
}

void tdfs(int u) {
    int sz = tr[u].vp.size();
    if (u) tr[u].rt = build(1, 1, sz, tr[u].vp);
    for (int x : {0, 1}) {
        if (tr[u].s[x]) tdfs(tr[u].s[x]);
    }
}

void init() {
    for (int i = 1; i <= q; ++i) {
        head[i] = 0;
    }
    cnt = cntq = cntt = 0;
    ccnt = 0;
    cntu = 1;
    cnts = 0;
}

void solve() {
    cin >> q;
    init();
    for (int i = 1; i <= q; ++i) {
        string op;
        int x, y;
        cin >> op >> x >> y;
        if (op == "Add") {
            int u = ++cntu;
            addEdge(u, x, y);
            addEdge(x, u, y);
        } else {
            a[++cntq].a = x;
            a[cntq].b = y;
            a[cntq].t = cntu;
        }
    }
    dfs(1, 0, 0);
    for (int i = 1; i <= cntu; ++i) {
        insert(seg[i]);
    }
    tdfs(0);
    for (int i = 1; i <= cntq; ++i) {
        int ans = 0;
        int aa = a[i].a;
        int b = a[i].b;
        int t = a[i].t;
        int l = dfn[b], r = dfn[b] + siz[b] - 1;
        int xora = rox[aa];
        int u = 0;
        for (int j = bit; j >= 0; --j) {
            int bt = (xora >> j) & 1;
            int son = tr[u].s[bt];
            if (tr[u].s[bt ^ 1]) {
                int so = tr[u].s[bt ^ 1];
                const vector<pir> & vp = tr[so].vp;
                int sz = vp.size();
                int pl = lower_bound(vp.begin(), vp.end(), pir{l, 0}) - vp.begin() + 1;
                int pr = lower_bound(vp.begin(), vp.end(), pir{r + 1, 0}) - vp.begin();
                if (pl <= pr) {
                    int mn = query(tr[so].rt, 1, sz, pl, pr);
                    if (mn <= t) {
                        son = so;
                        ans |= (1 << j);
                    }
                }
            }
            u = son;
        }
        cout << ans << "\n";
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