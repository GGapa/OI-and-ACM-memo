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
    int n; cin >> n;
    queue<int> a, b, c, d; 
    for(int i = 1, x; i <= n; i++) {
        cin >> x;
        if(x % 2 == 0 && x % 3 == 0) a.push(x);
        else if(x % 2 == 0) b.push(x);
        else if(x % 3 == 0) c.push(x);
        else d.push(x);
    }
    while(!a.empty()) cout << a.front() << " ", a.pop();
    // while(!c.empty() && !b.empty()) {
    //     cout << b.front() << " " << c.front() << " ";
    //     c.pop(); b.pop();
    // }    
    while(!b.empty()) cout << b.front() << " ", b.pop();
    while(!d.empty()) cout << d.front() << " ", d.pop();
    while(!c.empty()) cout << c.front() << " ", c.pop();
    cout << '\n';

}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}