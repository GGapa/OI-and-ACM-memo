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

void solve() {
    string s; cin >> s;
    int n = s.size();
    string pre = ""; s = " " + s;
    string now = "";
    int cnt = 0;

    rep(i, 1, n) {
        now += s[i];
        if(now.length() > pre.length() || (now.length() == pre.length() && now > pre)) {
            cnt++; pre = now;
            cout << pre << '\n';
            now = "";
        }
    }
    cout << cnt << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}