// 我草，怎么做了半天发现题读错了呀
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
    int m = 2 * n;
    VI a(m + 1), vis(m + 1, 0);
    rep(i, 1, m) cin >> a[i];

    int ans = 0, mid = 0;

    auto check_mex = [&](int l, int r) {
        rep(j, 0, m) vis[j] = 0;
        while(l >= 1 && r <= m && a[l] == a[r]) {
            vis[a[l]] = vis[a[r]] = 1;
            l--, r++;
        }
        rep(j, 0, n) if(!vis[j]) { ans = max(ans, j); break; }
    };

    rep(i, 1, m) {
        if(a[i] == 0) {
            check_mex(i, i);
            mid += i;
        }
    }

    if(mid % 2 == 1) check_mex(mid / 2, (mid + 1) / 2);
    else check_mex(mid / 2, mid / 2);

    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}