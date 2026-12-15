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
const int mod = 998244353;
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

int vis[N][2];
int dist[N][2];
struct inf {
    int d;
    int u, s;
    inf(int a, int b, int c) : d(a), u(b), s(c) {}
    bool operator< (const inf &o) const {
        return d > o.d;
    }
};
priority_queue<inf> heap;

void dijkstra() {
    heap.push(inf(0, 1, 0));
    dist[1][0] = 0;
    while (!heap.empty()) {
        inf t = heap.top(); heap.pop();
        int d = t.d;
        int u = t.u;
        int s = t.s;
        if (vis[u][s]) continue;
        vis[u][s] = 1;
        if (u == n) {
            cout << d << "\n";
            return;
        }
        for (int i = head[u]; i; i = e[i].nxt) {
            int v = e[i].to;
            int w = e[i].w;
            if (!s) {
                if (!vis[v][0]) {
                    if (dist[v][0] > d + w) {
                        dist[v][0] = d + w;
                        heap.push(inf(d + w, v, 0));
                    }
                }
                if (!vis[v][1]) {
                    if (dist[v][1] > d + w / 2) {
                        dist[v][1] = d + w / 2;

                        heap.push(inf(d + w / 2, v, 1));
                    }
                }
            } else {
                if (!vis[v][1]) {
                    if (dist[v][1] > d + w) {
                        dist[v][1] = d + w;
                        heap.push(inf(d + w, v, 1));
                    }
                }
            }
        }
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i][0] = vis[i][1] = 0;
        dist[i][0] = dist[i][1] = INF;
    }
    cnt = 0;
    while (!heap.empty()) heap.pop();
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        addEdge(a, b, c);
        addEdge(b, a, c);
    }
    dijkstra();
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
