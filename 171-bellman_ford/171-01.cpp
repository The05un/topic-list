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

const int N = 1000 + 5;
const int M = 2e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m, q, s;
int a[M], b[M], c[M];

struct edge {
    int to, nxt;
}e[M];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int dis[N];
queue<int> qq;

void bellman_ford(int s) {
    while (s--) {
        int cnt = 0;
        for (int i = 1; i <= m; ++i) {
            int u = a[i];
            int v = b[i];
            int w = c[i];
            if (dis[u] == INF) continue;
            if (dis[v] > dis[u] + w) {
                if (!s) qq.push(v);
                dis[v] = dis[u] + w;
                cnt++;
            }
        }
        if (!cnt) break;
    }
}

int vis[N];

void bfs() {
    while (!qq.empty()) {
        int u = qq.front(); qq.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = head[u]; i; i = e[i].nxt) {
            int v = e[i].to;
            if (vis[v]) continue;
            qq.push(v);
        }
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = 0;
        dis[i] = (i == s ? 0 : INF);
    }
    cnt = 0;
    while (!qq.empty()) qq.pop();
}

void solve() {
    s++;
    init();
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i] >> c[i];
        a[i]++; b[i]++;
        addEdge(a[i], b[i]);
    }
    bellman_ford(n);
    bfs();
    for (int i = 1; i <= q; ++i) {
        int x; cin >> x; x++;
        if (vis[x]) {
            cout << "-Infinity\n";
        } else {
            if (dis[x] == INF) {
                cout << "Impossible\n";
            } else {
                cout << dis[x] << "\n";
            }
        }
    }
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (cin >> n >> m >> q >> s) {
        if (!n && !m && !q && !s) break;
        solve();
    }
    return 0;
}
