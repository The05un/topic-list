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
const int M = 3e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, k;
int x, y;
struct edge {
    int to, nxt;
}e[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int vis[N];
int siz[N];
int dep[N];

void dfs(int u, int fa) {
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v == fa) continue;
        dfs(v, u);
        if (vis[v]) {
            vis[u] = 1;
            siz[u] += siz[v];
        }
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        vis[i] = 0;
        head[i] = 0;
    }
    cnt = 0;
}

void solve() {
    cin >> n >> k;
    cin >> x >> y;
    init();
    for (int i = 1; i <= k; ++i) {
        int p; cin >> p;
        vis[p] = 1;
    }
    vis[y] = 1;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    dep[x] = 0;
    int ans = 0;
    for (int i = head[x]; i; i = e[i].nxt) {
        int v = e[i].to;
        dfs(v, x);
        if (vis[v]) ans += siz[v];
    }
    cout << (ans << 1) - dep[y] << "\n";
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
