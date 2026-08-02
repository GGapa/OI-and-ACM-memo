#include <bits/stdc++.h>
// #include <bits/extc++.h>
#define rep(i, a, b) for(int i = (a), stOwrh = (b); i <= stOwrh; i++)
#define per(i, a, b) for(int i = (a), stOwrh = (b); i >= stOwrh; i--)
using namespace std;
// using namespace __gnu_pbds;
using LL = long long;
using ULL = unsigned long long;
using VI = vector<int>;
template<int siz>
using AI = array<int, siz>;

constexpr int mod = 998244353;

void solve() {
    int n; cin >> n;
    vector<int> A(n + 1);
    rep(i ,1, n) cin >> A[i];

    mt19937_64 rng(114514); 
    vector<vector<ULL>> ha(n + 1, vector<ULL>(4));
    rep(i, 1, n) rep(j, 0, 3) ha[i][j] = rng();

    vector<ULL> pre(n + 1);
    rep(i, 1, n) pre[0] ^= ha[i][0];

    vector<LL> F(n + 1);
    F[0] = 1;
    unordered_map<ULL, LL> sum;
    sum[pre[0]] = F[0];

    vector<VI> pos(n + 1);
    int l = 0;
    rep(i, 1, n) {
        int x = A[i];
        int cnt =  pos[x].size();
        pre[i] = pre[i - 1] ^ ha[x][cnt % 4];
        pos[x].emplace_back(i);
        cnt = pos[x].size();
        pre[i] ^= ha[x][cnt % 4];

        if(cnt >= 5) {
            while(l < pos[x][cnt - 5]) {
                sum[pre[l]] = (sum[pre[l]] - F[l] + mod) % mod;
                l++;
            }
        }
        F[i] = sum[pre[i]];
        (sum[pre[i]] += F[i]) %= mod;
    }
    cout << F[n] << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}
/*
为什么没有想出来：
1. 不知道可以使用哈希来维护颜色段。
2. 莫名其妙就不会使用 DP 来计数了
*/