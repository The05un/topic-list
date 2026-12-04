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

const int N = 5e5 + 5;
const int M = 2e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, q;
int arr[N];
int sor[N];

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
	for (int i = 1; i <= bnum; ++i) {
		sort(sor + bl[i], sor + br[i] + 1);
	}
}

void update(int x, int v) {
	arr[x] = v;
	for (int i = bl[bi[x]]; i <= br[bi[x]]; ++i) {
		sor[i] = arr[i];
	}
	sort(sor + bl[bi[x]], sor + br[bi[x]] + 1);
}

int query(int a, int b, int c) {
	int ba = bi[a];
	int bb = bi[b];
	int cnt = 0;
	if (ba == bb) {
		for (int i = a; i <= b; ++i) {
			if (arr[i] >= c) cnt++;
		}
	} else {
		for (int i = a; i <= br[ba]; ++i) {
			if (arr[i] >= c) cnt++;
		}
		for (int i = bl[bb]; i <= b; ++i) {
			if (arr[i] >= c) cnt++;
		}
		for (int i = ba + 1; i <= bb - 1; ++i) {
			cnt += (sor + br[i] + 1) - lower_bound(sor + bl[i], sor + br[i] + 1, c);
		}
	}
	return cnt;
}

void solve() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
		sor[i] = arr[i];
	}
	build();
	cin >> q;
	for (int i = 1; i <= q; ++i) {
		int op; cin >> op;
		if (op) {
			int a, b;
			cin >> a >> b;
			update(a, b);
		} else {
			int a, b, c;
			cin >> a >> b >> c;
			cout << query(a, b, c) << "\n";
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
