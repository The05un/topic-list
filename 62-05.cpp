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

const int N = 1e6 + 5;
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int m;

struct sgt {
    int ls, rs;
    int v;
}tr[N << 3];
int root, cntg;

void up(int p) {
    tr[p].v = tr[tr[p].ls].v + tr[tr[p].rs].v;
}

int add(int p, int pl, int pr, int L, int R) {
    int rt = p;
    if (!rt) {
        rt = ++cntg;
        tr[rt] = {};
    }
    if (tr[rt].v == pr - pl + 1) {
    	return rt;
	}
    if (L <= pl && pr <= R) {
        tr[rt].v = pr - pl + 1;
    } else {
        int mid = (pl + pr) >> 1;
        if (L <= mid) tr[rt].ls = add(tr[rt].ls, pl, mid, L, R);
        if (R > mid) tr[rt].rs = add(tr[rt].rs, mid + 1, pr, L, R);
        up(rt);
    }
    return rt;
}

int query(int p, int pl, int pr, int L, int R) {
    if (!p) {
        return 0;
    }
    if (tr[p].v == pr - pl + 1) {
    	return min(pr, R) - max(pl, L) + 1;
	}
    if (L <= pl && pr <= R) {
        return tr[p].v;
    } else {
        int res = 0;
        int mid = (pl + pr) >> 1;
        if (L <= mid) res += query(tr[p].ls, pl, mid, L, R);
        if (R > mid) res += query(tr[p].rs, mid + 1, pr, L, R);
        return res;
    }
}

void init() {
    root = cntg = 0;
}

void solve() {
    int n = 1e9;
    cin >> m;
    init();
    int lstans = 0;
    for (int i = 1; i <= m; ++i) {
        int op; cin >> op;
        int x, y;
        cin >> x >> y;
        x += lstans;
        y += lstans;
        if (op == 1) {
            if (!root) {
                lstans = 0;
            } else {
                lstans = query(root, 1, n, x, y);
            }
            cout << lstans << "\n";
        } else {
            root = add(root, 1, n, x, y);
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
