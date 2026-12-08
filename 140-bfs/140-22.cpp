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
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n;
int p[N];

struct tedge {
    int to, nxt;
    int id;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int vis[N];

bool bfs() {
    if (p[1] != 1) return 0;
    vis[1] = 1;
    int r = 2;
    for (int i = 1; i <= n; ++i) {
        int u = p[i];
        int s = 0;
        for (int e = head[u]; e; e = edge[e].nxt) {
            int v = edge[e].to;
            if (vis[v]) continue;
            vis[v] = u;
            s++;
        }
        for (int j = 0; j < s; ++j) {
            if (r > n || vis[p[r]] != u) return 0;
            ++r;
        }
    }
    return 1;
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = 0;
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
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
    }
    if (bfs()) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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