#include <bits/stdc++.h>
#define rep(i, a, b) for(int i = (a), stOwxc = (b); i <= stOwxc; i++)
#define per(i, a, b) for(int i = (a), stOwxc = (b); i >= stOwxc; i--)
using namespace std;
typedef long long ll;
using VI = vector<int>;

struct SCC {
    int n, idx, cnt;
    vector<VI> G;
    vector<int> stk, dfn, low, belong;
    SCC(int _n) : n(_n), G(_n + 1), low(_n + 1), belong(_n + 1), dfn(_n + 1), idx(0), cnt(0) {}
    void add(int u, int v) { G[u].push_back(v); }
    int dfs(int x) {
        low[x] = dfn[x] = ++idx;
        stk.push_back(x);
        for (int y : G[x]) {
            if(!dfn[y]) low[x] = min(low[x], dfs(y));
            else if(!belong[y]) low[x] = min(low[x], dfn[y]);
        }
        if(low[x] == dfn[x]) {
            cnt++;
            for (int y = -1; y != x; stk.pop_back()) y = stk.back(), belong[y] = cnt;
        }
        return low[x];
    }
    bool sat(VI& val) {
        rep(i, 1, n) if(!dfn[i]) dfs(i);
        int m = n >> 1;
        val.assign(m + 1, 0);
        rep(i, 1, m) {
            if(belong[i] == belong[i + m]) return false;
            val[i] = belong[i] < belong[i + m];
        }
        return true;
    }
};

void solve() {
    int n; cin >> n;
    int m = n - 1;
    vector<int> ex(m + 1), ey(m + 1), deg(n + 1, 0), last(n + 1, -1), sec(n + 1, -1);
    rep(i, 1, m) {
        int x, y; cin >> x >> y;
        ex[i] = x; ey[i] = y;
        deg[x]++; deg[y]++;
        if(last[x] == -1) last[x] = i;
        else sec[x] = last[x], last[x] = i;
        if(last[y] == -1) last[y] = i;
        else sec[y] = last[y], last[y] = i;
    }

    auto op = [&](int i, int v) { return ex[i] == v ? i : i + m; };
    auto neg = [&](int p) { return p > m ? p - m : p + m; };
    auto add = [&](SCC& s, int a, int b) {
        s.add(a, b);
        s.add(neg(b), neg(a));
    };

    vector<int> val;
    bool ok;
    {
        SCC s(2 * m);
        rep(i, 1, m) {
            if(deg[ex[i]] == 1) add(s, i, i + m);
            if(deg[ey[i]] == 1) add(s, i + m, i);
        }
        rep(v, 1, n) if(deg[v] >= 2) add(s, op(last[v], v), op(sec[v], v));
        ok = s.sat(val);
    }
    if(!ok) {
        SCC s(2 * m);
        rep(v, 1, n) if(deg[v] >= 2) add(s, op(last[v], v), neg(op(sec[v], v)));
        s.sat(val);
        cout << 2 << '\n';
    } 
    else cout << 1 << '\n';
    rep(i, 1, m) cout << (val[i] ? ex[i] : ey[i]) << " \n"[i == m];
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}
/*
问题转化为按照顺序对所有的边定向，使得一个没有出度的点尽量的少，并且入度尽量的大。
猜测 1，一个点如果归零后不可能再次被赋值，这样子显然是不优秀的。（这个是假的）
猜测 2，答案只可能在 1、2 之间

考虑答案何时为 1，我们要求所有的点在最后都有 >= 2 个节点指向它，那么只需要考虑最后两个
叶子节点一定不选，保证为 0 
先验证答案是否可以为 0，然后考虑答案为 2
答案为 2 那么就只需要保证所有的边都不超过 1 就行了
这样是否能够做到？
*/

