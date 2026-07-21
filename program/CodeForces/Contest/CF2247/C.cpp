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

// 卧槽，题怎么又读错了（流汗黄豆

void solve() {
    int n; cin >> n;
    vector<int> A(n + 1), B(n + 1);
    rep(i ,1, n) cin >> A[i];
    rep(i ,1, n) cin >> B[i];
    if(A == B) return cout << "0\n", void();
    if(count(B.begin() + 1, B.end(), 1) == n || count(A.begin() + 1, A.end(), 0) == n) return cout << "-1\n", void();
    int tag = 0;
    rep(i ,1, n) if(A[i] == 1 && B[i] == 0) tag++;
    if(tag % 2) return cout << 1 << '\n', void();
    cout << 2 << '\n', void();
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}