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

int n;

struct tedge {
    int to, nxt;
    int id;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v, int i) {
    edge[++cnt].to = v;
    edge[cnt].id = i;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

map<int, vector<int>> mp;
int mxv;

void dfs(int u, int fa, int t) {
    int cnt = 0;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        int id = edge[i].id;
        if (v == fa) continue;
        ++cnt;
        if (cnt == t) ++cnt;
        mxv = max(mxv, cnt);
        mp[cnt].push_back(id);
        dfs(v, u, cnt);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    cnt = 0;
    mxv = 0;
    mp.clear();
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b, i);
        addEdge(b, a, i);
    }
    dfs(1, 0, 0);
    cout << mxv << "\n";
    for (const auto &c : mp) {
        const auto &v = c.se;
        cout << v.size();
        for (auto x : v) {
            cout << " " << x;
        }
        cout << "\n";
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