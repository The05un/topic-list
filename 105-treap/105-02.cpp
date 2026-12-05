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

const int N = 3e5 + 5;
const int M = 2e5 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int q;

struct fhq {
    int ls, rs;
    int key;
    int val;
    int sum;
    f64 pri;
}tr[N];
int head, cnt;

void up(int p) {
    tr[p].sum = tr[p].val + tr[tr[p].ls].sum + tr[tr[p].rs].sum;
}

void split(int l, int r, int p, int num) {
    if (!p) {
        tr[l].rs = tr[r].ls = 0;
    } else {
        if (tr[p].key <= num) {
            tr[l].rs = p;
            split(p, r, tr[p].rs, num);
        } else {
            tr[r].ls = p;
            split(l, p, tr[p].ls, num);
        }
        up(p);
    }
}

int merge(int l, int r) {
    if (!l || !r) {
        return l + r;
    } else {
        if (tr[l].pri >= tr[r].pri) {
            tr[l].rs = merge(tr[l].rs, r);
            up(l);
            return l;
        } else {
            tr[r].ls = merge(l, tr[r].ls);
            up(r);
            return r;
        }
    }
}

int fi[N];
int se[N];

void add(int num, int val) {
    split(0, 0, head, num);
    tr[++cnt] = {};
    tr[cnt].key = num;
    tr[cnt].sum = tr[cnt].val = val;
    tr[cnt].pri = (f64)rand() / RAND_MAX;
    fi[cnt] = num;
    se[cnt] = tr[tr[0].rs].sum + val;
    head = merge(merge(tr[0].rs, cnt), tr[0].ls);
}


void init() {
    head = cnt = 0;
}

void solve() {
    cin >> q;
    init();
    int l = 0;
    for (int i = 1; i <= q; ++i) {
        int a, v;
        cin >> a >> v;
        a ^= l;
        v ^= l;
        add(a, v);
        l = se[i];
    }
    for (int i = 1; i <= q; ++i) {
        cout << fi[i] << " " << se[i] << "\n";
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
