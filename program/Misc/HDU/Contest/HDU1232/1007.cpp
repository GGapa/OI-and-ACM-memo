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
    int n, d; cin >> n >> d;
    string s; cin >> s; 
    d = __gcd(d * 2, n);
    // cerr << d << '\n';
    vector<VI> cnt(d + 1, VI(30));
    for(int i = 0, j = 0; i < n; i++, (++j) %= d) cnt[j][s[i] - 'a']++;
    
    int ans = 0;
    auto calc = [&](int i, int j) {
        return cnt[i][j] + cnt[d - i - 1][j];
    };
    auto get = [&](int i) {
        int it = 0;
        rep(j, 0, 25) if(calc(i, j) > calc(i, it)) it = j; 
        return it;
    };
    rep(i, 0, (d - 1) / 2) {
        int mx = 0;
        rep(c, 0, 25) mx = max(mx, calc(i, c));
        ans += (2 * n / d - mx) / (1 + (i == d - i - 1));
    }
    // if(n & 1) ans /= 2;
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}