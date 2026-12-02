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
const int mod = 1e9;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q;

int st[20][N];
int lg2[N];

void build() {
	lg2[1] = 0;
	for (int i = 2; i <= n; ++i) {
		lg2[i] = lg2[i >> 1] + 1;
	}
}

void prepare() {
	int p = lg2[n];
	for (int i = 1; i <= p; ++i) {
		for (int j = 1; j + (1 << i) - 1 <= n; ++j) {
			st[i][j] = __gcd(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
		}
	}
}

int query(int l, int r) {
	int p = lg2[r - l + 1];
	int a = st[p][l];
	int b = st[p][r - (1 << p) + 1];
	return __gcd(a, b);
}

unordered_map<int, int> ans;

void init() {
	ans.clear();
}

void solve() {
	cin >> n;
	init();
	for (int i = 1; i <= n; ++i) {
		cin >> st[0][i];
	}
	
	build();
	prepare();
	
	for (int l = 1; l <= n; ++l) {
		int p = l;
		while (p <= n) {
			int g = query(l, p);
			int a = p - 1, b = n + 1;
			while (a + 1 < b) {
				int mid = (a + b) >> 1;
				if (query(l, mid) == g) {
					a = mid;
				} else {
					b = mid;
				}
			}
			ans[g] += a - p + 1;
			p = a + 1;
		}
	}
	
	cin >> q;
	for (int i = 1; i <= q; ++i) {
		int x; cin >> x;
		cout << ans[x] << "\n";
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
