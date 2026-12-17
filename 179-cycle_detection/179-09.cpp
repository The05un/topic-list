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
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n;
struct edge {
    int to, nxt;
}e[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    e[++cnt] = {v, head[u]};
    head[u] = cnt;
}

int dfn[N], cntu;
int pre[N];
int crcl[N];

void dfs(int u, int in) {
    dfn[u] = ++cntu;
    for (int i = head[u]; i; i = e[i].nxt) {
        if ((i ^ 1) == in) continue;
        int v = e[i].to;
        if (!dfn[v]) {
            pre[v] = u;
            dfs(v, i);
        } else if (dfn[v] < dfn[u]) {
            crcl[v] = 1;
            for (int i = u; i != v; i = pre[i]) {
                crcl[i] = 1;
            }
        }
    }
}

int siz[N];

void treedp(int u, int fa) {
    siz[u] = 1;
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        if (v == fa || crcl[v]) continue;
        treedp(v, u);
        siz[u] += siz[v];
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = 0;
        crcl[i] = 0;
    }
    cnt = 1;
    cntu = 0;
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i <= n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    dfs(1, 0);
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (crcl[i]) {
            treedp(i, 0);
            ans += siz[i] * (n - siz[i]) + (siz[i] - 1) * siz[i] / 2;
        }
        
    }
    cout << ans << "\n";
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}