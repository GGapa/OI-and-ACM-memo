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
    int n, k; cin >> n >> k;
    vector<int> A(n + 1);
    rep(i ,1, n) cin >> A[i];
    sort(A.begin() + 1, A.end(), greater<int>());
    for(int l = 1,r = l; l <= n; l = r) {
        while(r <= n && A[r] == A[l]) r++;
        if(((r - l) & 1) == 0) return cout << "YES\n", void();
        else if(r <= n && A[r - 1] - A[r] <= k) return cout << "YES\n", void();
    }
    cout << "NO\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}