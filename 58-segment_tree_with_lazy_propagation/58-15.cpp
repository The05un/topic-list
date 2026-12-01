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
const int M = 2e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, q;
int arr[N];

struct sgt {
    int sum;
    int add;
    int cng, jdg;
}tr[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
    tr[p].sum = tr[ls(p)].sum + tr[rs(p)].sum;
}

void build(int p, int pl, int pr) {
    tr[p].add = 0;
    tr[p].cng = tr[p].jdg = 0;
    if (pl == pr) {
        tr[p].sum = arr[pl];
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
}

void addtag(int p, int pl, int pr, int op, int v) {
    if (op == 1) {
        tr[p].add = 0;
        tr[p].jdg = 1;
        tr[p].cng = v;
        tr[p].sum = (pr - pl + 1) * v;
    } else {
        tr[p].add += v;
        tr[p].sum += (pr - pl + 1) * v;
    }
}

void down(int p, int pl, int pr) {
    int mid = (pl + pr) >> 1;
    if (tr[p].jdg) {
        addtag(ls(p), pl, mid, 1, tr[p].cng);
        addtag(rs(p), mid + 1, pr, 1, tr[p].cng);
        tr[p].jdg = 0;
    }
    if (tr[p].add) {
        addtag(ls(p), pl, mid, 0, tr[p].add);
        addtag(rs(p), mid + 1, pr, 0, tr[p].add);
        tr[p].add = 0;
    }
}

void Add(int p, int pl, int pr, int L, int R, int v) {
    if (L <= pl && pr <= R) {
        addtag(p, pl, pr, 0, v);
    } else {
        int mid = (pl + pr) >> 1;
        down(p, pl, pr);
        if (L <= mid) Add(ls(p), pl, mid, L, R, v);
        if (R > mid) Add(rs(p), mid + 1, pr, L, R, v);
        up(p);
    }
}

void Cng(int p, int pl, int pr, int L, int R, int v) {
    if (L <= pl && pr <= R) {
        addtag(p, pl, pr, 1, v);
    } else {
        int mid = (pl + pr) >> 1;
        down(p, pl, pr);
        if (L <= mid) Cng(ls(p), pl, mid, L, R, v);
        if (R > mid) Cng(rs(p), mid + 1, pr, L, R, v);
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
        if (L <= mid) res += query(ls(p), pl, mid, L, R);
        if (R > mid) res += query(rs(p), mid + 1, pr, L, R);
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
        if (op == 1) {
            int a, b, x;
            cin >> a >> b >> x;
            Add(1, 1, n, a, b, x);
        } else if (op == 2) {
            int a, b, x;
            cin >> a >> b >> x;
            Cng(1, 1, n, a, b, x);
        } else {
            int a, b;
            cin >> a >> b;
            cout << query(1, 1, n, a, b) << "\n";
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
