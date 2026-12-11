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
const int M = 1e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, d;
int b[N], e[N];
set<pir> bs;
set<pir> es;

int dist[N];
queue<int> q;

void bfs() {
    while (!q.empty()) {
        int t = q.front(); q.pop();
        bool isb = (t <= n);
        int x = isb ? b[t] : e[t];
        set<pir> &r = isb ? es : bs;
        auto it = r.lower_bound({x - d, -1});
        while (it != r.end() && it->fi <= x) {
            int v = it->se;
            dist[v] = dist[t] + 1;
            q.push(v);
            it = r.erase(it);
        }
    }
}

void init() {
    bs.clear();
    es.clear();
    fill(dist + 1, dist + (n << 1) + 1, -1);
    while (!q.empty()) q.pop();
}

void solve() {
    cin >> n >> d;
    init();
    for (int i = 1; i <= n << 1; ++i) {
        cin >> b[i] >> e[i];
        if (i <= n) {
            if (!e[i]) {
                q.push(i);
                dist[i] = 1;
            } else {
                bs.insert({e[i], i});
            }
        } else {
            if (!b[i]) {
                q.push(i);
                dist[i] = 1;
            } else {
                es.insert({b[i], i});
            }
        }
    }
    bfs();
    for (int i = 1; i <= n; ++i) {
        cout << dist[i] << "\n";
    }
}

signed main() {
    freopen("piepie.in", "r", stdin);
    freopen("piepie.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
    // cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}