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

void solve() {
    int n;  cin >> n;
    string s; cin >> s; s = " " + s;
    int c0, c1; c0 = c1 = 0;
    int cnt = 0;
    rep(i, 1, n) {
        if(s[i] == '0') cnt += c1;
        else c1 += 1;
    }  
    c0 = c1 - n;
    if(cnt % 2) return cout << "Alice\n", void();
    int ans = 0; c1 = 0;
    rep(i, 1, n) {
        if(s[i] == '1') {
            c1++;
            ans |= (c0 % 2);
        }
        else {
            c0--;
            ans |= (c1 % 2);
        }
    }
    cout << (ans ? "Alice" : "Bob") << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}