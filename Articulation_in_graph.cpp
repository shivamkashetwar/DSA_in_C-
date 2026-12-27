#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
using namespace std;

class Graph {
public:
    vector<vector<int>> adj;
    int v, timer;
    vector<int> dt, low;

    Graph(int v) {
        this->v = v;
        adj.resize(v);
    }

    void addedge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int parU, set<int>& cp) {
        dt[u] = low[u] = ++timer;
        int child = 0;

        for (int v : adj[u]) {
            if (dt[v] == -1) {
                child++;
                dfs(v, u, cp);

                low[u] = min(low[u], low[v]);

                if (parU != -1 && low[v] >= dt[u]) {
                    cp.insert(u);
                }
            }
            else if (v != parU) {
                low[u] = min(low[u], dt[v]);
            }
        }

        if (parU == -1 && child > 1) {
            cp.insert(u);
        }
    }

    int criticalpoint() {
        timer = 0;
        dt.assign(v, -1);
        low.resize(v);

        set<int> criticalpoints;

        for (int i = 0; i < v; i++) {
            if (dt[i] == -1) {
                dfs(i, -1, criticalpoints);
            }
        }

        return criticalpoints.size();
    }
};

int main() {
    Graph graph(6);

    graph.addedge(1, 0);
    graph.addedge(1, 2);
    graph.addedge(4, 3);
    graph.addedge(4, 5);
    graph.addedge(4, 1);

    cout << graph.criticalpoint() << endl;

    return 0;
}