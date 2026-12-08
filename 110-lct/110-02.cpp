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
const int M = 1e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m;
int arr[N];

struct lct {
    int fa;
    int ls, rs;
    int rev;
    int sum;
}tr[N];

void up(int p) {
    tr[p].sum = tr[tr[p].ls].sum + tr[tr[p].rs].sum + arr[p];
}

bool isroot(int x) {
    return tr[tr[x].fa].ls != x && tr[tr[x].fa].rs != x;
}

bool lr(int x) {
    return tr[tr[x].fa].ls == x ? 1 : 0; // ls : 1 / rs : 0;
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
    up(f); up(x);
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

void acc(int x) {
    for (int y = 0; x != 0; y = x, x = tr[x].fa) {
        splay(x);
        tr[x].rs = y;
        up(x);
    }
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
    while (tr[x].ls != 0) {
        x = tr[x].ls;
        down(x);
    }
    splay(x);
    return x;
}

void split(int x, int y) {
    makeroot(x);
    acc(y);
    splay(y);
}

void link(int x, int y) {
    makeroot(x);
    if (findroot(y) != x) {
        tr[x].fa = y;
    }
}

void cut(int x, int y) {
    makeroot(x);
    if (findroot(y) == x && tr[y].fa == x && tr[y].ls == 0 && tr[x].rs == y) {
        tr[y].fa = tr[x].rs = 0;
        up(x);
    }
}

void init() {
    for (int i = 1; i <= n; ++i) {
        tr[i] = {};
    }
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
        tr[i].sum = arr[i];
    }
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        a++; b++;
        link(a, b);
    }
    for (int i = 1; i <= m; ++i) {
        int op; cin >> op;
        if (op == 0) {
            int u, v, w, x;
            cin >> u >> v >> w >> x;
            u++; v++; w++; x++;
            cut(u, v);
            link(w, x);
        } else if (op == 1) {
            int p, x;
            cin >> p >> x;
            p++;
            splay(p);
            arr[p] += x;
            up(p);
        } else {
            int x, y;
            cin >> x >> y;
            x++; y++;
            split(x, y);
            cout << tr[y].sum << "\n";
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