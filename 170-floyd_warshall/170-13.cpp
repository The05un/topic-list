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

const int N = 50 + 5;
const int M = 2e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;
struct point {
    f64 x, y;
}p[N];

f64 getdis(int a, int b) {
    int dx = p[a].x - p[b].x;
    int dy = p[a].y - p[b].y;
    return sqrt(dx * dx + dy * dy);
}

f64 dis[N][N];
int vis[N][N];

void floyd() {
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (dis[i][k] == INF || dis[k][j] == INF) continue;
                dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
            }
        }
    }
}

void compute() {
    f64 bst = 1.0;
    f64 len = INF;
    int uu = -1, vv = -1;
    for (int u = 1; u <= n; ++u) {
        for (int v = u + 1; v <= n; ++v) {
            if (vis[u][v]) continue;
            f64 w = getdis(u, v);
            f64 sum = 0;
            for (int i = 1; i <= n; ++i) {
                for (int j = i + 1; j <= n; ++j) {
                    f64 nd = min({dis[i][j], dis[i][u] + w + dis[v][j], dis[i][v] + w + dis[u][j]});
                    sum += 2.0 * (dis[i][j] - nd);
                }
            }
            if (sum <= 1.0 + eps) continue;
            if (uu == -1 || sum > bst + eps) {
                uu = u;
                vv = v;
                bst = sum;
                len = w;
            } else if (fabs(bst - sum) <= eps) {
                if (w < len - eps || (fabs(w - len) <= eps && (u < uu || (u == uu && v < vv)))) {
                    uu = u;
                    vv = v;
                    bst = sum;
                    len = w;
                }
            }
        }
    }
    if (uu == -1) {
        cout << "No road required\n";
    }
    else {
        cout << uu << " " << vv << "\n";
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            vis[i][j] = 0;
            dis[i][j] = (i == j ? 0 : INF);
        }
    }
}

void solve() {
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> p[i].x >> p[i].y;
    }
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        f64 w = getdis(a, b);
        dis[a][b] = dis[b][a] = w;
        vis[a][b] = vis[b][a] = 1;
    }
    floyd();
    compute();
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    // cin >> T;
    while (cin >> n >> m) {
        if (!n && !m) break;
        solve();
    }
    return 0;
}