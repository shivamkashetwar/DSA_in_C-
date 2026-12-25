class Solution {
public:
    int timer;
    vector<int> dt, low;

    void dfs(int u, int parent, vector<bool>& vis,
             vector<vector<int>>& adj,
             vector<vector<int>>& bridges) {

        vis[u] = true;
        dt[u] = low[u] = ++timer;

        for (int v : adj[u]) {
            if (!vis[v]) {
                dfs(v, u, vis, adj, bridges);

                low[u] = min(low[u], low[v]);

                if (low[v] > dt[u]) {
                    bridges.push_back({u, v});
                }
            }
            else if (v != parent) {
                low[u] = min(low[u], dt[v]);
            }
        }
    }

    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& connections) {

        vector<vector<int>> adj(n);
        vector<bool> vis(n, false);
        vector<vector<int>> bridges;

        for (auto& edge : connections) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        timer = 0;
        dt.assign(n, 0);
        low.assign(n, 0);

        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs(i, -1, vis, adj, bridges);
            }
        }

        return bridges;
    }
};