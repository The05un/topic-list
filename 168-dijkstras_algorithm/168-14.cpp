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
const int M = 2e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;

struct edge {
    int to, nxt;
    int w;
}e[M << 1];
int head[N], cnt;

void addEdge(int u, int v, int w) {
    e[++cnt] = {v, head[u], w};
    head[u] = cnt;
}

int dis[N];
int num[N];
int mx[N];
int mn[N];
int vis[N];
struct inf {
    int u;
    int d;
    inf(int a, int b) : u(a), d(b) {}
    bool operator< (const inf &o) const {
        return d > o.d;
    }
};
priority_queue<inf> heap;

void dijkstra() {
    heap.push(inf(1, 0));
    dis[1] = 0;
    num[1] = 1;
    mx[1] = 0;
    mn[1] = 0;
    while (!heap.empty()) {
        inf t = heap.top(); heap.pop();
        int u = t.u;
        int d = t.d;
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = head[u]; i; i = e[i].nxt) {
            int v = e[i].to;
            int w = e[i].w;
            if (dis[v] > d + w) {
                dis[v] = d + w;
                num[v] = num[u];
                mx[v] = mx[u] + 1;
                mn[v] = mn[u] + 1;
                heap.push(inf(v, d + w));
            } else if (dis[v] == d + w) {
                num[v] = (num[v] + num[u]) % mod;
                mx[v] = max(mx[v], mx[u] + 1);
                mn[v] = min(mn[v], mn[u] + 1);
            }
        }
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dis[i] = INF;
        num[i] = 0;
        mx[i] = -INF;
        mn[i] = INF;
        vis[i] = 0;
    }
    cnt = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        addEdge(a, b, c);
    }
    dijkstra();
    cout << dis[n] << " " << num[n] << " " << mn[n] << " " << mx[n] << "\n";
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