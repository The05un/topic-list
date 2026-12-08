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

const int N = 1e5 + 5;
const int M = 1e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m;

struct lct {
    int fa;
    int ls, rs;
    int rev;
}tr[N];

bool isroot(int x) {
    return tr[tr[x].fa].ls != x && tr[tr[x].fa].rs != x;
}

bool lr(int x) {
    return tr[tr[x].fa].ls == x ? 1 : 0;
}

void rev(int x) {
    if (x) {
        swap(tr[x].ls, tr[x].rs);
        tr[x].rev ^= 1;
    }
}

void down(int x) {
    if (tr[x].rev) {
        rev(tr[x].ls);
        rev(tr[x].rs);
        tr[x].rev ^= 1;
    }
}

void rotate(int x) {
    int f = tr[x].fa, g = tr[f].fa;
    if (lr(x)) {
        tr[f].ls = tr[x].rs;
        if (tr[f].ls) {
            tr[tr[f].ls].fa = f;
        }
        tr[x].rs = f;
    } else {
        tr[f].rs = tr[x].ls;
        if (tr[f].rs) {
            tr[tr[f].rs].fa = f;
        }
        tr[x].ls = f;
    }
    if (!isroot(f)) {
        if (lr(f)) {
            tr[g].ls = x;
        } else {
            tr[g].rs = x;
        }
    }
    tr[f].fa = x;
    tr[x].fa = g;
}

void push(int x) {
    if (!isroot(x)) push(tr[x].fa);
    down(x);
}

void splay(int x) {
    push(x);
    while (!isroot(x)) {
        int f = tr[x].fa;
        if (!isroot(f)) {
            if (lr(x) == lr(f)) {
                rotate(f);
            } else {
                rotate(x);
            }
        }
        rotate(x);
    }
}

int acc(int x) {
    int y;
    for (y = 0; x; y = x, x = tr[x].fa) {
        splay(x);
        tr[x].rs = y;
    }
    return y;
}

void makeroot(int x) {
    acc(x);
    splay(x);
    rev(x);
}

int findroot(int x) {
    acc(x);
    splay(x);
    down(x);
    while (tr[x].ls) {
        x = tr[x].ls;
        down(x);
    }
    splay(x);
    return x;
}

void link(int x, int y) {
    makeroot(x);
    if (findroot(y) != x) {
        tr[x].fa = y;
    }
}

void cut(int x) {
    acc(x);
    splay(x);
    tr[tr[x].ls].fa = 0;
    tr[x].ls = 0;
}

int lca(int x, int y) {
    if (x == y) return x;
    acc(x);
    return acc(y);
}

void init() {
    for (int i = 1; i <= n; ++i) {
        tr[i] = {};
    }
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= m; ++i) {
        string op;
        cin >> op;
        if (op == "link") {
            int a, b;
            cin >> a >> b;
            link(a, b);
        } else if (op == "cut") {
            int x; cin >> x;
            cut(x);
        } else {
            int a, b;
            cin >> a >> b;
            cout << lca(a, b) << "\n";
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