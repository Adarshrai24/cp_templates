class DSU {
    vector<int> parent, sizes;
    
public:
    DSU(int n) {
        parent = vector<int>(n);
        sizes = vector<int>(n, 1);
        for (int i = 0; i < n; i++) parent[i] = i;
    } 

    int find(int node) {
        return parent[node] == node ? node : (parent[node] = find(parent[node]));
    }

    bool unite(int u, int v) {
        int u_root = find(u);
        int v_root = find(v);
        if (u_root == v_root) return false;
        if (sizes[u_root] < sizes[v_root]) swap(u_root, v_root);
        sizes[u_root] += sizes[v_root];
        parent[v_root] = u_root;
        return true;
    }

    bool connected(int u, int v) {
        return find(u) == find(v);
    }
};
