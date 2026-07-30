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
    vector<VI> G(n + 1);
    vector<int> deg(n + 1), used(n + 1);
    rep(i, 1, n) {
        int x, y; cin >> x >> y;
        G[x].push_back(y); G[y].push_back(x);
        deg[x]++; deg[y]++;
    }
    queue<int> q;
    rep(i, 1, n) if(deg[i] == 1) {
        used[i] = 1; q.push(i);
    }
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for(auto v : G[u]) if(!used[v]) {
            if(--deg[v] == 1) {
                used[v] = 1; q.push(v);
            }
        }
    }
    int remain = 0;
    rep(i, 1, n) if(!used[i]) remain++;
    LL ans = (n - remain * inv(2) % mod + mod) % mod;
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}