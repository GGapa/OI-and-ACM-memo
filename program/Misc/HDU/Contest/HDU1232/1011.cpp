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
    int n, q; cin >> n >> q; 
    vector<int> A(n + 1);
    rep(i ,1, n) cin >> A[i];
    int sum = accumulate(A.begin(), A.end(), 0);
    for(int i = 1, u, v; i < n; i++)   cin >> u >> v;
    while(q--) {
        int x; cin >> x;
        if(A[x] != 0) cout << 0 << '\n';
        else cout << sum + 1 << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}