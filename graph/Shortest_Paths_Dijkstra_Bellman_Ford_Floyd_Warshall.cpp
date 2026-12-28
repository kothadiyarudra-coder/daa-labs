#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

const int INF = 1e9;

// Part (a): Dijkstra's Algorithm
void dijkstra(int V, const vector<vector<pair<int, int>>>& adj, int src, int target) {
    vector<int> dist(V, INF), parent(V, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "Dijkstra Shortest Path Cost from " << src << " to " << target << ": " << dist[target] << "\nPath: ";
    vector<int> path;
    for (int curr = target; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
    }
    reverse(path.begin(), path.end());
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i] << (i + 1 == path.size() ? "" : " -> ");
    }
    cout << "\n\n";
}

// Part (b): Bellman-Ford Algorithm
struct Edge { 
    int u, v, w; 
};

void bellmanFord(int V, const vector<Edge>& edges, int src) {
    vector<int> dist(V, INF);
    dist[src] = 0;

    for (int i = 0; i < V - 1; ++i) {
        for (const auto& e : edges) {
            if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
            }
        }
    }

    // Check for negative-weight cycle
    bool hasNegCycle = false;
    for (const auto& e : edges) {
        if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
            hasNegCycle = true;
            break;
        }
    }

    if (hasNegCycle) {
        cout << "Bellman-Ford: Negative-weight cycle detected reachable from source!\n\n";
    } else {
        cout << "Bellman-Ford Distances from Source " << src << ":\n";
        for (int i = 0; i < V; ++i) {
            cout << "To " << i << " : " << dist[i] << "\n";
        }
        cout << "\n";
    }
}

// Part (c): Floyd-Warshall Algorithm
void floydWarshall(int V, vector<vector<int>> dist) {
    for (int k = 0; k < V; ++k) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                if (dist[i][k] < INF && dist[k][j] < INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    bool negCycle = false;
    for (int i = 0; i < V; ++i) {
        if (dist[i][i] < 0) negCycle = true;
    }

    if (negCycle) {
        cout << "Floyd-Warshall: Graph contains a negative-weight cycle.\n";
    } else {
        cout << "Floyd-Warshall All-Pairs Shortest Distance Matrix:\n";
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                if (dist[i][j] == INF) cout << "INF ";
                else cout << dist[i][j] << " ";
            }
            cout << "\n";
        }
    }
}

int main() {
    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    adj[0].push_back({1, 10}); adj[0].push_back({4, 5});
    adj[1].push_back({2, 1});  adj[4].push_back({1, 3});
    adj[4].push_back({2, 9});  adj[2].push_back({3, 4});

    dijkstra(V, adj, 0, 3);

    vector<Edge> edges = {
        {0, 1, -1}, {0, 2, 4}, {1, 2, 3}, {1, 3, 2}, {1, 4, 2}, {3, 2, 5}, {3, 1, 1}, {4, 3, -3}
    };
    bellmanFord(V, edges, 0);

    vector<vector<int>> matrix = {
        {0, 3, INF, 7},
        {8, 0, 2, INF},
        {5, INF, 0, 1},
        {2, INF, INF, 0}
    };
    floydWarshall(4, matrix);

    return 0;
}