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

const int N = 1000 + 5;
const int M = 5000 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;
char mp[N][N];


int d1[4] = {0, 0, 1, -1};
int d2[4] = {1, -1, 0, 0};
int vis[N][N];
int dis1[N][N];
int dis2[N][N];
int dis3[N][N];
struct inf {
    int x, y;
    int d;
    inf(int a, int b, int c) : x(a), y(b), d(c) {}
};
deque<inf> dq;

void init(int dis[N][N]) {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            vis[i][j] = 0;
            dis[i][j] = INF;
        }
    }
    dq.clear();
}

void bfs01(int dis[N][N]) {
    while (!dq.empty()) {
        inf t = dq.front(); dq.pop_front();
        int x = t.x;
        int y = t.y;
        int d = t.d;
        if (vis[x][y]) continue;
        vis[x][y] = 1;
        dis[x][y] = d;
        for (int i = 0; i < 4; ++i) {
            int nx = x + d1[i];
            int ny = y + d2[i];
            if (nx < 1 || nx > n || ny < 1 || ny > m) continue;
            if (vis[nx][ny] || mp[nx][ny] == '#') continue;
            int nd = d + (mp[nx][ny] == '.');
            if (nd == d) {
                dq.push_front(inf(nx, ny, nd));
            } else {
                dq.push_back(inf(nx, ny, nd));
            }
        }
    }
}

void init() {
    dq.clear();
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> mp[i][j];
        }
    }

    init(dis1);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (mp[i][j] == '1') {
                dq.push_back(inf(i, j, 0));
            }
        }
    }
    bfs01(dis1);

    init(dis2);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (mp[i][j] == '2') {
                dq.push_back(inf(i, j, 0));
            }
        }
    }
    bfs01(dis2);

    init(dis3);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (mp[i][j] == '3') {
                dq.push_back(inf(i, j, 0));
            }
        }
    }
    bfs01(dis3);

    int ans = INF;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (dis1[i][j] == INF || dis2[i][j] == INF || dis3[i][j] == INF) continue;
            ans = min(ans, dis1[i][j] + dis2[i][j] + dis3[i][j] - 2 * (mp[i][j] == '.'));
        }
    }
    cout << (ans == INF ? -1 : ans) << "\n";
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