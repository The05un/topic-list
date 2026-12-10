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
const f64 eps = 1e-9;

const int mx = 1e6 + 2e5 + 5;
int n;
int arr[N];

int fac[mx];
int inv[mx];

int fastpow(int a, int x) {
    int ans = 1;
    a %= mod;
    while (x) {
        if (x & 1) ans = (ans * a) % mod;
        a = (a * a) % mod;
        x >>= 1;
    }
    return ans;
}

int getinv(int x) {
    return fastpow(x, mod - 2);
}

void build() {
    fac[0] = 1;
    inv[0] = 1;
    for (int i = 1; i < mx; ++i) fac[i] = (fac[i - 1] * i) % mod;
    inv[mx - 1] = fastpow(fac[mx - 1], mod - 2);
    for (int i = mx - 1; i >= 1; --i) inv[i - 1] = inv[i] * i % mod;
}

struct tedge {
	int to, nxt;
}edge[N << 1];
int head[N], cnt;

void addEdge(int u, int v) {
    edge[++cnt].to = v;
    edge[cnt].nxt = head[u];
    head[u] = cnt;
}

int siz[N];

void dfs(int u, int fa) {
    siz[u] = arr[u];
    for (int i = head[u]; i; i = edge[i].nxt) {
        int v = edge[i].to;
        if (v == fa) continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
    if (siz[u] && u != 1) siz[u]++;
}

void compute() {
    int res = fac[siz[1]] * inv[arr[1]] % mod;
    for (int i = 2; i <= n; ++i) {
        if (siz[i]) res = res * inv[arr[i]] % mod * getinv(siz[i]) % mod;
    }
    cout << res << "\n";
}

void init() {
	for (int i = 1; i <= n; ++i) {
		head[i] = 0;
	}
	cnt = 0;
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    dfs(1, 0);
    compute();
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    build();
    int T = 1;
    cin >> T;
	while (T--) {
		solve();
	}
    return 0;
}
