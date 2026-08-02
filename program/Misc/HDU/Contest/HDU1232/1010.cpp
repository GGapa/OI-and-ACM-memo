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

constexpr int mod = 998244353;

namespace pre {
    constexpr LL qpow(LL x, LL y){
        LL ret = 1;
        for(; y; y >>= 1) {
            if(y & 1) (ret = ret * x % mod);
            (x = x * x % mod) ;
        }
        return ret;
    }

    constexpr LL inv(LL x) {return qpow(x, mod - 2); }
}   
using namespace pre;

void solve() {
    int n; cin >> n;
    vector<int> A(n + 1);
    rep(i ,1, n) cin >> A[i];

    vector<int> F(n + 1); 
    vector<int> cnt(n + 1), lst(n + 1), can(n + 1);
    int must = 1; F[must] = 1;
    set<int> s;

    rep(i, 1, n) {
        int x = A[i];
        if(s.empty()) can[i] = 1;
        cnt[x]++; can[i] += can[i - 1]; lst[x] = i;
        if(cnt[x] != 1 && cnt[x] % 4 == 1) {
            F[i] = F[must] * 1ll * qpow(2, can[i] - can[max(must, lst[x])]) % mod;
            must = i;
        }
        if(cnt[x] % 4 == 0) s.erase(x);
        else s.insert(x);
    }

    cout << F[must] * 1ll * qpow(2, can[n] - can[must]) % mod << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}
/*
1
8
1 1 1 2 2 2 2 1
F[i] 代表最后一个分界点插在 i-1 到 i 中的方案数是多少。

*/