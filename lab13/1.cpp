#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

const int INF = INT_MAX;

int primMST(int V, vector<vector<int>>& graph) {
    vector<int> minEdge(V, INF);
    vector<bool> inMST(V, false);
    int totalWeight = 0;
    minEdge[0] = 0;
    for (int i = 0; i < V; i++) {
        int u = -1;
        for (int j = 0; j < V; j++) {
            if (!inMST[j] && (u == -1 || minEdge[j] < minEdge[u])) u = j;
        }
        if (minEdge[u] == INF) return -1;
        inMST[u] = true;
        totalWeight += minEdge[u];
        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < minEdge[v]) minEdge[v] = graph[u][v];
        }
    }
    return totalWeight;
}

struct Edge {
    int u, v, weight;
    Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
    bool operator<(const Edge& other) const { return weight < other.weight; }
};

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int x, int y) {
        int rootX = find(x), rootY = find(y);
        if (rootX == rootY) return false;
        if (rank[rootX] < rank[rootY]) parent[rootX] = rootY;
        else if (rank[rootX] > rank[rootY]) parent[rootY] = rootX;
        else { parent[rootY] = rootX; rank[rootX]++; }
        return true;
    }
};

int kruskalMST(int V, vector<Edge>& edges, vector<Edge>& mstEdges, bool skipEdge = false, int skipU = -1, int skipV = -1) {
    sort(edges.begin(), edges.end());
    DSU dsu(V);
    int totalWeight = 0;
    mstEdges.clear();
    for (const Edge& e : edges) {
        if (skipEdge && e.u == skipU && e.v == skipV) continue;
        if (dsu.unite(e.u, e.v)) {
            totalWeight += e.weight;
            mstEdges.push_back(e);
            if ((int)mstEdges.size() == V - 1) break;
        }
    }
    if ((int)mstEdges.size() != V - 1) return -1;
    return totalWeight;
}

int main() {
	setlocale(LC_ALL, "ru");
	
    int V = 6;
    vector<Edge> edges = {
        {0, 1, 4}, {0, 2, 3}, {1, 2, 2}, {1, 3, 2},
        {2, 4, 3}, {3, 4, 5}, {4, 5, 5}
    };

    vector<vector<int>> graph(V, vector<int>(V, 0));
    for (auto& e : edges) {
        graph[e.u][e.v] = e.weight;
        graph[e.v][e.u] = e.weight;
    }

    cout << "Прим: " << primMST(V, graph) << endl;

    vector<Edge> mstEdges;
    int min1 = kruskalMST(V, edges, mstEdges);
    cout << "Краскал 1-й MST: " << min1 << endl;

    int secondMin = INF;
    for (const Edge& e : mstEdges) {
        vector<Edge> tempEdges;
        int w = kruskalMST(V, edges, tempEdges, true, e.u, e.v);
        if (w != -1 && w < secondMin) secondMin = w;
    }
    cout << "Краскал 2-й MST: " << secondMin << endl;

    cout << "Дороги для строительства:" << endl;
    for (const Edge& e : mstEdges) {
        cout << e.u << " - " << e.v << " (" << e.weight << ")" << endl;
    }

    DSU dsu(V);
    for (auto& e : edges) dsu.unite(e.u, e.v);
    vector<vector<int>> components;
    vector<bool> used(V, false);
    
    for (int i = 0; i < V; i++) {
        if (!used[i]) {
            int root = dsu.find(i);
            vector<int> comp;
            for (int j = 0; j < V; j++) {
                if (dsu.find(j) == root) {
                    comp.push_back(j);
                    used[j] = true;
                }
            }
            components.push_back(comp);
        }
    }

    if (components.size() > 1) {
        cout << "Граф не связный. Компоненты:" << endl;
        for (auto& comp : components) {
            for (int v : comp) cout << v << " ";
            cout << endl;
        }
    } else {
        cout << "Граф связный." << endl;
    }

    return 0;
}