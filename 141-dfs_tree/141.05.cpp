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

int dfn[N];
int cntu;
map<int, vector<int>> mp;
int ans;

bool dfs(int u, int fa, int in) {
    dfn[u] = ++cntu;
    int e = 0;
    for (int i = head[u]; i; i = edge[i].nxt) {
        if ((i ^ 1) == in) continue;
        int v = edge[i].to;
        if (!dfn[v]) {
            bool t = dfs(v, u, i);
            if (t) {
                mp[u].push_back(v);
                e++;
            }
        } else if (dfn[v] < dfn[u]) {
            mp[u].push_back(v);
            e++;
        }
    }
    if (e & 1) {
        if (fa) { mp[u].push_back(fa); e++; }
        ans += e / 2;
        return 0;
    } else {
        ans += e / 2;
        return 1;
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = 0;
    }
    cnt = 1;
    cntu = 0;
    ans = 0;
    mp.clear();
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
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) dfs(i, 0, 0);
    }
    cout << ans << "\n";
    for (auto &c : mp) {
        int u = c.fi;
        auto &v = c.se;
        int sz = v.size();
        for (int i = 0; i < sz; i += 2) {
            if (i + 1 >= sz) continue;
            cout << v[i] << " " << u << " " << v[i + 1] << "\n";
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