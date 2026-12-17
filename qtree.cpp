#include <bits/stdc++.h>
using namespace std;

void fastio(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
}

int dfs(int x, int parent, int actual_depth, vector<vector<tuple<int, int, int>>>& adj, vector<int>& p, vector<int>& depth, vector<int>& sz, vector<int>& heavy, vector<int>& edge_node, vector<int>& edge_w){
    p[x] = parent;
    depth[x] = actual_depth;
    sz[x] = 1;
    heavy[x] = -1;
    int max_sz = 0;

    for (auto [s, w, id] : adj[x]){
        if (s == parent) continue;
        edge_node[id] = s;
        edge_w[s] = w;
        int child_sz = dfs(s, x, actual_depth + 1, adj, p, depth, sz, heavy, edge_node, edge_w);
        sz[x] += child_sz;
        if (child_sz > max_sz){
            max_sz = child_sz;
            heavy[x] = s;
        }
    }
    return sz[x];
}

void decompose(int x, int h, int& cur_pos, vector<vector<tuple<int, int, int>>>& adj, vector<int>& p, vector<int>& heavy, vector<int>& head, vector<int>& pos, vector<int>& edge_w, vector<int>& val){
    head[x] = h;
    pos[x] = cur_pos++;
    val[pos[x]] = edge_w[x];

    if (heavy[x] != -1){
        decompose(heavy[x], h, cur_pos, adj, p, heavy, head, pos, edge_w, val);
    }
    for (auto [s, w, id] : adj[x]){
        if (s == p[x] || s == heavy[x]) continue;
        decompose(s, s, cur_pos, adj, p, heavy, head, pos, edge_w, val);
    }
}

int build(int x, int l, int r, vector<int>& val, vector<int>& seg){
    if (l == r){
        seg[x] = val[l];
        return seg[x];
    }
    int mid = (l + r) / 2;
    seg[x] = max(build(2*x, l, mid, val, seg), build(2*x + 1, mid + 1, r, val, seg));
    return seg[x];
}

void update(int x, int l, int r, int idx, int nuevo, vector<int>& seg){
    if (l == r){
        seg[x] = nuevo;
        return;
    }
    int mid = (l + r) / 2;
    if (idx <= mid) update(2*x, l, mid, idx, nuevo, seg);
    else update(2*x + 1, mid + 1, r, idx, nuevo, seg);
    seg[x] = max(seg[2*x], seg[2*x + 1]);
}

int query(int x, int l, int r, int ql, int qr, vector<int>& seg){
    if (r < ql || l > qr) return INT_MIN;
    if (ql <= l && r <= qr) return seg[x];
    int mid = (l + r) / 2;
    return max(query(2*x, l, mid, ql, qr, seg), query(2*x + 1, mid + 1, r, ql, qr, seg));
}

int main(){
    fastio();
    int t, n, a, b, c;
    cin >> t;

    while (t--){
        cin >> n;

        vector<vector<tuple<int, int, int>>> adj(n + 1);
        vector<int> p(n + 1), depth(n + 1), sz(n + 1), heavy(n + 1, -1);
        vector<int> head(n + 1), pos(n + 1), edge_node(n), edge_w(n + 1, 0);
        vector<int> val(n, 0), seg(4*n, INT_MIN);

        for (int i = 1; i < n; i++){
            cin >> a >> b >> c;
            adj[a].push_back({b, c, i});
            adj[b].push_back({a, c, i});
        }

        int cur_pos = 0;
        dfs(1, 0, 0, adj, p, depth, sz, heavy, edge_node, edge_w);
        decompose(1, 1, cur_pos, adj, p, heavy, head, pos, edge_w, val);
        build(1, 0, n-1, val, seg);

        string op;
        while (cin >> op && op != "DONE"){
            if (op == "CHANGE"){
                int i, ti;
                cin >> i >> ti;
                update(1, 0, n-1, pos[edge_node[i]], ti, seg);
            }
            else if (op == "QUERY"){
                int u, v;
                cin >> u >> v;
                if (u == v){
                    cout << 0 << "\n";
                    continue;
                }

                int res = INT_MIN;
                while (head[u] != head[v]){
                    if (depth[head[u]] < depth[head[v]]) swap(u, v);
                    res = max(res, query(1, 0, n-1, pos[head[u]], pos[u], seg));
                    u = p[head[u]];
                }

                if (depth[u] > depth[v]) swap(u, v);
                if (u != v){
                    res = max(res, query(1, 0, n-1, pos[u] + 1, pos[v], seg));
                }
                cout << res << "\n";
            }
        }
    }
}