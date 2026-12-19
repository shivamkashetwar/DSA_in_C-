
#include<iostream>
#include<vector>
#include<queue>
using namespace std;

class edge {
    public:
    int v;
    int wt;

    edge(int v, int wt) {
        this->v = v;
        this->wt = wt;
    }
};

int primMST(int src, const vector<vector<edge>>& g, int v) {

    vector<bool> inmst(v, false);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    int mstcost = 0;

    pq.push({0, src});

    while (pq.size() > 0) {

        int wt = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        if (!inmst[u]) {

            inmst[u] = true;
            mstcost += wt;

            for (edge e : g[u]) {

                if (!inmst[e.v]) {
                    pq.push({e.wt, e.v});
                }
            }
        }
    }

    return mstcost;
}

int main() {

    int v = 4;

    vector<vector<edge>> g(v);

    g[0].push_back(edge(1, 10));
    g[1].push_back(edge(0, 10));

    g[0].push_back(edge(3, 30));
    g[3].push_back(edge(0, 30));

    g[0].push_back(edge(2, 15));
    g[2].push_back(edge(0, 15));

    g[1].push_back(edge(3, 40));
    g[3].push_back(edge(1, 40));

    g[2].push_back(edge(3, 50));
    g[3].push_back(edge(2, 50));

    cout << "Minimum Spanning Tree Cost: "
         << primMST(0, g, v);

    return 0;
}
