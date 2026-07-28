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

struct Node {
    LL a, b;
    int id;
    bool operator<(const Node& rhs) const {
        return a * rhs.b < rhs.a * b;
    }
};

void solve() {
    int n; cin >> n;
    vector<int> A(n + 1), B(n + 1), F(n + 1);
    rep(i ,1, n) cin >> A[i];
    rep(i ,1, n) cin >> B[i];
    rep(i ,1, n) cin >> F[i];
    
    vector<int> fa(n + 1);
    vector<LL> sa(n + 1), sb(n + 1);
    iota(fa.begin(), fa.end(), 0);
    priority_queue<Node> q;
    auto find = [&](int x) {
        while(x != fa[x]) x = fa[x] = fa[fa[x]];
        return x;
    };
    LL ans = 0;
    auto merge = [&](int x, int y) {
        int fx = find(x), fy = find(y);
        if (fx == fy) return;
        ans += sa[fx] * sb[fy];
        fa[fx] = fy;
        sa[fy] += sa[fx]; sb[fy] += sb[fx];
        if (fy != 0) q.push({sa[fy], sb[fy], fy});
    };
    rep(i, 1, n) {
        sa[i] = A[i]; sb[i] = B[i];
        q.push({sa[i], sb[i], i});
    }
    while (!q.empty()) {
        auto [a, b, x] = q.top(); q.pop();
        int fu = find(x);
        merge(x, F[x]);
    }
    cout << ans << "\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}