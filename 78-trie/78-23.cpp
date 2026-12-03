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

const int N = 5000 + 5;
const int M = 1e6 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, k;
string s;

struct trie {
	int s[26];
	int e;
}tr[M];
int cntg;

void insert(const string &a) {
	int u = 0;
	int sz = a.size();
	for (int i = 0; i < sz; ++i) {
		int ch = a[i] - 'a';
		if (!tr[u].s[ch]) {
			tr[u].s[ch] = ++cntg;
			tr[cntg] = {};
		}
		u = tr[u].s[ch];
	}
	tr[u].e = 1;
}

int dp[N];

void query(int pos) {
	int u = 0;
	for (int i = pos; i <= n; ++i) {
		int ch = s[i] - 'a';
		int son = tr[u].s[ch];
		if (!son) return;
		if (tr[son].e) dp[i] = (dp[i] + dp[pos - 1]) % mod;
		u = son;
	}
}

void init() {
	cntg = 0;
	tr[0] = {};
	fill(dp, dp + n + 1, 0);
}

void solve() {
	cin >> s;
	s = " " + s;
	n = s.size() - 1;
	init();
	cin >> k;
	for (int i = 1; i <= k; ++i) {
		string t;
		cin >> t;
		insert(t);
	}
	dp[0] = 1;
	for (int i = 1; i <= n; ++i) {
		query(i);
	}
	cout << dp[n] << "\n";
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