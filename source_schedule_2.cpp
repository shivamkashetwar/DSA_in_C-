
class Solution {
public:

    bool iscycle(int scr, vector<bool>& vis,
                 vector<bool>& recpath,
                 vector<vector<int>>& edge) {

        vis[scr] = true;
        recpath[scr] = true;

        for(int i = 0; i < edge.size(); i++) {
            int v = edge[i][0];
            int u = edge[i][1];

            if(scr == u) {
                if(!vis[v]) {
                    if(iscycle(v, vis, recpath, edge)) {
                        return true;
                    }
                }
                else if(recpath[v]) {
                    return true;
                }
            }
        }

        recpath[scr] = false;
        return false;
    }

    void topo(int scr, vector<bool>& vis,
              stack<int>& s,
              vector<vector<int>>& edge) {

        vis[scr] = true;

        for(int i = 0; i < edge.size(); i++) {
            int v = edge[i][0];
            int u = edge[i][1];

            if(scr == u) {
                if(!vis[v]) {
                    topo(v, vis, s, edge);
                }
            }
        }

        s.push(scr);
    }

    vector<int> findOrder(int n, vector<vector<int>>& edge) {

        vector<bool> vis(n, false);
        vector<bool> recpath(n, false);
        vector<int> ans;

        // Step 1: Detect cycle
        for(int i = 0; i < n; i++) {
            if(!vis[i]) {
                if(iscycle(i, vis, recpath, edge)) {
                    return ans;
                }
            }
        }

        // Step 2: Topological sort
        stack<int> s;
        vis.assign(n, false);

        for(int i = 0; i < n; i++) {
            if(!vis[i]) {
                topo(i, vis, s, edge);
            }
        }

        // Step 3: Store answer
        while(!s.empty()) {
            ans.push_back(s.top());
            s.pop();
        }

        return ans;
    }
};
