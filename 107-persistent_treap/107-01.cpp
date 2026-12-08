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

const int N = 5e4 + 5;
const int M = 1e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n;
int ccnt;

struct ptreap {
    int ls, rs;
    char val;
    int siz;
    f64 pri;
}tr[M * 6];
int root[N], cnt;

int clone(int p) {
    tr[++cnt] = tr[p];
    return cnt;
}

void up(int p) {
    tr[p].siz = tr[tr[p].ls].siz + tr[tr[p].rs].siz + 1;
}

void splitByRank(int p, int l, int r, int k) {
    if (!p) {
        tr[l].rs = tr[r].ls = 0;
    } else {
        int rt = clone(p);
        if (tr[tr[rt].ls].siz + 1 <= k) {
            tr[l].rs = rt;
            splitByRank(tr[rt].rs, rt, r, k - tr[tr[rt].ls].siz - 1);
        } else {
            tr[r].ls = rt;
            splitByRank(tr[rt].ls, l, rt, k);
        }
        up(rt);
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

int permerge(int l, int r) {
    if (!l || !r) {
        return l + r;
    }
    if (tr[l].pri >= tr[r].pri) {
        int rt = clone(l);
        tr[rt].rs = permerge(tr[rt].rs, r);
        up(rt);
        return rt;
    } else {
        int rt = clone(r);
        tr[rt].ls = permerge(l, tr[rt].ls);
        up(rt);
        return rt;
    }
}

int add(char c) {
    tr[++cnt] = {};
    tr[cnt].val = c;
    tr[cnt].siz = 1;
    tr[cnt].pri = (f64)rand() / RAND_MAX;
    return cnt;
}

void add(int v, int p, int k, string &s) {
    auto [pre, suf] = split(p, k);
    int mid = 0;
    int sz = s.size();
    for (int i = 0; i < sz; ++i) {
        mid = merge(mid, add(s[i]));
    }
    root[v] = permerge(permerge(pre, mid), suf);
}

void del(int v, int p, int k, int c) {
    auto [pre, tmp] = split(p, k - 1);
    auto [mid, suf] = split(tmp, c);
    root[v] = permerge(pre, suf);
}

void inOrder(int p) {
    if (!p) return;
    inOrder(tr[p].ls);
    if (tr[p].val == 'c') ccnt++;
    cout << tr[p].val;
    inOrder(tr[p].rs);
}


void init() {
    for (int i = 1; i <= n; ++i) {
        root[i] = 0;
    }
    cnt = ccnt = 0;
    tr[0] = {};
}

void solve() {
    cin >> n;
    init();
    int ver = 0;
    for (int i = 1; i <= n; ++i) {
        int op; cin >> op;
        if (op == 1) {
            ++ver;
            int p;
            string s;
            cin >> p >> s;
            p -= ccnt;
            add(ver, root[ver - 1], p, s);
        } else if (op == 2) {
            ++ver;
            int p, c;
            cin >> p >> c;
            p -= ccnt; c-= ccnt;
            del(ver, root[ver - 1], p, c);
        } else {
            int v, p, c;
            cin >> v >> p >> c;
            v -= ccnt; p -= ccnt; c -= ccnt;
            auto [pre, tmp] = split(root[v], p - 1);
            auto [mid, suf] = split(tmp, c);
            inOrder(mid);
            cout << "\n";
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
