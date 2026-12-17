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

const int N = 2000 + 5;
const int M = 5000 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;
int r, c;
int xx, yy;
char mp[N][N];

struct inf {
    int x, y;
    int l, r;
    inf (int a, int b, int c, int d) : x(a), y(b), l(c), r(d) {}
};
deque<inf> dq;
int vis[N][N];
int d1[4] = {1, -1, 0, 0};
int d2[4] = {0, 0, 1, -1};

int bfs01() {
    dq.clear();
    dq.push_back(inf(r, c, 0, 0));
    int cnt = 0;
    while (!dq.empty()) {
        inf t = dq.front(); dq.pop_front();
        int x = t.x, y = t.y;
        int l = t.l, r = t.r;
        if (vis[x][y]) continue;
        vis[x][y] = 1; cnt++;
        for (int i = 0; i < 4; ++i) {
            int nx = x + d1[i];
            int ny = y + d2[i];
            int nl = l + (i == 3);
            int nr = r + (i == 2);
            if (nx < 1 || nx > n || ny < 1 || ny > m) continue;
            if (vis[nx][ny] || mp[nx][ny] == '*') continue;
            if (nl > xx || nr > yy) continue;
            if (i < 2) {
                dq.push_front(inf(nx, ny, nl, nr));
            } else {
                dq.push_back(inf(nx, ny, nl, nr));
            }
        }
    }
    return cnt;
}

void solve() {
    cin >> n >> m;
    cin >> r >> c;
    cin >> xx >> yy;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> mp[i][j];
            vis[i][j] = 0;
        }
    }
    cout << bfs01() << "\n";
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
