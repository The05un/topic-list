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
const int M = 1e7 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n;
int ans;

struct trie {
	int s[26];
	int fa, dep;
	int bst, has;
}tr[N];
int cntg;

void insert(const string &a) {
	int u = 0;
	int sz = a.size();
	for (int i = 0; i < sz; ++i) {
		int ch = a[i] - 'a';
		if (!tr[u].s[ch]) {
			tr[u].s[ch] = ++cntg;
			tr[cntg] = {};
			tr[cntg].fa = u;
		}
		u = tr[u].s[ch];
	}
	tr[u].has = 1;
}

void pull(int u) {
	tr[u].bst = tr[u].has ? u : 0;
	for (int i = 0; i < 26; ++i) {
		int v = tr[u].s[i];
		if (!v) continue;
		int p = tr[v].bst;
		if (p && (tr[p].dep > tr[tr[u].bst].dep)) {
			tr[u].bst = p;
		}
	}
}

void dfs(int u, int dep) {
	tr[u].dep = dep;
	for (int i = 0; i < 26; ++i) {
		int v = tr[u].s[i];
		if (!v) continue;
		dfs(v, dep + 1);
	}
	pull(u);
	if (!u || tr[u].has) return;
	int v = tr[u].bst;
	tr[v].has = 0;
	tr[u].has = 1;
	for (int p = v; p != u; p = tr[p].fa) {
		pull(p);
	}
	pull(u);
}

void compute(int u) {
	if (tr[u].has) ans += tr[u].dep;
	for (int i = 0; i < 26; ++i) {
		int v = tr[u].s[i];
		if (!v) continue;
		compute(v);
	}
}

void init() {
	cntg = ans = 0;
	tr[0] = {};
}

void solve() {
	cin >> n;
	init();
	for (int i = 1; i <= n; ++i) {
		string t;
		cin >> t;
		insert(t);
	}
	dfs(0, 0);
	compute(0);
	cout << ans << "\n";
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
