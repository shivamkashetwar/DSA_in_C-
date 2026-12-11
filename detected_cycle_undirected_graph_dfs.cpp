
#include <iostream>
#include <vector>
#include <list>
using namespace std;

class graph {
    int v;
    list<int>* l;

public:
    graph(int v) {
        this->v = v;
        l = new list<int>[v];
    }

    void addedge(int v, int u) {
        l[u].push_back(v);
        l[v].push_back(u);
    }

    bool iscycleundirdfs(int src, int par, vector<bool>& vis) {
        vis[src] = true;

        list<int>& neighbors = l[src];

        for (int v : neighbors) {

            if (!vis[v]) {
                if (iscycleundirdfs(v, src, vis)) {
                    return true;
                }
            }
            else if (v != par) {
                return true;
            }
        }

        return false;
    }

    bool iscycle() {
        vector<bool> vis(v, false);

        for (int i = 0; i < v; i++) {
            if (!vis[i]) {
                if (iscycleundirdfs(i, -1, vis)) {
                    return true;
                }
            }
        }

        return false;
    }

    ~graph() {
        delete[] l;
    }
};

int main() {
    graph g(5);

    g.addedge(0, 1);
    g.addedge(0, 2);
    g.addedge(0, 3);
    g.addedge(1, 2);
    g.addedge(3, 4);

    cout << g.iscycle() << endl;

    return 0;
}
