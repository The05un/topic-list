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
const int M = 1e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m, k;
int gov[N];

int fa[N];
int siz[N];

int find(int x) {
    return fa[x] = fa[x] == x ? x : find(fa[x]);
}

void init() {
    for (int i = 1; i <= n; ++i) {
        gov[i] = 0;
        fa[i] = i;
        siz[i] = 1;
    }
}

void solve() {
    cin >> n >> m >> k;
    init();
    for (int i = 1; i <= k; ++i) {
        int x; cin >> x;
        gov[x] = 1;
    }
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        a = find(a);
        b = find(b);
        if (a == b) continue;
        if (gov[a]) {
            fa[b] = a;
            siz[a] += siz[b];
        } else {
            fa[a] = b;
            siz[b] += siz[a];
        }
    }
    int tmp = 0, idx;
    for (int i = 1; i <= n; ++i) {
        if (gov[i] && siz[i] > tmp) {
            tmp = siz[i];
            idx = i;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (!gov[i] && fa[i] == i) {
            fa[i] = idx;
            siz[idx] += siz[i];
        }
    }
    int sum = 0;
    for (int i = 1; i <= n; ++i) {
        if (fa[i] == i) sum += siz[i] * (siz[i] - 1) / 2;
    }
    cout << sum - m << "\n";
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
