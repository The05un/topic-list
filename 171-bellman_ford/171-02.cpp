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

const int N = 2500 + 5;
const int M = 5000 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m, s;
int a[M], b[M], c[M];
struct edge {
    int to, nxt;
}e[M];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int vis[N];

void bfs() {
    queue<int> q;
    q.push(n);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = head[u]; i; i = e[i].nxt) {
            int v = e[i].to;
            if (vis[v]) continue;
            q.push(v);
        }
    }
}

int dis[N];

void bf(int s) {
    while (s--) {
        int jdg = 0;
        for (int i = 1; i <= m; ++i) {
            int u = a[i];
            int v = b[i];
            int w = c[i];
            if (dis[u] == -INF) continue;
            if (dis[v] < dis[u] + w) {
                dis[v] = dis[u] + w;
                jdg = 1;
                if (!s && vis[v]) {
                    cout << -1 << "\n";
                    return;
                }
            }
        }
        if (!jdg) break;
    }
    cout << dis[n] << "\n";
}

void init() {
    s = 1;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = 0;
        dis[i] = (i == s ? 0 : -INF);
    }
    cnt = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i] >> c[i];
        addEdge(b[i], a[i]);
    }
    bfs();
    bf(n);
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