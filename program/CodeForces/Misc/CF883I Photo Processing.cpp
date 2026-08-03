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

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, k; cin >> n >> k;
    vector<int> A(n + 1); 
    rep(i, 1, n) cin >> A[i];
    sort(A.begin() + 1, A.end());

    auto work = [&](int mx) {
        // cout <<  mx << '\n';
        vector<bool> F(n + 1);
        vector<int> sum(n + 1);

        F[0] = 1, sum[0] = 1;

        int l = 1, r; 
        rep(i, 1, n) {
            while(A[i] - A[l] > mx) l++;
            r = i - k + 1;

            sum[i] = sum[i - 1];
            if(l > r) F[i] = 0;
            else if(l - 2 < 0) F[i] = 1;
            else if(sum[r - 1] - sum[l - 2]) F[i] = 1;
            else F[i] = 0;

            sum[i] += F[i];
            // cout << l << " " << r << '\n';
        }

        
        // rep(i, 1, n) cout << F[i] << " \n"[i == n];
        // cout << F[n] << '\n';
        // return (F[n] == 1 ? true : false);
        return F[n];
    };

    int l = 0, r = A[n] - A[1];
    while(l < r) {
        int mid = l + r >> 1;
        // cout << work(mid) << '\n';
        if(work(mid)) r = mid;
        else l = mid + 1;
    }

    cout << r << '\n';

    return 0;
}
/*
5 2
40 50 110 120 130
*/