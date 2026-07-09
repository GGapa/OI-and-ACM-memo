#include <bits/stdc++.h>
//#include <bits/extc++.h>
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
    LL cur = 0;
    VI a(n + 1), cnt(n + 3, 0), pos(n + 2, 0);
    rep(i, 1, n) {
        cin >> a[i];
        pos[a[i]]++;
        cur += a[i] * 1ll * (n - i);
    }
    LL ans = 0;
    per(i, n, 1) {
        cnt[i] = cnt[i + 1] + pos[i];
        cur -= 1LL * cnt[i] * (cnt[i] - 1) / 2;
    }
    rep(i, 1, n) ans = max(ans, cur - (n - i) + (cnt[a[i]] - 1));
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}