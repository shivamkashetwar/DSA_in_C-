
#include <iostream>
#include <vector>
using namespace std;

class DSU {
public:
    int n;

    vector<int> par, rank;

    // Constructor
    DSU(int n) {
        this->n = n;

        for (int i = 0; i < n; i++) {
            par.push_back(i);
            rank.push_back(0);
        }
    }

    // Find with path compression
    int find(int x) {
        if (par[x] == x) {
            return x;
        }

        return par[x] = find(par[x]);
    }

    // Union by rank
    void unionrank(int a, int b) {
        int parA = find(a);
        int parB = find(b);

        if (parA == parB) return;

        if (rank[parA] == rank[parB]) {
            par[parB] = parA;
            rank[parA]++;
        }
        else if (rank[parA] > rank[parB]) {
            par[parB] = parA;
        }
        else {
            par[parA] = parB;
        }
    }

    // Display parent and rank arrays
    void info() {
        for (int i = 0; i < n; i++) {
            cout << par[i] << " ";
        }
        cout << endl;

        for (int i = 0; i < n; i++) {
            cout << rank[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    DSU dsu(6);

    dsu.unionrank(0, 2);
    cout << dsu.find(2) << endl;

    dsu.unionrank(1, 3);
    dsu.unionrank(2, 5);
    dsu.unionrank(0, 3);

    cout << dsu.find(2) << endl;

    dsu.unionrank(0, 4);

    dsu.info();

    return 0;
}
