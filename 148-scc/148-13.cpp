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

const int N = 5e5 + 5;
const int M = 2e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;
int arr[N];
int a[N], b[N];

struct gedge {
    int to, nxt;
}edge[M];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int dfn[N], low[N];
int cntu;
int belong[N], cnts;
int val[N];
int sta[N], top;

void tarjan(int u) {
    dfn[u] = low[u] = ++cntu;
    sta[++top] = u;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else {
            if (!belong[v]) {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }
    if (low[u] == dfn[u]) {
        ++cnts;
        int t;
        do {
            t = sta[top--];
            belong[t] = cnts;
            val[cnts] += arr[t];
        } while (top && t != u);
    }
}

struct tedge {
    int to, nxt;
}edget[M];
int headt[N], cntt;

void addEdget(int u, int v) {
    edget[++cntt].to = v;
    edget[cntt].nxt = headt[u];
    headt[u] = cntt;
}

int dp[N];

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = headt[i] = 0;
        dfn[i] = 0;
        belong[i] = 0;
        val[i] = 0;
    }
    cnt = cntu = cnts = 0;
    cntt = 0;
    top = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i];
        addEdge(a[i], b[i]);
    }
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) tarjan(i);
    }
    for (int i = 1; i <= m; ++i) {
        int ba = belong[a[i]];
        int bb = belong[b[i]];
        if (ba == bb) continue;
        addEdget(ba, bb);
    }
    int ans = 0;
    for (int u = 1; u <= cnts; ++u) {
        dp[u] = val[u];
        for (int i = headt[u]; i; i = edget[i].nxt) {
            int v = edget[i].to;
            dp[u] = max(dp[u], val[u] + dp[v]);
        }
        ans = max(ans, dp[u]);
    }
    cout << ans << "\n";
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
