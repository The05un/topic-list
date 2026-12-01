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
const int M = 2e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

string s;
int q;

struct sgt {
    int a[26];
}tr[N << 2];

int ls(int p) { return p << 1; }
int rs(int p) { return p << 1 | 1; }

void up(int p) {
    for (int i = 0; i < 26; ++i) {
        tr[p].a[i] = tr[ls(p)].a[i] + tr[rs(p)].a[i];
    }
}

void build(int p, int pl, int pr) {
    memset(tr[p].a, 0, sizeof(tr[p].a));
    if (pl == pr) {
        int ch = s[pl] - 'a';
        tr[p].a[ch] = 1;
    } else {
        int mid = (pl + pr) >> 1;
        build(ls(p), pl, mid);
        build(rs(p), mid + 1, pr);
        up(p);
    }
}

void update(int p, int pl, int pr, int x, char c) {
    if (pl == pr) {
        memset(tr[p].a, 0, sizeof(tr[p].a));
        tr[p].a[c - 'a'] = 1;
    } else {
        int mid = (pl + pr) >> 1;
        if (x <= mid) update(ls(p), pl, mid, x, c);
        else update(rs(p), mid + 1, pr, x, c);
        up(p);
    }
}

void query(int p, int pl, int pr, int L, int R, sgt &ans) {
    if (L <= pl && pr <= R) {
        // debug(p);
        for (int i = 0; i < 26; ++i) {
            ans.a[i] += tr[p].a[i];
            if (ans.a[i]) {
                // debug(i);
            }
        }
    } else {
        int mid = (pl + pr) >> 1;
        if (L <= mid) query(ls(p), pl, mid, L, R, ans);
        if (R > mid) query(rs(p), mid + 1, pr, L, R, ans);
    }
}

void solve() {
    cin >> s;
    s = " " + s;
    int n = s.size() - 1;
    build(1, 1, n);
    cin >> q;
    for (int i = 1; i <= q; ++i) {
        int op; cin >> op;
        if (op == 1) {
            int pos; char c;
            cin >> pos >> c;
            update(1, 1, n, pos, c);
        } else {
            int l, r;
            cin >> l >> r;
            sgt ans = {};
            query(1, 1, n, l, r, ans);
            int cnt = 0;
            for (int j = 0; j < 26; ++j) {
                if (ans.a[j]) cnt++;
            }
            cout << cnt << "\n";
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
