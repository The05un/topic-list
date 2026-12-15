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
    bool operator< (const edge &o) const {
        return w < o.w;
    }
}e[N];
struct inf {
    int lim;
    int id;
    bool operator< (const inf &o) const {
        return lim < o.lim;
    }
}q[N];

int fa[N];
int siz[N];

int find(int x) {
    return fa[x] = fa[x] == x ? x : find(fa[x]);
}

int getsiz(int x) {
    return siz[x] * (siz[x] - 1) / 2;
}

int ans[N];

void op() {
    int num = 0;
    int pre = 1;
    for (int i = 1; i <= m; ++i) {
        int cur = q[i].lim;
        int id = q[i].id;
        while (pre < n && e[pre].w <= cur) {
            int a = e[pre].u;
            int b = e[pre].v;
            int af = find(a);
            int bf = find(b);
            if (af == bf) continue;
            num -= getsiz(af);
            num -= getsiz(bf);
            fa[af] = bf;
            siz[bf] += siz[af];
            num += getsiz(bf);
            pre++;
        }
        ans[id] = num;
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
        siz[i] = 1;
    }
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i < n; ++i) {
        cin >> e[i].u >> e[i].v >> e[i].w;
    }
    for (int i = 1; i <= m; ++i) {
        cin >> q[i].lim;
        q[i].id = i;
    }
    sort(e + 1, e + n);
    sort(q + 1, q + m + 1);
    op();
    for (int i = 1; i <= m; ++i) {
        cout << ans[i] << (i == m ? "\n" : " ");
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