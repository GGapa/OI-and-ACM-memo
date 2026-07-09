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
    int n, m; cin >> n >> m;
    vector<AI<2>> A(n + 1);
    rep(i, 1, n) cin >> A[i][0] >> A[i][1];
    sort(A.begin() + 1, A.end(), [&](AI<2> x, AI<2> y) {
        return  (x[1] == y[1] ? x[0] > y[0] : x[1] > y[1]);
    });
    vector<LL> cnt(n + 1);
    priority_queue<int, VI, greater<int>> q;
    LL sum = 0, ans = 0;
    for(int i = n, j = 1; i >= 0; i--) {
        while(j <= n && A[j][1] >= i) sum += A[j][0], q.push(A[j][0]), j++;
        while(q.size() > i + 1) sum -= q.top(), q.pop();
        if(q.size() == i + 1) cnt[i] = sum - q.top();
        else cnt[i] = sum;
        ans = max(ans, sum);
    } 
    rep(i, 1, n) cnt[i] = max(cnt[i - 1], cnt[i]);
    for(int i = 1, x, y; i <= m; i++) {
        cin >> x >> y;
        cout << max(ans, cnt[y] + x) << ' ';
    }
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}