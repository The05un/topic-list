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

const int N = (1 << 17) + 5;
const int M = 2e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m;
int arr[N];

struct sgt {
    int op;
    int val;
}tr[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
    tr[p].op = tr[ls(p)].op ^ 1;

    if (tr[p].op) {
        tr[p].val = tr[ls(p)].val | tr[rs(p)].val;
    } else {
        tr[p].val = tr[ls(p)].val ^ tr[rs(p)].val;
    }
}

void build(int p, int pl, int pr) {
    if (pl == pr) {
        tr[p].val = arr[pl];
        tr[p].op = 0;
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
    // pp(p, tr[p].val);
}

void update(int p, int pl, int pr, int x, int v) {
    if (pl == pr) {
        tr[p].val = v;
    } else {
        int mid = (pl + pr) >> 1;
        if (x <= mid) update(ls(p), pl, mid, x, v);
        else update(rs(p), mid + 1, pr, x, v);
        up(p);
    }
}

void solve() {
    cin >> n >> m;
    n = 1 << n;
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    build(1, 1, n);
    for (int i = 1; i <= m; ++i) {
        int x, v;
        cin >> x >> v;
        update(1, 1, n, x, v);
        cout << tr[1].val << "\n";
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