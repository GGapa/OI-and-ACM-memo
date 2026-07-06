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

constexpr int N = 2e5 + 5;

int n; 
vector<int> G[N];
int dep[N], ans, mn[N], son[N]; 

void dfs(int x, int fa) {
    mn[x] = INT_MAX; dep[x] = 1;
    vector<int> tmp;
    for(auto to : G[x]) {
        if(to == fa) continue;
        dfs(to, x);
        dep[x] = max(dep[x], dep[to] + 1);
        tmp.emplace_back(dep[to]);
    }
    sort(tmp.begin(), tmp.end(), greater<>());
    if(tmp.size() >= 2) ans += tmp[1];
}

void solve() {
    cin >> n;
    rep(i, 1, n) G[i].clear(), son[i] = 0;
    ans = 0;
    for(int i = 2, x; i <= n; i++) {
        cin >> x; G[x].emplace_back(i);
        G[i].emplace_back(x);
        son[x]++;
    }
    dfs(1, -1);
    cout << ans + n << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}