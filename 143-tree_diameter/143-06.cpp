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
int c[N];

struct tedge {
    int to, nxt;
    int w;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
    edge[cnt].w = (c[u] != c[v]);
}

int len[N];
int d;

void treedp(int u, int fa) {
    len[u] = 0;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        int w = edge[i].w;
        if (v == fa) continue;
        treedp(v, u);
        int cur = len[v] + w;
        d = max(d, len[u] + cur);
        len[u] = max(len[u], cur);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = 0;
    d = 0;
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> c[i];
    }
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    treedp(1, 0);
    cout << (d + 1) / 2 << "\n";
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