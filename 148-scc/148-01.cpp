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
int sta[N], top;
vector<vector<int>> scc;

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
        cnts++;
        int t;
        vector<int> v;
        do {
            t = sta[top--];
            v.push_back(t);
            belong[t] = cnts;
        } while (top && t != u);
        scc.push_back(v);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = 0;
        belong[i] = 0;
    }
    cnt = cntu = cnts = 0;
    top = 0;
    scc.clear();
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        a++; b++;
        addEdge(a, b);
    }
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) tarjan(i);
    }
    cout << cnts << "\n";
    for (int i = cnts - 1; i >= 0; --i) {
        int sz = scc[i].size();
        cout << sz << " ";
        for (int j = 0; j < sz; ++j) {
            cout << scc[i][j] - 1 << (j == sz - 1 ? "\n" : " ");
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
