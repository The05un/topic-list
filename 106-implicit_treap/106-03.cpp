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
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m;
string s;

struct fhqtreap {
    int ls, rs;
    int key;
    char val;
    int siz;
    int rev;
    f64 pri;
}tr[N];
int head, cnt;

void up(int p) {
    tr[p].siz = tr[tr[p].ls].siz + tr[tr[p].rs].siz + 1;
}

void addtag(int p) {
    tr[p].rev ^= 1;
}

void down(int p) {
    if (tr[p].rev) {
        swap(tr[p].ls, tr[p].rs);
        if (tr[p].ls) addtag(tr[p].ls);
        if (tr[p].rs) addtag(tr[p].rs);
        tr[p].rev = 0;
    }
}

void splitByRank(int p, int l, int r, int k) {
    if (!p) {
        tr[l].rs = tr[r].ls = 0;
    } else {
        down(p);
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
        down(l);
        tr[l].rs = merge(tr[l].rs, r);
        up(l);
        return l;
    } else {
        down(r);
        tr[r].ls = merge(l, tr[r].ls);
        up(r);
        return r;
    }
}

void add(char c, int id) {
    tr[++cnt] = {};
    tr[cnt].key = id;
    tr[cnt].val = c;
    tr[cnt].siz = 1;
    tr[cnt].pri = (f64)rand() / RAND_MAX;
    head = merge(head, cnt);
}

void op(int a, int b) {
    auto [pre, tmp1] = split(head, a - 1);
    auto [mid, suf] = split(tmp1, b - a + 1);
    addtag(mid);
    head = merge(merge(pre, mid), suf);
}

void inOrder(int p) {
    if (!p) return;
    down(p);
    inOrder(tr[p].ls);
    cout << tr[p].val;
    inOrder(tr[p].rs);
}

void init() {
    head = cnt = 0;
}

void solve() {
    cin >> n >> m;
    cin >> s;
    init();
    for (int i = 0; i < n; ++i) {
        add(s[i], i);
    }
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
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