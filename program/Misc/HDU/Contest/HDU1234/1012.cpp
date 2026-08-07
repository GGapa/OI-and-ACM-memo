#include <bits/stdc++.h>
// #include <bits/extc++.h>
#define rep(i, a, b) for(int i = (a), stOwrh = (b); i <= stOwrh; i++)
#define per(i, a, b) for(int i = (a), stOwrh = (b); i >= stOwrh; i--)
using namespace std;
// using namespace __gnu_pbds;
using LL = long long;
using VI = vector<int>;
template<int siz>
using AI = array<int, siz>;

void solve() {
    int n; cin >> n;
    vector<int> A(n + 1);
    rep(i, 1, n) cin >> A[i];
    vector<VI> G(n + 1);
    for(int i = 2, f; i <= n; i++) cin >> f, G[f].emplace_back(i);

    {
        LL sum = accumulate(A.begin() + 2, A.end(), 0ll);
        if(sum > 0) return cout << 1 << '\n', void();
        else if(sum < 0) return cout << -1 << '\n', void();
    }

    vector<int> dep(n + 1); 
    dep[1] = 1;
    auto dfs = [&](auto self, int x) -> void {
        for(auto to : G[x])  {
            dep[to] = dep[x] + (x != 1 && x < to ? 1 : 0);
            self(self, to);
        }
    };

    dfs(dfs, 1);
    using BI = __int128_t;
    BI sum = 0;
    rep(i, 2, n) sum += 1ll * A[i] * dep[i];

    if(sum > 0)  cout << -1 << '\n';
    else if(sum < 0)  cout << 1 << '\n';
    else  cout << 0 << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}