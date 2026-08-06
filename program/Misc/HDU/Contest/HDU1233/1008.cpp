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

constexpr int N = 8e5 + 5;

int n;

#define ls (x << 1)
#define rs (x << 1 | 1)
namespace SGT {
    struct Node {
        int sum; 
        friend Node operator+(const Node &x, const Node &y) {
            Node ret;
            ret.sum = max(x.sum, y.sum);
            return ret;
        };
    }tr[N << 2];
    void build(int x = 1, int l = 1, int r = n) {
        if(l == r) return tr[x].sum = 0, void();
        int mid = l + r >> 1;
        build(ls, l, mid); build(rs, mid + 1, r);
        tr[x] = tr[ls] + tr[rs];
    }
    void modify(int L, int R, int v, int x = 1, int l = 1, int r = n) {
        // if(tr[x].mx == 1) return ;
        if(l == r) {
            tr[x].sum = max(tr[x].sum, v);
            return ;
        } 
        int mid = l + r >> 1;
        if(L <= mid) modify(L, R, v, ls, l, mid);
        if(mid < R) modify(L, R, v, rs, mid + 1, r);
        tr[x] = tr[ls] + tr[rs];
    }
    Node query(int L, int R, int x = 1, int l = 1, int r = n) {
        if(L <= l && r <= R) return tr[x];
        int mid = l + r >> 1;
        if(L <= mid && mid < R) return query(L, R, ls, l, mid) + query(L, R, rs, mid + 1, r);
        if(L <= mid) return query(L, R, ls, l, mid);
        if(mid < R) return query(L, R, rs, mid + 1, r);
        assert(0);
        return Node{};
    }
}
#undef ls
#undef rs


void solve() {
    int q; cin >> n >> q; 
    vector<AI<3>> itv;
    vector<AI<3>> Q;
    vector<int> num;
    for(int i = 1, x, y; i <= n; i++) {
        cin >> x >> y;
        itv.push_back({x, y, y - x + 1});
        num.emplace_back(x); num.emplace_back(y);
    }
    for(int i = 1, x, y; i <= q; i++) {
        cin >> x >> y; 
        Q.push_back({x, y, i});
        num.emplace_back(x); num.emplace_back(y);
    }
    sort(itv.begin(), itv.end(), [](AI<3> &x, AI<3> &y) {
        return x[1] < y[1];
    });
    sort(Q.begin(), Q.end(), [](AI<3> &x, AI<3> &y) {
        return x[1] < y[1];
    });
    sort(num.begin(), num.end());
    num.erase(unique(num.begin(), num.end()), num.end());
    n = num.size() + 1;

    auto get = [&](int &x) {
        x = lower_bound(num.begin(), num.end(), x) - num.begin() + 1;
    };
    for(auto &[l, r, len] : itv) get(l), get(r);
    for(auto &[l, r, id] : Q) get(l), get(r);

    vector<int> ans(q + 1);
    SGT::build();
    int le = 0;
    for(auto &[l, r, id] : Q) {
        while(le < itv.size() && itv[le][1] <= r) {
            SGT::modify(itv[le][0], itv[le][0], itv[le][2]);
            le++;
        } 
        ans[id] = SGT::query(l, r).sum;
    }
    rep(i, 1, q) cout << ans[i] << "\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}