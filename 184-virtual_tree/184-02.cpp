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
const int M = 3e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q;

struct edge {
    int to, nxt;
}e[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int st[20][N];
int dep[N], power;
int dfn[N], cntu;

int lg2(int x) {
    int res = 0;
    while ((1 << res) <= (x >> 1)) {
        res++;
    }
    return res;
}

void dfs(int u, int fa) {
    dfn[u] = ++cntu;
    dep[u] = dep[fa] + 1;
    st[0][u] = fa;
    for (int i = 1; i <= power; ++i) {
        st[i][u] = st[i - 1][st[i - 1][u]];
    }
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v == fa) continue;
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
    }
    if (dep[a] > dep[b]) {
        for (int i = power; i >= 0; --i) {
            if ((1 << i) > d) continue;
            d -= (1 << i);
            a = st[i][a];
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

struct edgev {
    int to, nxt;
}ev[N << 1];
int headv[N], cntv;

void addEdgev(int u, int v) {
    ev[++cntv] = {v, headv[u]};
    headv[u] = cntv;
}

bool cmp(int i, int j) {
    return dfn[i] < dfn[j];
}

vector<int> p;
vector<int> pp;

int build() {
    sort(p.begin(), p.end(), cmp);
    for (int i = 0; i < (int) p.size(); ++i) {
        pp.push_back(p[i]);
        if (i + 1 < (int) p.size()) pp.push_back(lca(p[i], p[i + 1]));
    }
    sort(pp.begin(), pp.end(), cmp);
    int num = unique(pp.begin(), pp.end()) - pp.begin();
    cntv = 0;
    for (int i = 0; i < num; ++i) {
        headv[pp[i]] = 0;
    }
    for (int i = 1; i < num; ++i) {
        addEdgev(lca(pp[i - 1], pp[i]), pp[i]);
    }
    return pp[0];
}

int siz[N];
int cost[N];
int iskey[N];

void treedp(int u) {
    siz[u] = cost[u] = 0;
    for (int i = headv[u]; i; i = ev[i].nxt) {
        int v = ev[i].to;
        treedp(v);
        cost[u] += cost[v];
        siz[u] += siz[v];
    }
    if (iskey[u]) {
        cost[u] += siz[u];
        siz[u] = 1;
    } else if (siz[u] > 1) {
        cost[u]++;
        siz[u] = 0;
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = cntu = 0;
    power = lg2(n);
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
    dfs(1, 0);
    cin >> q;
    for (int i = 1; i <= q; ++i) {
        int k; cin >> k;
        p.clear();
        pp.clear();
        for (int j = 1; j <= k; ++j) {
            int x; cin >> x;
            iskey[x] = 1;
            p.push_back(x);
        }
        int ck = 1;
        for (int k = 0; k < (int) p.size(); ++k) {
            if (iskey[st[0][p[k]]]) {
                ck = 0; break;
            }
        }
        int ans = -1;
        if (ck) {
            int rt = build();
            treedp(rt);
            ans = cost[rt];
        }
        for (int k = 0; k < (int) p.size(); ++k) {
            iskey[p[k]] = 0;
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