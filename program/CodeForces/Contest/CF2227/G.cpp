// 为什么这么离谱的代码能过啊（恼
#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<long long> e = {0}, o;
    long long p = 0, ans = 0;
    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        (i & 1 ? e : o).push_back(p += (i & 1 ? -a : a));
    }
    sort(e.begin(), e.end());
    for (long long x : o) {
        ans += lower_bound(e.begin(), e.end(), x) - e.begin();
    }
    cout << ans << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int t;
    cin >> t;
    while (t--) solve();
}
