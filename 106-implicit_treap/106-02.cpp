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

int q;

struct fhqTreap {
    int fa;
    int ls, rs;
    int key;
    int siz;
    int sum;
    f64 pri;
}tr[N];
int cnt;

void up(int p) {
    int l = tr[p].ls, r = tr[p].rs;
    tr[p].siz = tr[tr[p].ls].siz + tr[tr[p].rs].siz + 1;
    tr[p].sum = tr[tr[p].ls].sum + tr[tr[p].rs].sum + tr[p].key;
    if (l) tr[l].fa = p;
    if (r) tr[r].fa = p;
}

int getroot(int p) {
    while (tr[p].fa) p = tr[p].fa;
    return p;
}

void splitByRank(int p, int l, int r, int k) {
    if (!p) {
        tr[l].rs = tr[r].ls = 0;
    } else {
        if (tr[tr[p].ls].siz + 1 <= k) {
            tr[l].rs = p;
            splitByRank(tr[p].rs, p, r, k - tr[tr[p].ls].siz - 1);
        } else {
            tr[r].ls = p;
            splitByRank(tr[p].ls, l, p, k);
        }
        up(p);
    }
}

pir split(int p, int k) {
    splitByRank(p, 0, 0, k);
    int l = tr[0].ls, r = tr[0].rs;
    if (l) tr[l].fa = 0;
    if (r) tr[r].fa = 0;
    return {tr[0].rs, tr[0].ls};
}

int merge(int l, int r) {
    if (!l || !r) {
        return l + r;
    }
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

void add(int num, int id) {
    tr[id] = {};
    tr[id].fa = 0;
    tr[id].key = tr[id].sum = num;
    tr[id].siz = 1;
    tr[id].pri = (f64)rand() / RAND_MAX;
}

void init() {
    cnt = 0;
}

void solve() {
    cin >> q;
    init();
    for (int i = 1; i <= q; ++i) {
        int op; cin >> op;
        if (op == 1) {
            int y; cin >> y;
            add(y, i);
        } else if (op == 2) {
            int y, z;
            cin >> y >> z;
            int fy = getroot(y);
            int fz = getroot(z);
            if (fy == fz) continue;
            merge(fy, fz);
        } else if (op == 3) {
            int y, z;
            cin >> y >> z;
            int fy = getroot(y);
            if (tr[fy].siz <= z) continue;
            split(fy, z);
        } else {
            int y;
            cin >> y;
            int fy = getroot(y);
            cout << tr[fy].sum << "\n";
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