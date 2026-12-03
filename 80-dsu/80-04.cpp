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

const int N = 150000 + 5;
const int M = 5e4 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, m, k;
struct inf {
	string s;
	int a, b;
}q[N];

int fa[M];

int find(int x) {
	return fa[x] = fa[x] == x ? x : find(fa[x]);
}

void init() {
	for (int i = 1; i <= n; ++i) {
		fa[i] = i;
	}
}

void solve() {
	cin >> n >> m >> k;
	init();
	for (int i = 1; i <= m; ++i) {
		int x, y;
		cin >> x >> y;
	}
	for (int i = 1; i <= k; ++i) {
		cin >> q[i].s >> q[i].a >> q[i].b;
	}
	vector<int> ans;
	for (int i = k; i >= 1; --i) {
		if (q[i].s == "ask") {
			int fx = find(q[i].a);
			int fy = find(q[i].b);
			if (fx != fy) {
				ans.push_back(0);
			} else {
				ans.push_back(1);
			}
		} else {
			int fx = find(q[i].a);
			int fy = find(q[i].b);
			if (fx != fy) {
				fa[fx] = fy;
			}
		}
	}
	int sz = ans.size();
	for (int i = sz - 1; i >= 0; --i) {
		if (ans[i]) cout << "YES\n";
		else cout << "NO\n";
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
