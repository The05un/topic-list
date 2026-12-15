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
const f64 eps = 1e-9;

int n, m;
struct edge {
    int u, v;
    int w;
}e[M];

int fa[N];

int find(int x) {
    return fa[x] = fa[x] == x ? x : find(fa[x]);
}

void init() {
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
    }
}

bool check(int mask) {
    init();
    for (int i = 1; i <= m; ++i) {
        if ((mask & e[i].w) != e[i].w) continue;
        int af = find(e[i].u);
        int bf = find(e[i].v);
        if (af == bf) continue;
        fa[af] = bf;
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i) {
        if (fa[i] == i) cnt++;
    }
    return cnt > 1 ? 0 : 1;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> e[i].u >> e[i].v >> e[i].w;
    }
    int mask = (1 << 30) - 1;
    for (int i = 29; i >= 0; --i) {
        int tmp = mask & ~(1LL << i);
        if (check(tmp)) mask = tmp;
    }
    cout << mask << "\n";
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