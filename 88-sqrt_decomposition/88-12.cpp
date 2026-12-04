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
const int M = 400 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q;
int arr[N];
int sor[N], cnt;

int blen, bnum;
int bi[N];
int bl[N], br[N];

void build() {
	blen = sqrt(n);
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; ++i) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; ++i) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = min(n, i * blen);
	}
}

void compress() {
	sort(sor + 1, sor + n + 1);
	cnt = unique(sor + 1, sor + n + 1) - (sor + 1);
	for (int i = 1; i <= n; ++i) {
		arr[i] = lower_bound(sor + 1, sor + cnt + 1, arr[i]) - sor;
	}
}

int pr[M][N];
int ra[M][M];

int getcnt(int l, int r, int v) {
	return pr[r][v] - pr[l - 1][v];
}

void prepare() {
	for (int i = 1; i <= bnum; ++i) {
		for (int j = 1; j <= cnt; ++j) {
			pr[i][j] = pr[i - 1][j];
		}
		for (int j = bl[i]; j <= br[i]; ++j) {
			pr[i][arr[j]]++;
		}
	}
	for (int i = 1; i <= bnum; ++i) {
		for (int j = i; j <= bnum; ++j) {
			int p = ra[i][j - 1];
			int pc = getcnt(i, j, p);
			for (int k = bl[j]; k <= br[j]; ++k) {
				int c = arr[k];
				int cc = getcnt(i, j, c);
				if (cc > pc) {
					p = c;
					pc = cc;
				}
			}
			ra[i][j] = p;
		}
	}
}

int nc[N];

int query(int a, int b) {
	int res = 0;
	int ba = bi[a];
	int bb = bi[b];
	if (ba == bb) {
		for (int i = a; i <= b; ++i) {
			res = max(res, ++nc[arr[i]]);
		}
		for (int i = a; i <= b; ++i) {
			nc[arr[i]] = 0;
		}
	} else {
		for (int i = a; i <= br[ba]; ++i) {
			++nc[arr[i]];
		}
		for (int i = bl[bb]; i <= b; ++i) {
			++nc[arr[i]];
		}
		
		int p = ra[ba + 1][bb - 1];
		int pc = getcnt(ba + 1, bb - 1, p) + nc[p];
		for (int i = a; i <= br[ba]; ++i) {
			int c = arr[i];
			int cc = getcnt(ba + 1, bb - 1, c) + nc[c];
			if (cc > pc) {
				p = c;
				pc = cc;
			}
		}
		for (int i = bl[bb]; i <= b; ++i) {
			int c = arr[i];
			int cc = getcnt(ba + 1, bb - 1, c) + nc[c];
			if (cc > pc) {
				p = c;
				pc = cc;
			}
		}
		for (int i = a; i <= br[ba]; ++i) {
			nc[arr[i]] = 0;
		}
		for (int i = bl[bb]; i <= b; ++i) {
			nc[arr[i]] = 0;
		}
		res = pc;
	}
	return res;
}


void solve() {
	cin >> n >> q;
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
		sor[i] = arr[i];
	}
	
	build();
	compress();
	prepare();
	
	for (int i = 1; i <= q; ++i) {
		int l, r;
		cin >> l >> r;
		l++; r++;
		cout << query(l, r) << "\n";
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
