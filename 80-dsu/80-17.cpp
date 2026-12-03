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
const int M = 1e7 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q;

int fa[N];
int pos[N], val[N];

int find(int x) {
	return fa[x] = fa[x] == x ? x : find(fa[x]);
}

void init() {
	for (int i = 0; i < N; ++i) {
		fa[i] = i;
		pos[i] = val[i] = 0;
	}
}

void solve() {
	cin >> n >> q;
	init();
	for (int i = 1; i <= n; ++i) {
		int x; cin >> x;
		if (!pos[x]) {
			pos[x] = i;
			val[i] = x;
		}
		fa[i] = pos[x];
	}
	for (int i = 1; i <= q; ++i) {
		int op; cin >> op;
		if (op == 1) {
			int x, y;
			cin >> x >> y;
			if (x == y || !pos[x]) continue;
			int p = pos[x];
			if (pos[y]) {
				fa[p] = pos[y];
			} else {
				pos[y] = p;
			}
			val[pos[y]] = y;
			pos[x] = 0;
		} else {
			int idx; cin >> idx;
			cout << val[find(idx)] << "\n";
		}
	}
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
    cin >> T;
    for (int i = 1; i <= T; ++i) {
    	cout << "Case "<< i << ":\n";
    	solve();
	}
    return 0;
}
