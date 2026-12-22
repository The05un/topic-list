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

const int N = 1e6 + 5;
const int M = 2e6 + 5;
const int mod = 998244353;
const int INF = 1e9;
const f64 eps = 1e-9;

vector<char> segmented_sieve(int L, int R) {
    int lim = sqrt(R);
    vector<char> mark(lim + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= lim; ++i) {
        if (!mark[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= lim; j += i) {
                mark[j] = 1;
            }
        }
    }
    vector<char> isPrime(R - L + 1, 1);
    for (int i : primes) {
        for (int j = max(i, (L + i - 1) / i) * i; j <= R; j += i) {
            isPrime[j - L] = 0;
        }
    }
    for (int x = L; x <= min(R, 1LL); x++) {
        isPrime[x - L] = 0;
    }
    return isPrime;
}

void solve() {
    int m, n;
    cin >> m >> n;
    auto vis = segmented_sieve(m, n);
    for (int i = m; i <= n; ++i) {
        if (vis[i - m]) {
            cout << i << "\n";
        }
    }
    cout << "\n";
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
