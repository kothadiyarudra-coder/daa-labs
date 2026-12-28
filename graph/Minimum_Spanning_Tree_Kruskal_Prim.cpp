#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

struct Edge {
    int u, v, weight;
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    bool unite(int i, int j) {
        int rootI = find(i), rootJ = find(j);
        if (rootI != rootJ) {
            if (rank[rootI] < rank[rootJ]) swap(rootI, rootJ);
            parent[rootJ] = rootI;
            if (rank[rootI] == rank[rootJ]) rank[rootI]++;
            return true;
        }
        return false;
    }
};

// Part (a): Kruskal's Algorithm[cite: 3]
void kruskalMST(int V, vector<Edge>& edges) {
    sort(edges.begin(), edges.end());
    DSU dsu(V);

    int totalWeight = 0;
    cout << "--- Kruskal's MST Edges ---\n";
    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            cout << edge.u << " - " << edge.v << " : " << edge.weight << "\n";
            totalWeight += edge.weight;
        }
    }
    cout << "Total Weight (Kruskal): " << totalWeight << "\n\n";
}

// Part (b): Prim's Algorithm[cite: 3]
void primMST(int V, const vector<vector<pair<int, int>>>& adj, int startNode = 0) {
    using pii = pair<int, int>; // {weight, destination vertex}
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<bool> inMST(V, false);
    vector<int> key(V, 1e9), parent(V, -1);

    key[startNode] = 0;
    pq.push({0, startNode});

    int totalWeight = 0;
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        totalWeight += key[u];

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push({key[v], v});
            }
        }
    }

    cout << "--- Prim's MST Edges ---\n";
    for (int i = 0; i < V; ++i) {
        if (parent[i] != -1) {
            cout << parent[i] << " - " << i << " : " << key[i] << "\n";
        }
    }
    cout << "Total Weight (Prim): " << totalWeight << "\n";
}

int main() {
    int V = 5;
    vector<Edge> edges = {
        {0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}
    };

    kruskalMST(V, edges);

    vector<vector<pair<int, int>>> adj(V);
    for (const auto& e : edges) {
        adj[e.u].push_back({e.v, e.weight});
        adj[e.v].push_back({e.u, e.weight});
    }

    primMST(V, adj);
    return 0;
}