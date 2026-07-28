#include <iostream>
#include <vector>

using namespace std;

using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 1), pre(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];
    }

    auto get = [&](int l, int r) {
        return pre[r] - pre[l - 1];
    };


    int mid = n / 2 + 1;

    for (int l = mid - 1, r = mid + 1; l >= 1 && r <= n; l--, r++) {
        i64 L = get(1, l);
        i64 R = get(r, n);

        if (L > R) {
            cout << "YES\n";
            return;
        } else if (L < R) {
            cout << "NO\n";
            return;
        }
    }

    if (n & 1) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;

    while (t --) {
        solve();
    }
}