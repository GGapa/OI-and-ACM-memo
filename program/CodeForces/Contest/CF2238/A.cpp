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
    int n, c; cin >> n >> c;
    vector<int> A(n + 1), B(n + 1);
    int ans = INT_MAX, sum = 0;
    bool able = 1;
    rep(i ,1, n) cin >> A[i];
    rep(i, 1, n) {
        cin >> B[i];
        if(A[i] < B[i]) able = 0;
        sum += A[i] - B[i];
    }
    if(able) ans = min(ans, sum);
    sum = c;
    sort(A.begin(), A.end()); sort(B.begin(), B.end());
    able = 1;
    rep(i, 1, n) {
        if(A[i] < B[i]) able = 0;
        sum += A[i] - B[i];
    }
    if(able) ans = min(ans, sum);
    if(ans == INT_MAX) ans = -1;
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}