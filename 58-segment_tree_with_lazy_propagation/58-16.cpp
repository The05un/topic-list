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

const int N = 5e5 + 5;
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, q;
int arr[N];

struct sgt {
    int sum;
    int add;
    int mul;
}tr[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
    tr[p].sum = (tr[ls(p)].sum + tr[rs(p)].sum) % mod;
}

void build(int p, int pl, int pr) {
    tr[p].add = 0;
    tr[p].mul = 1;
    if (pl == pr) {
        tr[p].sum = arr[pl] % mod;
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
}

void addtag(int p, int pl, int pr, int b, int c) {
    tr[p].add = (tr[p].add * b % mod + c) % mod;
    tr[p].mul = tr[p].mul * b % mod;
    tr[p].sum = (tr[p].sum * b % mod + (pr - pl + 1) * c % mod) % mod;
}

void down(int p, int pl, int pr) {
    int mid = (pl + pr) >> 1;
    if (tr[p].mul != 1 || tr[p].add) {
        addtag(ls(p), pl, mid, tr[p].mul, tr[p].add);
        addtag(rs(p), mid + 1, pr, tr[p].mul, tr[p].add);
        tr[p].mul = 1;
        tr[p].add = 0;
    }
}

void update(int p, int pl, int pr, int L, int R, int b, int c) {
    if (L <= pl && pr <= R) {
        addtag(p, pl, pr, b, c);
    } else {
        int mid = (pl + pr) >> 1;
        down(p, pl, pr);
        if (L <= mid) update(ls(p), pl, mid, L, R, b, c);
        if (R > mid) update(rs(p), mid + 1, pr, L, R, b, c);
        up(p);
    }
}

int query(int p, int pl, int pr, int L, int R) {
    if (L <= pl && pr <= R) {
        return tr[p].sum;
    } else {
        int mid = (pl + pr) >> 1;
        down(p, pl, pr);
        int res = 0;
        if (L <= mid) res = (res + query(ls(p), pl, mid, L, R)) % mod;
        if (R > mid) res = (res + query(rs(p), mid + 1, pr, L, R)) % mod;
        return res;
    }
}

void solve() {
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    build(1, 1, n);
    for (int i = 1; i <= q; ++i) {
        int op; cin >> op;
        if (op) {
            int l, r;
            cin >> l >> r;
            l++;
            cout << query(1, 1, n, l, r) << "\n";
        } else {
            int l, r, b, c;
            cin >> l >> r >> b >> c;
            l++;
            update(1, 1, n, l, r, b, c);
        }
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