// 2026“钉耙编程”中国大学生算法设计暑期联赛（1）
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
    int x, y, n, m; cin >> x >> y >> n >> m;
    vector<int> A(n), B(m);
    for(auto &a : A) cin >> a;
    for(auto &b : B) cin >> b;
    A.emplace_back(0); B.emplace_back(0);
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    LL ans = LONG_LONG_MIN;
    ans = max(ans, 1ll * (x + A.back()) * (y + B.back()));
    ans = max(ans, 1ll * (x + A.front()) * (y + B.back()));
    ans = max(ans, 1ll * (x + A.back()) * (y + B.front()));
    ans = max(ans, 1ll * (x + A.front()) * (y + B.front()));
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}