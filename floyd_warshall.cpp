#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Graph {
public:
    vector<vector<pair<int, int>>> adj;
    int v;

    Graph(int v) {
        this->v = v;
        adj.resize(v);
    }

    void addedge(int u, int v, int wt) {
        adj[u].push_back({v, wt});
    }

    void floydwarshall() {
        const int INF = 1e9;

        vector<vector<int>> dist(v, vector<int>(v, INF));

        for (int i = 0; i < v; i++) {
            dist[i][i] = 0;
        }

        for (int u = 0; u < v; u++) {
            for (auto edge : adj[u]) {
                int v = edge.first;
                int wt = edge.second;

                dist[u][v] = min(dist[u][v], wt);
            }
        }

        for (int k = 0; k < v; k++) {
            for (int i = 0; i < v; i++) {
                for (int j = 0; j < v; j++) {
                    if (dist[i][k] != INF && dist[k][j] != INF) {
                        dist[i][j] = min(dist[i][j],
                                         dist[i][k] + dist[k][j]);
                    }
                }
            }
        }

        for (int i = 0; i < v; i++) {
            for (int j = 0; j < v; j++) {
                if (dist[i][j] == INF) {
                    cout << "INF ";
                } else {
                    cout << dist[i][j] << " ";
                }
            }
            cout << endl;
        }
    }
};

int main() {
    Graph graph(4);

    graph.addedge(0, 1, 4);
    graph.addedge(0, 2, 1);
    graph.addedge(1, 2, 2);
    graph.addedge(1, 3, 8);
    graph.addedge(2, 3, 3);

    graph.floydwarshall();

    return 0;
}