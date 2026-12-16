
#include<iostream>
#include<vector>
#include<list>
using namespace std;

class graph {
    int v;
    list<int>* l;

public:
    graph(int v) {
        this->v = v;
        l = new list<int>[v];
    }

    void addedge(int u, int v) {
        l[u].push_back(v);
    }

    bool cycledirdfs(int curr, vector<bool>& vis,
                     vector<bool>& recpath) {

        vis[curr] = true;
        recpath[curr] = true;

        for (int v : l[curr]) {

            if (!vis[v]) {
                if (cycledirdfs(v, vis, recpath)) {
                    return true;
                }
            }
            else if (recpath[v]) {
                return true;
            }
        }

        recpath[curr] = false;
        return false;
    }

    bool iscycle() {
        vector<bool> vis(v, false);
        vector<bool> recpath(v, false);

        for (int i = 0; i < v; i++) {
            if (!vis[i]) {
                if (cycledirdfs(i, vis, recpath)) {
                    return true;
                }
            }
        }

        return false;
    }
};

int main() {
    graph g(4);

    g.addedge(1, 0);
    g.addedge(0, 2);
    g.addedge(2, 3);
    g.addedge(3, 0);

    cout << g.iscycle() << endl;

    return 0;
}
