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
    int n; cin >> n;
    vector<int> A, B(n + 1);

    bool tag = 1;
    rep(i, 1, n) cin >> B[i];
    for(int i = 1; i <= n; i++) if(B[i] < B[i - 1]) tag = 0;
    if(tag) return cout << (tag ? "Bob" : "Alice") << '\n', void();

    tag = 1;
    for(int i = 1, x; i <= n; i++) {
        // cin >> x;
        x = B[i];
        if(x == 1) A.emplace_back(1);
        vector<int> tmp;
        for(int j = 2; j * j <= x; j++) {
            while(x % j == 0 && x != 1) x /= j, tmp.emplace_back(j);
        }
        if(x != 1)tmp.emplace_back(x);
        reverse(tmp.begin(), tmp.end());
        for(auto a : tmp) A.emplace_back(a);
        
    }
    // bool tag = 1;
    for(int i = 1; i <= A.size() - 1; i++) if(A[i] < A[i - 1]) tag = 0;
    cout << (tag ? "Bob" : "Alice") << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}