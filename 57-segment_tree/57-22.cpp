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
int sor[N];
struct que {
    int l, r;
    int id;
    bool operator< (const que &o) const {
        return r < o.r;
    }
}qs[N];
int ans[N];
int lst[N];

struct sgt {
    int sum;
}tr[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
    tr[p].sum = tr[ls(p)].sum + tr[rs(p)].sum;
}

void build(int p, int pl, int pr) {
    if (pl == pr) {
        tr[p].sum = 0;
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
}

void update(int p, int pl, int pr, int x, int v) {
    if (pl == pr) {
        tr[p].sum = v;
    } else {
        int mid = (pl + pr) >> 1;
        if (x <= mid) update(ls(p), pl, mid, x, v);
        else update(rs(p), mid + 1, pr, x, v);
        up(p);
    }
}

int query(int p, int pl, int pr, int L, int R) {
    if (L <= pl && pr <= R) {
        return tr[p].sum;
    } else {
        int mid = (pl + pr) >> 1;
        int res = 0;
        if (L <= mid) res += query(ls(p), pl, mid, L, R);
        if (R > mid) res += query(rs(p), mid + 1, pr, L, R);
        return res;
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        lst[i] = 0;
    }
}

void solve() {
    cin >> n >> q;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
        sor[i] = arr[i];
    }

    sort(sor + 1, sor + n + 1);
    int cnt = unique(sor + 1, sor + n + 1) - (sor + 1);
    for (int i = 1; i <= n; ++i) {
        arr[i] = lower_bound(sor + 1, sor + cnt + 1, arr[i]) - sor;
        // debug(arr[i]);
    }

    for (int i = 1; i <= q; ++i) {
        cin >> qs[i].l >> qs[i].r;
        qs[i].id = i;
    }
    sort(qs + 1, qs + q + 1);

    int pre = 0;
    for (int i = 1; i <= q; ++i) {
        int cur = qs[i].r;
        while (pre < cur) {
            int curnum = arr[++pre];
            if (lst[curnum]) {
                update(1, 1, n, lst[curnum], 0);
            }
            lst[curnum] = pre;
            update(1, 1, n, lst[curnum], 1);
        }
        int cul = qs[i].l;
        int res = query(1, 1, n, cul, cur);
        ans[qs[i].id] = res;
    }
    for (int i = 1; i <= q; ++i) {
        cout << ans[i] << "\n";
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
