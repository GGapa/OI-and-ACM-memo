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
    int n, x, y; cin >> n >> x >> y;
    vector<int> A(n + 1);
    rep(i ,1, n) cin >> A[i];
    vector<int> B, C;
    rep(i, x + 1, y) B.emplace_back(A[i]);
    int mn = 0;
    rep(i, 0, B.size() - 1) if(B[i] < B[mn]) mn = i;
    for(int i = mn; C.size() < B.size(); (++i) %= B.size()) C.emplace_back(B[i]);

    mn = 0;
    while(mn <= x && A[mn] < C[0]) mn++;
    if(mn > x) {
        mn = y + 1;
        while(mn <=n && A[mn] < C[0]) mn++;
    }
    mn--;
    rep(i, 1, min(x, mn)) cout << A[i] << " ";
    rep(i, y + 1, min(mn, n)) cout << A[i] << " ";
    rep(i, 0, C.size() - 1) cout << C[i] << " ";
    rep(i, mn + 1, x) cout << A[i] << " ";
    rep(i, max(y + 1, mn + 1), n) cout << A[i] << " ";
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}