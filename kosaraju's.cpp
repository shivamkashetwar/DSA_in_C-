#include <iostream>
#include <vector>
#include <stack>
using namespace std;

class Graph {
public:
    vector<vector<int>> adj;
    int v;

    Graph(int v) {
        this->v = v;
        adj.resize(v);
    }

    void addedge(int u, int v) {
        adj[u].push_back(v);
    }

    void toposort(int curr, vector<int>& vis, stack<int>& s) {
        vis[curr] = true;

        for (int next : adj[curr]) {
            if (!vis[next]) {
                toposort(next, vis, s);
            }
        }

        s.push(curr);
    }

    void dfs(int curr, vector<int>& vis,
             vector<vector<int>>& transpose) {
        vis[curr] = true;
        cout << curr << " ";

        for (int next : transpose[curr]) {
            if (!vis[next]) {
                dfs(next, vis, transpose);
            }
        }
    }

    void kosaraju() {
        stack<int> s;
        vector<int> vis(v, false);

        for (int i = 0; i < v; i++) {
            if (!vis[i]) {
                toposort(i, vis, s);
            }
        }

        vector<vector<int>> transpose(v);

        for (int u = 0; u < v; u++) {
            vis[u] = false;

            for (int next : adj[u]) {
                transpose[next].push_back(u);
            }
        }

        while (!s.empty()) {
            int curr = s.top();
            s.pop();

            if (!vis[curr]) {
                dfs(curr, vis, transpose);
                cout << endl;
            }
        }
    }
};

int main() {
    Graph graph(5);

    graph.addedge(0, 2);
    graph.addedge(0, 3);
    graph.addedge(1, 0);
    graph.addedge(2, 1);
    graph.addedge(3, 4);

    graph.kosaraju();

    return 0;
}