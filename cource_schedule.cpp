class Solution {
public:
    bool iscycle(int scr, vector<bool>& vis,
                 vector<bool>& recpath,
                 vector<vector<int>>& edge) {

        vis[scr] = true;
        recpath[scr] = true;

        for (int i = 0; i < edge.size(); i++) {
            int v = edge[i][0];
            int u = edge[i][1];

            if (u == scr) {
                if (!vis[v]) {
                    if (iscycle(v, vis, recpath, edge)) {
                        return true;
                    }
                }
            }

            else if (recpath[v]) {
                return true;
            }
        }

        recpath[scr] = false;
        return false;
    }

    bool canFinish(int n, vector<vector<int>>& edge) {
        vector<bool> vis(n, false);
        vector<bool> recpath(n, false);

        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                if (iscycle(i, vis, recpath, edge)) {
                    return false;
                }
            }
        }

        return true;
    }
};