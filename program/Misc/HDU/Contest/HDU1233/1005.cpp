#include <bits/stdc++.h>
// #include <bits/extc++.h>
#define rep(i, a, b) for(int i = (a), stOwrh = (b); i <= stOwrh; i++)
#define per(i, a, b) for(int i = (a), stOwrh = (b); i >= stOwrh; i--)
using namespace std;
// using namespace __gnu_pbds;
using LL = long long;
using ULL = unsigned long long ;
using VI = vector<int>;
template<int siz>
using AI = array<int, siz>;

ULL gethash(string &s) {
    ULL ret = 0;
    for(auto c : s) ret = ret * 93 + c;
    return ret; 
}

void solve() {
    int n, k, m, q; cin >> n >> k >> m >> q;
    vector<int> ans;
    unordered_map<ULL, int> cnt, can, lst, cot, fir;
    /// 总共出现次数、是否能够被复读、最后一次消息出现的时间（用于计算连续复读）、连续出现了多少次、第一次是在哪里出现

    rep(i, 1, n) {
        string s; cin >> s;
        ULL ha = gethash(s);

        if(can[ha] && cnt[ha] < q && i - fir[ha] > m) ans.emplace_back(i);

        if(!fir[ha]) fir[ha] = i;
        if(lst[ha] == 0 || lst[ha] == i - 1) cot[ha]++;
        else cot[ha] = 1;
        lst[ha] = i;
        if(cot[ha] >= k) can[ha] = 1;

        cnt[ha]++;
        // cerr << s << " " << cnt[ha] << " " << can[ha] << " " << lst[ha] << " " << cot[ha] << " " << fir[ha] << '\n';
    }
    for(auto a : ans) cout << a << " ";
    if(ans.empty()) cout << "empty";
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}