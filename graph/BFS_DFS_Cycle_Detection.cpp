#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;
    bool isDirected;

    // DFS Helper for timestamps, edge classification, cycle detection
    void dfsUtil(int u, vector<int>& color, vector<int>& parent, vector<int>& d, vector<int>& f, int& time, bool& hasCycle) {
        color[u] = 1; // GRAY (Visited, in current recursion stack)
        d[u] = ++time;

        for (int v : adj[u]) {
            if (color[v] == 0) { // WHITE (Tree Edge)
                cout << "Edge (" << u << " -> " << v << "): Tree Edge\n";
                parent[v] = u;
                dfsUtil(v, color, parent, d, f, time, hasCycle);
            } else if (color[v] == 1) { // GRAY (Back Edge)
                if (isDirected || parent[u] != v) {
                    cout << "Edge (" << u << " -> " << v << "): Back Edge (Cycle Detected!)\n";
                    hasCycle = true;
                }
            } else if (color[v] == 2) { // BLACK
                if (isDirected) {
                    if (d[u] < d[v]) cout << "Edge (" << u << " -> " << v << "): Forward Edge\n";
                    else cout << "Edge (" << u << " -> " << v << "): Cross Edge\n";
                }
            }
        }

        color[u] = 2; // BLACK (Finished)
        f[u] = ++time;
    }

public:
    Graph(int V, bool isDirected = false) : V(V), isDirected(isDirected), adj(V) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        if (!isDirected) adj[v].push_back(u);
    }

    // Part (a): BFS Traversal[cite: 3]
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS Order: ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << u << " ";
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << "\n";
    }

    // Part (b) & (c): DFS with discovery/finishing times, edge types, and cycle detection[cite: 3]
    void DFS() {
        vector<int> color(V, 0), parent(V, -1), d(V, 0), f(V, 0);
        int time = 0;
        bool hasCycle = false;

        cout << "\n--- DFS Edge Classification ---\n";
        for (int i = 0; i < V; ++i) {
            if (color[i] == 0) {
                dfsUtil(i, color, parent, d, f, time, hasCycle);
            }
        }

        cout << "\nVertex Timestamps (Discovery / Finish):\n";
        for (int i = 0; i < V; ++i) {
            cout << "Vertex " << i << ": d = " << d[i] << ", f = " << f[i] << "\n";
        }

        cout << "Cycle Present: " << (hasCycle ? "Yes" : "No") << "\n";
    }
};

int main() {
    Graph g(6, true);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(4, 1); // Introduces back edge / cycle

    g.BFS(0);
    g.DFS();
    return 0;
}