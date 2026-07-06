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

void solve() {
    int a, b, x; cin >> a >> b >> x;
    if(a > b) swap(a, b);
    int ans = b - a;
    int cnt = 0;
    while(a != 0 || b != 0) {
        cnt++;
        b /= x;
        if(a > b) swap(a, b);
        ans = min(ans, b - a + cnt);
    }
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}