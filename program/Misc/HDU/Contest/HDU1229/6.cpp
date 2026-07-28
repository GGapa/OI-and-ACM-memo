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

namespace binom {
    constexpr int N = 1e6 + 5;
    LL fac[N], iv[N];
 
    void init() {
        fac[0] = 1;
        rep(i, 1, N - 1) fac[i] = fac[i - 1] * i % mod;
        iv[N - 1] = inv(fac[N - 1]); 
        per(i, N - 2, 0) iv[i] = iv[i + 1] * (i + 1) % mod;
    }
 
    LL C(int y, int x) {
        if(x < 0 || y < 0 || y - x < 0) return 0;
        return fac[y] * iv[x] % mod * iv[y - x] % mod;
    }   
}
using binom::C; 

namespace pre {
    template <typename T>
    constexpr T qpow(T x, LL y){
        T ret(1);
        for(; y; y >>= 1) {
            if(y & 1) (ret = ret * x );
            (x = x * x  ) ;
        }
        return ret;
    }

    template <typename T>
    constexpr T inv(T x) {return qpow(x, mod - 2); }
}   
using namespace pre;


void solve() {
    int n; cin >> n;
    vector<int> A(n + 1);
    LL sum = 0;
    rep(i, 1, n) {
        cin >> A[i];
        (sum += A[i]) %= mod;
    }
    
    LL ans = (sum * (n + 3) % mod + A[1] + A[n]) % mod;
    ans = ans * inv(6LL) % mod;
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}
/*
考虑每个灯能够产生多少的贡献。
这道题实际上是伪期望，只需要计算贡献的总和就行了。那么如何计算贡献的总和？
左端点的数量 * a_i
对于一个左端点，其贡献就是 a_i
如何计算左端点 j？左端点成功的条件是 j - 1 不开，其在 i 之前，
也就说 j、i、j - 1 的排列顺序是合理的。

n! 种排列方式，j 能够作为左端点的，占有 n! / 6 种 (n - 3) 个满足条件
j = 1 的时候占有 n! / 2 种，只需要在 i 前面
j = i 的时候，只需要保证 j - 1 在后，n! / 2 种
j - 1 = i 的时候，j 不可能作为左端点。

i = 1 时，i 一定作为左端点，i = j 满足，对于 j + 1 不满足，所以还有 (n - 2)
i = n 同理。
*/