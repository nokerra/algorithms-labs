#include <iostream>
#include <vector>
#include <stack>
#include <queue>

using namespace std;

int main() {
    setlocale(LC_ALL, "ru");
    
    int V = 7;
    vector<vector<int>> adj(V);
    
    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
    };
    
    addEdge(0, 1); addEdge(1, 2); addEdge(2, 3);
    addEdge(0, 5); addEdge(5, 4); addEdge(4, 6);
    addEdge(2, 2); // петля
    
    cout << "Список смежности:" << endl;
    for (int i = 0; i < V; i++) {
        cout << i << ": ";
        for (int u : adj[i]) cout << u << " ";
        cout << endl;
    }

    // Часть 2
    cout << "Часть 2" << endl;
    int start = 0;
    vector<bool> visited(V, false);
    stack<int> st;
    st.push(start);
    visited[start] = true;
    cout << "DFS итеративный: ";
    while (!st.empty()) {
        int v = st.top(); st.pop();
        cout << v << " ";
        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = true;
                st.push(u);
            }
        }
    }
    cout << endl;

    fill(visited.begin(), visited.end(), false);
    queue<int> q;
    q.push(start);
    visited[start] = true;
    cout << "BFS: ";
    while (!q.empty()) {
        int v = q.front(); q.pop();
        cout << v << " ";
        for (int u : adj[v]) {
            if (!visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
    cout << endl;

    // Часть 3
    cout << "Часть 3" << endl;
    int targetDist = 2;
    vector<int> dist(V, -1);
    dist[start] = 0;
    q.push(start);
    

    while (!q.empty()) q.pop();
    
    q.push(start);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : adj[v]) {
            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
            }
        }
    }
    
    cout << "Вершины на расстоянии " << targetDist << " от " << start << ": ";
    for (int i = 0; i < V; i++) {
        if (dist[i] == targetDist) cout << i << " ";
    }
    cout << endl;
    
    return 0;
}