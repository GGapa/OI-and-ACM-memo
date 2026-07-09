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
    int n; cin >> n;
    vector<int> A(n + 1), ri(n + 2);
    rep(i ,1, n) cin >> A[i];
    LL ans = 0; int mx = 0;
    for(int i = n, mn = n; i >= 1; i--) {
        if(A[i] < A[mn]) mn = i;
        ri[i] = mn;
        ans += A[i] - A[mn];
    }
    rep(i ,1, n) mx = max(mx, ri[i] - i);
    // cerr<< ans <<  " " << mx << '\n';
    cout << ans + mx << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}