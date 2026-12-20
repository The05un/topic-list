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

int n;
struct edge {
    int to, nxt;
}e[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int dis1[N];
int choo[N];
int dis2[N];

void dfs1(int u, int fa) {
    dis1[u] = dis2[u] = 0;
    choo[u] = 0;
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v == fa) continue;
        dfs1(v, u);
        if (dis1[v] + 1 > dis1[u]) {
            dis2[u] = dis1[u];
            dis1[u] = dis1[v] + 1;
            choo[u] = v;
        } else if (dis1[v] + 1 > dis2[u]) {
            dis2[u] = dis1[v] + 1;
        }
    }
}

int up[N];
int ans[N];

void dfs2(int u, int fa) {
    ans[u] = max(dis1[u], up[u]);
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v == fa) continue;
        if (choo[u] == v) {
            up[v] = max(up[u], dis2[u]) + 1;
        } else {
            up[v] = max(up[u], dis1[u]) + 1;
        }
        dfs2(v, u);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = 0;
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
    up[1] = 0;
    dfs2(1, 0);
    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << (i == n ? "\n" : " ");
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
