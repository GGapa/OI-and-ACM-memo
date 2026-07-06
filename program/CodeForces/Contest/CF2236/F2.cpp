#pragma GCC optimize("Ofast")
#pragma GCC optimize("O3,unroll-loops")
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

const LL MOD = 1e9 + 7;
const int Mx = 1e4;
VI P;
bool us[Mx];

void solve() {
    int n, x;
    cin >> n >> x;
    map<int, int> cnt;
    for (auto w : P) {
        if (w * w > x) break;
        while (x % w == 0) {
            x /= w;
            cnt[w]++;
        }
    }
    if (x > 1) cnt[x]++;

    VI a(n);
    rep(i, 0, n - 1) cin >> a[i];

    map<int, VI> w1;
    rep(i, 0, n - 1) {
        for (auto w : P) {
            if (w * w > a[i]) break;
            int sum = 0;
            while (a[i] % w == 0) {
                a[i] /= w;
                sum++;
            }
            if (sum > 0) w1[w].push_back(sum);
        }
        if (a[i] > 1) w1[a[i]].push_back(1);
    }

    LL Ans = 1;
    for (auto &[id, e] : w1) {
        int mx = 0;
        for (auto s : e) mx = max(mx, s);

        vector<VI> dp(cnt[id] + 1, VI(mx + 1, 0));
        dp[0][0] = 1;

        for (auto w : e) {
            vector<VI> dp1(cnt[id] + 1, VI(mx + 1, 0));
            rep(i, 0, w) {
                rep(j, 0, cnt[id]) {
                    rep(k, 0, mx) {
                        if (j + min(i, k) <= cnt[id]) {
                            dp1[j + min(i, k)][max(i, k)] = (dp1[j + min(i, k)][max(i, k)] + dp[j][k]) % MOD;
                        }
                    }
                }
            }
            swap(dp, dp1);
        }

        LL s = 0;
        rep(i, 0, mx) s = (s + dp[cnt[id]][i]) % MOD;
        Ans = (Ans * s) % MOD;
        cnt[id] = 0;
    }

    for (auto s : cnt) {
        if (s.second > 0) Ans = 0;
    }
    cout << Ans << "\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    rep(i, 2, Mx - 1) {
        if (!us[i]) {
            P.push_back(i);
            for (int j = i * i; j < Mx; j += i) {
                us[j] = true;
            }
        }
    }

    int T;
    if (cin >> T) {
        while (T--) solve();
    }
    return 0;
}