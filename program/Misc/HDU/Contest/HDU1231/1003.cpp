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

// namespace pretest {
//     void main() {
//         for(LL i = 1, sum = 0, cnt = 0; i <= 1e18; cnt++) {
//             sum += i;
//             i = sum;
//             cerr << cnt << " " << i << '\n';
//         }
//     }
// }

void solve() {
    // pretest::main();
    int n; cin >> n;
    const int N = 100;
    vector<LL> F(N + 5, LLONG_MAX);
    F[0] = 0;
    rep(i, 1, n) {
        LL x; cin >> x;
        per(i, N, 0) if(x >= F[i]) {
            F[i + 1] = min(F[i + 1], F[i] + x);
        }
    }
    per(i, N, 1) if(F[i] != LLONG_MAX) return cout << i << '\n', void();
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}