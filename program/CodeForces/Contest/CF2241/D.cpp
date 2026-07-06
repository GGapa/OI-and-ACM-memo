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
    VI A(n + 2, 0), B = A;
    rep(i, 1, n) cin >> A[i];
    rep(i, 1, n) cin >> B[i];
    rep(i, 1, n) {
        if(A[i] > B[i]) return cout << "NO\n", void();
        A[i + 1] -= B[i] - A[i];
    } 
    cout << "YES\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}