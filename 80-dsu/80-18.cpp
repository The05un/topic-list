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
const int M = 5e4 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m;

int fa[N];
int de[N];

int find(int x) {
	return fa[x] = fa[x] == x ? x : find(fa[x]);
}

void init() {
	for (int i = 0; i <= n; ++i) {
		fa[i] = i;
		de[i] = -1;
	}
}

void solve() {
	cin >> n >> m;
	init();
	int shift = 0;
	for (int i = 1; i <= m; ++i) {
		int op, a, b;
		cin >> op >> a >> b;
		a = (a + shift) % n;
		b = (b + shift) % n;
		if (!op) {
			int fx = find(a);
			int fy = find(b);
			if (de[a] == -1) {
				de[a] = b;
			} else {
				fa[fy] = find(de[a]);
			}
			if (de[b] == -1) {
				de[b] = a;
			} else {
				fa[fx] = find(de[b]);
			}
		} else {
			int fx = find(a);
			int fy = find(b);
			if (fx == fy) {
				shift = (shift + 1) % n;
				cout << "YES\n";
			} else {
				cout << "NO\n"; 
			}
		}
	}
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1; 
//    cin >> T;
	while (T--) {
		solve();
	}
    return 0;
}
