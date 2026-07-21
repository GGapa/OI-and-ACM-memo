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
    int n, k, m; cin >> n >> k >> m;
    if(m - (k - 1) <= 0) return cout << "NO\n", void();
    cout << "YES\n";
    rep(i, 1, k - 1) cout << 1 << " ";
    cout << m - (k - 1) << " ";
    rep(i, k + 1, n) cout << (LL)(m + 1) << " ";
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}