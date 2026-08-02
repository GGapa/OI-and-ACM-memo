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

constexpr int N = 2e5 + 5;

int n, q;
int a[N];

#define ls (x << 1)
#define rs (x << 1 | 1)
namespace SGT {
    struct Node {
        int A[3][3];
        Node() {memset(A, 0, sizeof(A)); }
        Node(int v) {
            memset(A, 0, sizeof(A));
            A[v][v] = 1;
        }
        friend Node operator+(const Node &x, const Node &y) {
            Node ret;
            rep(i, 0, 2) rep(j, 0, 2)
                ret.A[i][j] = max(x.A[i][j], y.A[i][j]);
            rep(i, 0, 2) rep(k, 0, 2) if(x.A[i][k] > 0)
                rep(m, 0, 2) if(k > m)
                    rep(j, 0, 2) if(y.A[m][j] > 0)
                        ret.A[i][j] = max(ret.A[i][j], x.A[i][k] + y.A[m][j]);
            return ret;
        }
    } tr[N << 2];

    void build(int x = 1, int l = 1, int r = n) {
        if(l == r) {
            tr[x] = Node(a[l]);
            return;
        }
        int mid = (l + r) >> 1;
        build(ls, l, mid);
        build(rs, mid + 1, r);
        tr[x] = tr[ls] + tr[rs];
    }

    void modify(int pos, int v, int x = 1, int l = 1, int r = n) {
        if(l == r) {
            tr[x] = Node(v);
            return;
        }
        int mid = (l + r) >> 1;
        if(pos <= mid) modify(pos, v, ls, l, mid);
        else modify(pos, v, rs, mid + 1, r);
        tr[x] = tr[ls] + tr[rs];
    }

    Node query(int L, int R, int x = 1, int l = 1, int r = n) {
        if(L <= l && r <= R) return tr[x];
        int mid = (l + r) >> 1;
        if(L <= mid && mid < R) return query(L, R, ls, l, mid) + query(L, R, rs, mid + 1, r);
        if(L <= mid) return query(L, R, ls, l, mid);
        if(mid < R)  return query(L, R, rs, mid + 1, r);
        assert(0);
        return Node{};
    }
}
#undef ls
#undef rs



void solve() {
    int q; cin >> n >> q;
    rep(i, 1, n) cin >> a[i];
    SGT::build();
    for(int op, x, y, z; q--; ) {
        cin >> op >> x >> y;
        if(op == 1) {
            a[x] = y;
            SGT::modify(x, y);
        }
        else {
            auto res = SGT::query(x, y);
            int mx = 0;
            rep(i, 0, 2) rep(j, 0, 2) mx = max(mx, res.A[i][j]);
            cout << mx - 1 << '\n';
        }
    }

}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}
/*
线段树维护区间最长下降子序列
答案最多为 2
*/