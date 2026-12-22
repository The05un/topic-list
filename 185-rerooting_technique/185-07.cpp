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

const int N = 1e6 + 5;
const int M = 2e6 + 5;
const int mod = 998244353;
const int INF = 1e9;
const f64 eps = 1e-9;

int n, m;
struct edge {
    int to, nxt;
}e[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int dp[N];

void dfs1(int u, int fa) {
    dp[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v == fa) continue;
        dfs1(v, u);
        dp[u] = dp[u] * (dp[v] + 1) % m;
    }
}

int up[N];
int ans[N];

void dfs2(int u, int fa) {
    ans[u] = up[u] * dp[u] % m;
    vector<int> son(1);
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v == fa) continue;
        son.push_back(v);
    }
    int k = son.size() - 1;
    vector<int> pre(k + 2, 1);
    vector<int> suf(k + 2, 1);
    for (int i = 1; i <= k; ++i) {
        int v = son[i];
        pre[i] = pre[i - 1] * (dp[v] + 1) % m;
    }
    for (int i = k; i >= 1; --i) {
        int v = son[i];
        suf[i] = suf[i + 1] * (dp[v] + 1) % m;
    }
    for (int i = 1; i <= k; ++i) {
        int v = son[i];
        int tmp = pre[i - 1] * suf[i + 1] % m;
        up[v] = (up[u] * tmp + 1) % m;
        dfs2(v, u);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = 0;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    dfs1(1, 0);
    up[1] = 1;
    dfs2(1, 0);
    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << "\n";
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