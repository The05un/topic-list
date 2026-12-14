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
const int M = 2e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;

struct gedge {
    int to, nxt;
}edge[M << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int dfn[N], low[N];
int cntu;
int sta[N], top;
vector<vector<int>> ans;

void tarjan(int u, int pre) {
    dfn[u] = low[u] = ++cntu;
    sta[++top] = u;
    for (int i = head[u]; i; i = edge[i].nxt) {
        if ((i ^ 1) == pre) continue;
        int v = edge[i].to;
        if (!dfn[v]) {
            tarjan(v, i);
            low[u] = min(low[u], low[v]);
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        int t;
        vector<int> vt;
        do {
            t = sta[top--];
            vt.push_back(t);
        } while (top && t != u);
        ans.push_back(vt);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = 0;
    }
    cnt = 1;
    cntu = top = 0;
    ans.clear();
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        a++; b++;
        addEdge(a, b);
        addEdge(b, a);
    }
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) tarjan(i, 0);
    }
    cout << ans.size() << "\n";
    for (const auto &v : ans) {
        cout << v.size() << " ";
        for (int i = 0; i < (int) v.size(); ++i) {
            cout << v[i] - 1 << (i == (int) v.size() - 1 ? "\n" : " ");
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
