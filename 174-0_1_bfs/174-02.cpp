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

struct inf {
    int x, y;
    int cut;
    inf (int a, int b, int c) : x(a), y(b), cut(c) {}
};
deque<inf> dq;
int vis[N][N];
int d1[4] = {1, -1, 0, 0};
int d2[4] = {0, 0, 1, -1};

void bfs01() {
    dq.clear();
    dq.push_back(inf(1, 1, 0));
    while (!dq.empty()) {
        inf t = dq.front(); dq.pop_front();
        int x = t.x, y = t.y;
        int cut = t.cut;
        if (vis[x][y]) continue;
        vis[x][y] = 1;
        if (x == n && y == m) {
            cout << cut << "\n";
            return;
        }
        for (int i = 0; i < 4; ++i) {
            int nx = x + d1[i];
            int ny = y + d2[i];
            if (nx < 1 || nx > n || ny < 1 || ny > m) continue;
            int nc = cut + (mp[x][y] != mp[nx][ny]);
            if (vis[nx][ny]) continue;
            if (nc == cut) {
                dq.push_front(inf(nx, ny, nc));
            } else {
                dq.push_back(inf(nx, ny, nc));
            }
        }
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> mp[i][j];
            vis[i][j] = 0;
        }
    }
    bfs01();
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