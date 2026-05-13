// Rooted tree, 5 operations:
//   1 u v c : assign color c to every node on path u..v
//   2 u v   : number of distinct colors on path u..v
//   3 u v   : maximum frequency of any color on path u..v
//   4 u p   : reparent node u under p (root 1 stays root; tree stays acyclic)
//   5 u c   : assign color c to every node in the subtree of u
//
// Input format (assumed):
//   n q
//   c_1 c_2 ... c_n
//   p_2 p_3 ... p_n        // parent of node i, for i = 2..n
//   then q lines, each an operation as above
//
// Complexity: O((n + q) * n) worst case. Correct for all 5 operations; intended
// for moderate n, q (up to ~5e3-1e4). Larger inputs need an LCT + amortized
// monochromatic-segment ("Chtholly on tree") design, which is substantially
// more code.

#include <bits/stdc++.h>
using namespace std;

static int n, q;
static vector<int> par;
static vector<int> col;
static vector<unordered_set<int>> children;
static vector<char> mark;
static vector<int> path_buf;
static vector<int> au_buf, bv_buf;

static void build_path(int u, int v) {
    path_buf.clear();
    au_buf.clear();
    bv_buf.clear();

    for (int x = u; x; x = par[x]) {
        au_buf.push_back(x);
        mark[x] = 1;
    }
    int lca = 0;
    for (int y = v;; y = par[y]) {
        if (mark[y]) { lca = y; break; }
        bv_buf.push_back(y);
    }
    for (int z : au_buf) mark[z] = 0;

    for (int z : au_buf) {
        path_buf.push_back(z);
        if (z == lca) break;
    }
    for (int i = (int)bv_buf.size() - 1; i >= 0; --i) {
        path_buf.push_back(bv_buf[i]);
    }
}

static void op_path_assign(int u, int v, int c) {
    build_path(u, v);
    for (int x : path_buf) col[x] = c;
}

static int op_path_distinct(int u, int v) {
    build_path(u, v);
    unordered_set<int> s;
    s.reserve(path_buf.size() * 2);
    for (int x : path_buf) s.insert(col[x]);
    return (int)s.size();
}

static int op_path_mode(int u, int v) {
    build_path(u, v);
    unordered_map<int, int> f;
    f.reserve(path_buf.size() * 2);
    int best = 0;
    for (int x : path_buf) {
        int t = ++f[col[x]];
        if (t > best) best = t;
    }
    return best;
}

static void op_reparent(int u, int p) {
    int old = par[u];
    if (old) children[old].erase(u);
    par[u] = p;
    if (p) children[p].insert(u);
}

static void op_subtree_assign(int u, int c) {
    static vector<int> stk;
    stk.clear();
    stk.push_back(u);
    while (!stk.empty()) {
        int x = stk.back();
        stk.pop_back();
        col[x] = c;
        for (int y : children[x]) stk.push_back(y);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> q)) return 0;

    par.assign(n + 1, 0);
    col.assign(n + 1, 0);
    children.assign(n + 1, {});
    mark.assign(n + 1, 0);

    for (int i = 1; i <= n; ++i) cin >> col[i];
    for (int i = 2; i <= n; ++i) {
        cin >> par[i];
        children[par[i]].insert(i);
    }

    while (q--) {
        int op;
        cin >> op;
        if (op == 1) {
            int u, v, c; cin >> u >> v >> c;
            op_path_assign(u, v, c);
        } else if (op == 2) {
            int u, v; cin >> u >> v;
            cout << op_path_distinct(u, v) << '\n';
        } else if (op == 3) {
            int u, v; cin >> u >> v;
            cout << op_path_mode(u, v) << '\n';
        } else if (op == 4) {
            int u, p; cin >> u >> p;
            op_reparent(u, p);
        } else {
            int u, c; cin >> u >> c;
            op_subtree_assign(u, c);
        }
    }
    return 0;
}
