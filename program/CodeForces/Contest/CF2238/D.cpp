#include <bits/stdc++.h>
#define rep(i, a, b) for(int i = (a), stOwrh = (b); i <= stOwrh; i++)
#define per(i, a, b) for(int i = (a), stOwrh = (b); i >= stOwrh; i--)
using namespace std;
using LL = long long;
using VI = vector<int>;
template<int siz>
using AI = array<int, siz>;

const int MAXN = 1000000;
int spf[MAXN + 1];

void solve() {
    int n;
    cin >> n;
    int Omega = 0, omega = 0;
    while (n > 1) {
        int p = spf[n];
        omega++;
        while (n % p == 0) {
            n /= p;
            Omega++;
        }
    }
    cout << Omega + omega - 1 << "\n";
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    for (int i = 2; i <= MAXN; i++) {
        if (spf[i] == 0) {
            for (long long j = i; j <= MAXN; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }

    int T; cin >> T;
    while(T--) solve();
    return 0;
}