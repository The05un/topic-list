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
const int M = 1e5 + 5;
const int mod = 1e9 + 7;
const int INF = 1e18;
const int NINF = -1e9 - 7;
const f64 eps = 1e-9;

int n, m;
set<int> ver;
vector<set<int>> edge;

int ccs;
vector<vector<int>> ans;

void bfs() {
    queue<int> q;
    vector<int> todo;
    for (int i = 1; i <= n; ++i) {
        if (ver.count(i)) {
            vector<int> com = {i};
            q.push(i);
            ++ccs;
            ver.erase(i);
            while (!q.empty()) {
                int t = q.front(); q.pop();
                todo.clear();
                for (int j : ver) {
                    if (!edge[t].count(j)) {
                        todo.push_back(j);
                    }
                }
                for (int j : todo) {
                    ver.erase(j);
                    com.push_back(j);
                    q.push(j);
                }
            }
            ans.push_back(com);
        }
    }
}

void init() {
    ver.clear();
    edge.assign(n + 1, {});
    ans.clear();
    ccs = 0;
}

void solve() {
    cin >> n >> m;
    init();
    for (int i = 1; i <= n; ++i) {
        ver.insert(i);
    }
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        a++; b++;
        edge[a].insert(b);
        edge[b].insert(a);
    }
    bfs();
    cout << ccs << "\n";
    for (const auto &v : ans) {
        int sz = v.size();
        cout << sz << " ";
        for (int i = 0; i < sz; ++i) {
            cout << v[i] - 1 << (i == sz - 1 ? "\n" : " ");
        }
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
