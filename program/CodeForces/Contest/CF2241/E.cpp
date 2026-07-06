#include <bits/stdc++.h>
#// include <bits/extc++.h>
#define rep(i, a, b) for(int i = (a), stOwrh = (b); i <= stOwrh; i++)
#define per(i, a, b) for(int i = (a), stOwrh = (b); i >= stOwrh; i--)
using namespace std;
// using namespace __gnu_pbds;
using LL = long long;
using VI = vector<int>;
template<int siz>
using AI = array<int, siz>;

constexpr int N = 2e5 + 5;

int n;
int A[N], siz[N];
vector<int> G[N];
LL ans;

void init() {
    ans = 0;
    cin >> n;
    rep(i, 1, n) G[i].clear();
    rep(i, 1, n) cin >> A[i];
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        G[u].emplace_back(v); G[v].emplace_back(u);
    }
}

void dfs(int x, int fa) {
    siz[x] = 1;
    vector<int> val;
    for(auto to : G[x]) {
        if(to == fa) continue;
        dfs(to, x);
        val.emplace_back(siz[to]);
        siz[x] += siz[to];
    }
    if(int(sqrt(A[x])) * int(sqrt(A[x])) != A[x]) return ;
    val.emplace_back(n - siz[x]);
    LL a1, a2, a3; a1 = a2 = a3 = 0;
    for(auto i : val) {
        a3 += a2 * i;
        a2 += a1 * i;
        a1 += i;
    }
    // cout << x << " " << a1 << " " << a2 << " " << a3 << '\n';
    ans += a3 + a2;
}

void solve() {
    init();
    dfs(1, -1);
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}