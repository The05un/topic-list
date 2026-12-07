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

int n;

struct fhqTreap {
    int ls, rs;
    int key;
    int siz;
    f64 pri;
}tr[N];
int head, cnt;

void up(int p) {
    tr[p].siz = tr[tr[p].ls].siz + tr[tr[p].rs].siz + 1;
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

void add(int num) {
    tr[++cnt] = {};
    tr[cnt].key = num;
    tr[cnt].siz = 1;
    tr[cnt].pri = (f64)rand() / RAND_MAX;
    head = merge(head, cnt);
}

void op(int a, int b) {
    int len = min(b - a, n - b + 1);
    auto [pre, tmp1] = split(head, a - 1);
    auto [lf, tmp2] = split(tmp1, len);
    auto [mid, tmp3] = split(tmp2, b - a - len);
    auto [ri, suf] = split(tmp3, len);
    head = merge(merge(pre, ri), merge(mid, merge(lf, suf)));
}

void inOrder(int p) {
    if (!p) return;
    inOrder(tr[p].ls);
    cout << tr[p].key << " ";
    inOrder(tr[p].rs);
}

void init() {
    head = cnt = 0;
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i <= n; ++i) add(i);
    for (int i = 1; i <= n; ++i) {
        int a, b;
        cin >> a >> b;
        if (a >= b) continue;
        op(a, b);
    }
    inOrder(head);
    cout << "\n";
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
