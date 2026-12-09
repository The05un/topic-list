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

const int N = 3e5 + 5;
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m;

struct gedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int jdg;
int dfn[N];
int low[N];
int belong[N];
int cntu, cnts;
int sta[N], top;
pir ans[N];

void dfs(int u, int in) {
    dfn[u] = low[u] = ++cntu;
    sta[++top] = u;
    for (int i = head[u]; i; i = edge[i].nxt) {
        if ((i ^ 1) == in) continue;
        int v = edge[i].to;
        if (!dfn[v]) {
            ans[i >> 1] = {u, v};
            dfs(v, i);
            low[u] = min(low[u], low[v]);
        } else if (dfn[v] < dfn[u]) {
            ans[i >> 1] = {u, v};
            if (!belong[v]) {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }
    if (low[u] == dfn[u]) {
        cnts++;
        if (cnts > 1) { jdg = 0; }
        while (top && sta[top] != u) {
            int t = sta[top--];
            belong[t] = cnts;
        }
        belong[sta[top--]] = cnts;
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = low[i] = belong[i] = 0;
    }
    cnt = 1;
    cntu = cnts = 0;
    top = 0;
    jdg = 1;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    dfs(1, 0);
    if (!jdg) {
        cout << 0 << "\n";
    } else {
        for (int i = 1; i <= m; ++i) {
            cout << ans[i].fi << " " << ans[i].se << "\n";
        }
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
