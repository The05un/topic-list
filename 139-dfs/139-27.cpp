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
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m;
char mp[N][N];

int vis[N][N];
int cnt1, cnt2;
int jdg;

void dfs(int x, int y) {
    if (x < 1 || x > n || y < 1 || y > m) {
        jdg = 1;
        return;
    }
    if (vis[x][y] || mp[x][y] == '#') return;
    if (mp[x][y] == 'k') cnt1++;
    if (mp[x][y] == 'v') cnt2++;
    vis[x][y] = 1;
    dfs(x + 1, y);
    dfs(x - 1, y);
    dfs(x, y + 1);
    dfs(x, y - 1);
}

void init() {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            vis[i][j] = 0;
        }
    }
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> mp[i][j];
        }
    }
    int res1 = 0, res2 = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (!vis[i][j] && mp[i][j] != '#') {
                cnt1 = cnt2 = jdg = 0;
                dfs(i, j);
                if (jdg) {
                    res1 += cnt1;
                    res2 += cnt2;
                } else {
                    if (cnt1 > cnt2) {
                        res1 += cnt1;
                    } else {
                        res2 += cnt2;
                    }
                }
            }
        }
    }
    cout << res1 << " " << res2 << "\n";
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