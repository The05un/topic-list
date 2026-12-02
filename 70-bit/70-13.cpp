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
const int mod = 1e9;
const int INF = 1e18;
const f64 eps = 1e-9;

int n;
int arr[N];
int tr[N];

int lowbit(int x) {
	return x & (-x);
}

void add(int x, int v) {
	for (int i = x; i <= n; i += lowbit(i)) {
		tr[i] += v;
	}
}

int kth(int k) {
	int pos = 0, s = 1;
	while (s <= (n >> 1)) {
		s <<= 1;
	}
	for (; s > 0; s >>= 1) {
		if (pos + s > n) continue;
		if (k <= tr[pos + s]) continue;
		k -= tr[pos + s];
		pos += s;
	}
	return pos + 1;
}

void solve() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> arr[i];
		tr[i] = lowbit(i);
	}
	for (int i = 1; i <= n; ++i) {
		int x; cin >> x;
		int pos = kth(x);
		cout << arr[pos] << (i == n ? "\n" : " ");
		add(pos, -1);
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
