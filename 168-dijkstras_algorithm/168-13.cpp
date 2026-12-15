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

int n, m, k;

struct edge {
    int to, nxt;
    int w;
}e[M << 1];
int head[N], cnt;

void addEdge(int u, int v, int w) {
    e[++cnt] = {v, head[u], w};
    head[u] = cnt;
}

int vis[N];
struct inf {
    int d;
    int u;
    inf(int a, int b) : d(a), u(b) {}
    bool operator< (const inf &o) const {
        return d > o.d;
    }
};
priority_queue<inf> heap;

void dijkstra() {
    heap.push(inf(0, 1));
    while (!heap.empty()) {
        inf t = heap.top(); heap.pop();
        int d = t.d;
        int u = t.u;
        if (vis[u] >= k) continue;
        vis[u]++;
        if (u == n) {
            cout << d << "\n";
            if (vis[u] == k) return;
        }
        for (int i = head[u]; i; i = e[i].nxt) {
            int v = e[i].to;
            int w = e[i].w;
            heap.push(inf(d + w, v));
        }
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = 0;
    }
    cnt = 0;
    while (!heap.empty()) heap.pop();
}

void solve() {
    cin >> n >> m >> k;
    init();
    for (int i = 1; i <= m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        addEdge(a, b, c);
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
