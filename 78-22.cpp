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

const int N = 3e5 + 5;
const int M = 2e5 + 5;
const int mod = 1e9;
const int INF = 1e18;
const f64 eps = 1e-9;

const int bit = 20;
int n, m; 

struct trie {
	int s[2];
	int cnt;
}tr[N << 3];
int cntg;

void insert(int x) {
	int u = 0;
	vector<int> path;
	for (int i = bit; i >= 0; --i) {
		int ch = (x >> i) & 1;
		if (!tr[u].s[ch]) {
			tr[u].s[ch] = ++cntg;
			tr[cntg] = {};
		}
		u = tr[u].s[ch];
		path.push_back(u);
	}
	if (tr[u].cnt) return;
	for (int p : path) {
		tr[p].cnt++;
	}
}

int query(int x) {
	int u = 0;
	int res = 0;
	for (int i = bit; i >= 0; --i) {
		int ch = (x >> i) & 1;
		int son = tr[u].s[ch];
		if (!tr[son].cnt) {
			break;
		} else {
			if (tr[son].cnt == (1 << i)) {
				res |= (1 << i);
				son = tr[u].s[ch ^ 1];
			}
			if (!son) break;
			u = son;
		}
	}
	return res;
}

void init() {
	cntg = 0;
	tr[0] = {};
}

void solve() {
	cin >> n >> m;
	init();
	for (int i = 1; i <= n; ++i) {
		int x; cin >> x;
		insert(x);
	}
	int tag = 0;
	for (int i = 1; i <= m; ++i) {
		int x; cin >> x;
		tag ^= x;
		int res = query(tag);
		cout << res << "\n";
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
