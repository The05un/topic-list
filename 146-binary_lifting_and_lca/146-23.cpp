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
const int M = 2e6 + 5;
const int mod = 998244353;
const int INF = 1e18;
const f64 eps = 1e-9;

int n, k, s;
int arr[N];

int lon[N];
int st[20][N];
int p;

void prepare() {
    for (int i = 1; i <= n + 1; ++i) {
        st[0][i] = lon[i];
    }
    for (int i = 1; i <= p; ++i) {
        for (int j = 1; j <= n + 1; ++j) {
            st[i][j] = st[i - 1][st[i - 1][j]];
        }
    }
}

int longest(int pos) {
    int kk = k;
    int po = pos;
    for (int i = p; i >= 0;  --i) {
        if ((1 << i) > kk) continue;
        kk -= (1 << i);
        po = st[i][po];
    }
    return po - pos;
}

void init() {
    arr[n + 1] = n + 1;
    p = log2(k);
}

void solve() {
    cin >> n >> k >> s;
    init();
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    int sum = 0;
    for (int i = 1, r = 0; i <= n + 1; ++i) {
        while (sum <= s && r < n + 1) {
            sum += arr[++r];
        }
        lon[i] = r;
        // pp(i, lon[i]);
        sum -= arr[i];
    }
    prepare();
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        ans = max(ans, longest(i));
    }
    cout << ans << "\n";
}

signed main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
