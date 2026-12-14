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

const int N = 4e5 + 5;
const int M = 4e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n;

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
int cut[N];

void tarjan(int u, int rt) {
    dfn[u] = low[u] = ++cntu;
    int son = 0;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (!dfn[v]) {
            son++;
            tarjan(v, 0);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                if (!rt || son >= 2) {
                    cut[u] = 1;
                }
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = cut[i] = 0;
    }
    cnt = 1;
    cntu = 0;
}

void solve() {
    init();
    string s;
    while (getline(cin, s)) {
        stringstream ss(s);
        int u;
        if (!(ss >> u)) continue;
        if (!u) break;
        int v;
        while (ss >> v) {
            addEdge(u, v);
            addEdge(v, u);
        }
    }
    tarjan(1, 1);
    int cnt = 0;
    for (int i = 1; i <= n; ++i) {
        if (cut[i]) cnt++;
    }
    cout << cnt << "\n";
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (cin >> n) {
        if (!n) break;
        solve();
    }
    return 0;
}
