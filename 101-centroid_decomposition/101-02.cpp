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
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n;

struct tedge {
    int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int siz[N];
int vis[N];

void getsiz(int u, int fa) {
    siz[u] = 1;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == fa || vis[v]) continue;
        getsiz(v, u);
        siz[u] += siz[v];
    }
}

int getcen(int u, int fa) {
    getsiz(u, fa);
    int hf = siz[u] >> 1;
    int find = 0;
    while (!find) {
        find = 1;
        for (int i = head[u]; i; i = edge[i].nxt) {
            int v = edge[i].to;
            if (v == fa || vis[v]) continue;
            if (siz[v] > hf) {
                fa = u;
                u = v;
                find = 0;
                break;
            }
        }
    }
    return u;
}

char ans[N];

void compute(int u, int dep) {
    ans[u] = 'A' + dep;
    vis[u] = 1;
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (vis[v]) continue;
        compute(getcen(v, u), dep + 1);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = 0;
    }
    cnt = 0;
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }

    int cen = getcen(1, 0);
    compute(cen, 0);

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << (i == n ? "\n" : " ");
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