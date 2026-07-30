// 不会 1e18 的质因数分解怎么办？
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

LL mul(LL a, LL b, LL m) {
    return (__int128)a * b % m;
}

LL qpow(LL a, LL b, LL m) {
    LL res = 1;
    for (; b; b >>= 1) {
        if (b & 1) res = mul(res, a, m);
        a = mul(a, a, m);
    }
    return res;
}

bool is_prime(LL n) {
    if (n < 2) return false;
    static const LL base[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    LL d = n - 1; int s = 0;
    while ((d & 1) == 0) d >>= 1, ++s;
    for (LL a : base) {
        if (a % n == 0) continue;
        LL x = qpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; ++r) {
            x = mul(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

LL pollard_rho(LL n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    while (true) {
        LL c = rand() % (n - 1) + 1;
        auto f = [&](LL x) { return (mul(x, x, n) + c) % n; };
        LL x = rand() % n, y = f(x), d;
        while ((d = __gcd(abs(x - y), n)) == 1) {
            x = f(x);
            y = f(f(y));
        }
        if (d != n) return d;
    }
}

void factor(LL n, unordered_map<LL, int> &cnt) {
    if (n == 1) return;
    if (is_prime(n)) {
        ++cnt[n];
        return;
    }
    LL d = pollard_rho(n);
    factor(d, cnt);
    factor(n / d, cnt);
}

void solve() {
    LL x; cin >> x;
    if (x == 1) {
        cout << 0 << '\n';
        return;
    }
    unordered_map<LL, int> cnt;
    factor(x, cnt);
    int ans = 0;
    for (auto &[p, e] : cnt) ans = max(ans, int(log2(e)) + 1);
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    srand(time(0));
    int T; cin >> T;
    while(T--) solve();
    return 0;
}