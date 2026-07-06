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

constexpr int N = 6000 + 5;

int F[N][N];

void solve() {
    int n; cin >> n;
    int ans = 0;
    vector<int> A(n + 1);
    rep(i, 1, n) cin >> A[i];
    rep(i, 1, n) rep(j, 1, n) F[i][j] = 0;
    
    rep(i, 1, n) {
        int x = A[i], mn = A[i], mx = A[i];
        vector<int> br(n + 1);

        per(j, i, 1) {
            int y = A[j];
            if(br[y]) break;
            br[y] = 1;
            mn = min(mn, y); mx = max(mx, y);
            if(mx - mn == i - j) F[mn][mx]++;
        }
    }
    per(ans, n, 0) rep(i, 1, n - ans * 2 + 1) if(F[i][i + ans - 1] && F[i + ans][i + ans * 2 - 1])
        return cout << ans << '\n', void();
    // puts("0");
    cout << 0 << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}