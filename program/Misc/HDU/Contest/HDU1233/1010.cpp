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

constexpr int ML = 100;
constexpr int MB = ML + 1;
using BS = bitset<MB>;

struct LB {
    int n;
    vector<int> val;
    vector<BS> bs;
    LB(int nn = ML) : n(nn), val(nn + 1), bs(nn + 1) {
        for(auto &b : bs) b.reset();
    }
    void insert(BS v, int s) {
        int now = s;
        per(i, n, 1) {
            if(!v[i]) continue;
            if(bs[i].none()) {
                bs[i] = v;
                val[i] = now;
                return ;
            }
            v ^= bs[i];
            now ^= val[i];
        }
    }
    int query(bitset<MB> v) {
        int ans = 0;
        per(i, n, 1) {
            if(!v[i]) continue;
            if(bs[i].none()) return -1;  
            v ^= bs[i];
            ans ^= val[i];
        }
        if(v.any()) return -1;
        return ans;
    }
};

void solve() {
    int K; cin >> K;
    LB lb;
    rep(i, 1, K) {
        int C, S; cin >> C >> S;
        BS tmp;
        for(int i = 1, x; i <= C; i++) cin >> x, tmp.flip(x);
        lb.insert(tmp, S);
    }
    int Q; cin >> Q;
    rep(i, 1, Q) {
        int D; cin >> D;
        BS tmp;
        for(int i = 1, x; i <= D; i++) cin >> x, tmp.flip(x);
        cout << lb.query(tmp) << '\n';
    } 
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}