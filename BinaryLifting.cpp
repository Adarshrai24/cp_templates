class BinaryLifting {
    vector<vector<int>> up;
    vector<int> depth;
    int LOG;
public:
    BinaryLifting(int n, vector<int>& parent) {
        LOG = 0;
        while ((1 << LOG) <= n) {
            LOG++;
        }
        up = vector<vector<int>>(n, vector<int>(LOG));
        depth = vector<int>(n);
        vector<vector<int>> adj(n);
        for (int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }
        auto dfs = [&] (auto&& self, int u) -> void {
            for (auto v : adj[u]) {
                depth[v] = depth[u] + 1;
                self(self, v);
            }
        };
        dfs(dfs, 0);
        parent[0] = 0;
        for (int i = 0; i < n; i++) {
            up[i][0] = parent[i];
        }
        for (int j = 1; j < LOG; j++) {
            for (int i = 0; i < n; i++) {
                up[i][j] = up[up[i][j-1]][j-1];
            }
        }
    }
    
    int getKthAncestor(int node, int k) {
        if (depth[node] < k) {
            return -1;
        }
        for (int i = 0; i < LOG; i++) {
            if (k & (1 << i)) {
                node = up[node][i];
            }
        }
        return node;
    }

    int LCA(int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        int k = depth[u] - depth[v];
        u = getKthAncestor(u, k);
        if (u == v) {
            return u;
        }
        for (int i = LOG-1; i >= 0; i--) {
            if (up[u][i] != up[v][i]) {
                u = up[u][i];
                v = up[v][i];
            }
        }
        return up[u][0];
    }
};
