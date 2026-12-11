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

int n, q;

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

int gd[20][N];
int st[20][N];
int dep[N], power;
int f[N];

void dfs(int u, int fa, int w) {
    f[u] = w;
    dep[u] = dep[fa] + 1;
    st[0][u] = fa;
    for (int i = 1; i <= power; ++i) {
        st[i][u] = st[i - 1][st[i - 1][u]];
    }
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        int w = edge[i].w;
        if (v == fa) continue;
        dfs(v, u, w);
    }
}

void prepare() {
    for (int i = 1; i <= n; ++i) {
        gd[0][i] = f[i];
    }
    for (int i = 1; i <= power; ++i){
        for (int j = 1; j <= n; ++j) {
            gd[i][j] = __gcd(gd[i - 1][j], gd[i - 1][st[i - 1][j]]);
        }
    }
}

int query(int u, int p) {
    int d = dep[u] - 1;
    for (int i = power; i >= 0; --i) {
        if ((1 << i) > d || gd[i][u] % p != 0) continue;
        d -= (1 << i);
        u = st[i][u];
    }
    return u;
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = 0;
    power = log2(n);
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i < n; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        addEdge(a, b, c);
        addEdge(b, a, c);
    }
    dfs(1, 0, 0);
    prepare();
    cin >> q;
    for (int i = 1; i <= q; ++i) {
        int x, p;
        cin >> x >> p;
        cout << query(x, p) << "\n";
    }
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
    cin >> T;
    for (int i = 1; i <= T; ++i) {
        cout << "Case "<< i << ":\n";
        solve();
    }
    return 0;
}
