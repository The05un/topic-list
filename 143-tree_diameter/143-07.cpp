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

int n;

struct tedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int diss[N];
int dist[N];
int dimx[N];

void dfs(int u, int fa, int d, int *dis) {
    dis[u] = d;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == fa) continue;
        dfs(v, u, d + 1, dis);
    }
}

int num[N];

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        num[i] = 0;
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
    dfs(1, 0, 0, diss);
    int s = 1;
    for (int i = 1; i <= n; ++i) {
        if (diss[i] > diss[s]) s = i;
    }
    dfs(s, 0, 0, diss);
    int t = 1;
    for (int i = 1; i <= n; ++i) {
        if (diss[i] > diss[t]) t = i;
    }
    dfs(t, 0, 0, dist);
    for (int i = 1; i <= n; ++i) {
        dimx[i] = max(diss[i], dist[i]);
        num[dimx[i]]++;
    }
    for (int i = 1; i <= n; ++i) {
        num[i + 1] += num[i];
        cout << min(num[i - 1] + 1, n) << (i == n ? "\n" : " ");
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