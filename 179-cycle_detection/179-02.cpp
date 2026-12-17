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
}e[M];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int vis[N];
int pre[N];
vector<int> ans;

int dfs(int u) {
    vis[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (!vis[v]) {
            pre[v] = u;
            if (dfs(v)) return 1;
        } else if (vis[v] == 1) {
            ans.clear();
            ans.push_back(v);
            for (int j = u; j != v; j = pre[j]) {
                ans.push_back(j);
            }
            ans.push_back(v);
            return 1;
        }
    }
    vis[u] = 2;
    return 0;
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = 0;
    }
    cnt = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
    }
    for (int i = 1; i <= n; ++i) {
        if (!vis[i] && dfs(i)) {
            cout << ans.size() << "\n";
            reverse(ans.begin(), ans.end());
            for (int x : ans) {
                cout << x << " ";
            }
            cout << "\n";
            return;
        }
    }
    cout << "IMPOSSIBLE\n";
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
