#include <bits/stdc++.h>
using namespace std;

const int FAIL = 0;
const int IN = 1;      // 边指向当前节点（当前节点败）
const int OUT = 2;     // 边背离当前节点（当前节点胜）
const int ANY = 3;
const int FATHER = 0;
const int FORCE_IN = 1;
const int FORCE_OUT = 2;
const int FREE = 3;
const int ERROR = -1;

struct ChildInfo {
    int v, eid;
};

void solve() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<int,int>> edges(n);
        for (int i = 1; i < n; ++i) {
            cin >> edges[i].first >> edges[i].second;
        }
        if (n == 2) {
            cout << 2 << '\n' << edges[1].first << '\n';
            continue;
        }

        vector<vector<pair<int,int>>> adj(n + 1);
        for (int i = 1; i < n; ++i) {
            int u = edges[i].first, v = edges[i].second;
            adj[u].emplace_back(v, i);
            adj[v].emplace_back(u, i);
        }

        // 每条边的时间就是它的编号，找出每个节点的最大/次大时间边
        vector<int> e_max(n + 1), e_2nd(n + 1);
        for (int i = 1; i <= n; ++i) {
            int max1 = -1, max2 = -1;
            for (auto [nei, eid] : adj[i]) {
                if (eid > max1) {
                    max2 = max1; max1 = eid;
                } else if (eid > max2) {
                    max2 = eid;
                }
            }
            e_max[i] = max1;
            e_2nd[i] = max2;
        }

        // 选一个度 ≥ 2 的节点作根
        int root = 1;
        for (int i = 1; i <= n; ++i) {
            if (adj[i].size() >= 2) { root = i; break; }
        }

        // 建树，获得后序和先序
        vector<int> parent(n + 1, 0), parent_edge(n + 1, -1);
        vector<vector<ChildInfo>> children_info(n + 1);
        vector<int> postorder, preorder;
        stack<pair<int,int>> st;
        st.push({root, 0});
        parent[root] = -1;
        while (!st.empty()) {
            auto [u, state] = st.top(); st.pop();
            if (state == 0) {
                st.push({u, 1});
                for (auto [v, eid] : adj[u]) {
                    if (v == parent[u]) continue;
                    parent[v] = u;
                    parent_edge[v] = eid;
                    children_info[u].push_back({v, eid});
                    st.push({v, 0});
                }
            } else {
                postorder.push_back(u);
            }
        }
        stack<int> stk;
        stk.push(root);
        while (!stk.empty()) {
            int u = stk.top(); stk.pop();
            preorder.push_back(u);
            for (int i = (int)children_info[u].size() - 1; i >= 0; --i)
                stk.push(children_info[u][i].v);
        }

        // ---------- 模式1：尝试 mex = 1 ----------
        vector<int> dp(n + 1);
        bool mode1_ok = true;
        for (int u : postorder) {
            if (adj[u].size() == 1 && u != root) { // 叶子
                dp[u] = IN; // 叶子必须败
                continue;
            }
            bool is_root = (u == root);
            int emax = e_max[u], e2nd = e_2nd[u];

            bool child_fail = false;
            for (auto &ch : children_info[u])
                if (dp[ch.v] == FAIL) { child_fail = true; break; }
            if (child_fail) { dp[u] = FAIL; mode1_ok = false; break; }

            auto get_info = [&](int eid) -> pair<int,int> {
                if (!is_root && eid == parent_edge[u]) return {FATHER, 0};
                for (auto &ch : children_info[u]) {
                    if (ch.eid == eid) {
                        int st = dp[ch.v];
                        if (st == IN) return {FORCE_OUT, OUT};
                        if (st == OUT) return {FORCE_IN, IN};
                        if (st == ANY) return {FREE, 0};
                    }
                }
                return {ERROR, 0};
            };
            auto [T_max, f_max] = get_info(emax);
            if (T_max == ERROR) { dp[u] = FAIL; mode1_ok = false; break; }
            auto [T_2nd, f_2nd] = get_info(e2nd);
            if (T_2nd == ERROR) { dp[u] = FAIL; mode1_ok = false; break; }

            if (is_root) {
                bool max_out = (T_max == FORCE_OUT);
                bool second_in = (T_2nd == FORCE_IN);
                dp[u] = (max_out && second_in) ? FAIL : ANY;
            } else {
                auto check = [&](int d_f) {
                    bool max_out = (T_max == FORCE_OUT) || (T_max == FATHER && d_f == OUT);
                    bool second_in = (T_2nd == FORCE_IN) || (T_2nd == FATHER && d_f == IN);
                    return !(max_out && second_in);
                };
                bool c_in = check(IN), c_out = check(OUT);
                if (!c_in && !c_out) dp[u] = FAIL;
                else if (c_in && !c_out) dp[u] = IN;
                else if (!c_in && c_out) dp[u] = OUT;
                else dp[u] = ANY;
            }
        }
        if (dp[root] == FAIL) mode1_ok = false;

        if (mode1_ok) {
            cout << 1 << '\n';
            vector<int> ans_edge(n, 0), father_dir(n + 1, 0);
            for (int u : preorder) {
                int emax = e_max[u], e2nd = e_2nd[u];
                for (auto &ch : children_info[u]) {
                    int v = ch.v, eid = ch.eid;
                    int st = dp[v];
                    int forced = (st == IN) ? OUT : (st == OUT) ? IN : ANY;
                    int dir = forced;
                    if (forced == ANY) {
                        if (eid == emax) dir = IN;
                        else if (eid == e2nd) dir = OUT;
                        else dir = IN;
                    }
                    ans_edge[eid] = (dir == OUT) ? u : v;
                    father_dir[v] = (dir == OUT) ? IN : OUT;
                }
            }
            for (int i = 1; i < n; ++i) cout << ans_edge[i] << " \n"[i == n - 1];
        } else {
            // ---------- 模式2：mex = 2 ----------
            dp.assign(n + 1, 0);
            bool mode2_ok = true;
            for (int u : postorder) {
                if (adj[u].size() == 1 && u != root) { dp[u] = ANY; continue; }
                bool is_root = (u == root);
                int emax = e_max[u], e2nd = e_2nd[u];
                bool child_fail = false;
                for (auto &ch : children_info[u])
                    if (dp[ch.v] == FAIL) { child_fail = true; break; }
                if (child_fail) { dp[u] = FAIL; mode2_ok = false; break; }

                auto get_info = [&](int eid) -> pair<int,int> {
                    if (!is_root && eid == parent_edge[u]) return {FATHER, 0};
                    for (auto &ch : children_info[u]) {
                        if (ch.eid == eid) {
                            int st = dp[ch.v];
                            if (st == IN) return {FORCE_OUT, OUT};
                            if (st == OUT) return {FORCE_IN, IN};
                            if (st == ANY) return {FREE, 0};
                        }
                    }
                    return {ERROR, 0};
                };
                auto [T_max, f_max] = get_info(emax);
                if (T_max == ERROR) { dp[u] = FAIL; mode2_ok = false; break; }
                auto [T_2nd, f_2nd] = get_info(e2nd);
                if (T_2nd == ERROR) { dp[u] = FAIL; mode2_ok = false; break; }

                if (is_root) {
                    bool max_out = (T_max == FORCE_OUT), second_out = (T_2nd == FORCE_OUT);
                    dp[u] = (max_out && second_out) ? FAIL : ANY;
                } else {
                    auto check = [&](int d_f) {
                        bool max_out = (T_max == FORCE_OUT) || (T_max == FATHER && d_f == OUT);
                        bool second_out = (T_2nd == FORCE_OUT) || (T_2nd == FATHER && d_f == OUT);
                        return !(max_out && second_out);
                    };
                    bool c_in = check(IN), c_out = check(OUT);
                    if (!c_in && !c_out) dp[u] = FAIL;
                    else if (c_in && !c_out) dp[u] = IN;
                    else if (!c_in && c_out) dp[u] = OUT;
                    else dp[u] = ANY;
                }
            }
            if (dp[root] == FAIL) mode2_ok = false;
            // 根据分析模式2必然有解，为安全保留 fallback
            if (mode2_ok) {
                cout << 2 << '\n';
                vector<int> ans_edge(n, 0), father_dir(n + 1, 0);
                for (int u : preorder) {
                    for (auto &ch : children_info[u]) {
                        int v = ch.v, eid = ch.eid;
                        int st = dp[v];
                        int forced = (st == IN) ? OUT : (st == OUT) ? IN : ANY;
                        int dir = (forced != ANY) ? forced : IN;
                        ans_edge[eid] = (dir == OUT) ? u : v;
                        father_dir[v] = (dir == OUT) ? IN : OUT;
                    }
                }
                for (int i = 1; i < n; ++i) cout << ans_edge[i] << " \n"[i == n - 1];
            } else {
                // 理论上不会执行到此
                cout << 3 << '\n';
                for (int i = 1; i < n; ++i) cout << edges[i].first << " \n"[i == n - 1];
            }
        }
    }
}

int main() {
    solve();
    return 0;
}