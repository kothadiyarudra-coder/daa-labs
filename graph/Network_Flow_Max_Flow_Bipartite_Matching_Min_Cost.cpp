#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

const int INF = 1e9;

// Part (a): Max Flow (Edmonds-Karp), Bottlenecks, Residual Network & Min-Cut
class EdmondsKarp {
    int V;
    vector<vector<int>> capacity;
    vector<vector<int>> adj;

    bool bfs(int s, int t, vector<int>& parent) {
        fill(parent.begin(), parent.end(), -1);
        parent[s] = -2;
        queue<pair<int, int>> q;
        q.push({s, INF});

        while (!q.empty()) {
            int u = q.front().first;
            int flow = q.front().second;
            q.pop();

            for (int v : adj[u]) {
                if (parent[v] == -1 && capacity[u][v] > 0) {
                    parent[v] = u;
                    int new_flow = min(flow, capacity[u][v]);
                    if (v == t) return new_flow;
                    q.push({v, new_flow});
                }
            }
        }
        return 0;
    }

public:
    EdmondsKarp(int V) : V(V), capacity(V, vector<int>(V, 0)), adj(V) {}

    void addEdge(int u, int v, int cap) {
        capacity[u][v] += cap;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void solve(int s, int t) {
        int flow = 0;
        vector<int> parent(V);
        int new_flow;

        cout << "--- Augmenting Paths ---\n";
        while ((new_flow = bfs(s, t, parent))) {
            flow += new_flow;
            vector<int> path;
            for (int v = t; v != s; v = parent[v]) path.push_back(v);
            path.push_back(s);
            reverse(path.begin(), path.end());

            cout << "Path: ";
            for (size_t i = 0; i < path.size(); ++i) {
                cout << path[i] << (i + 1 == path.size() ? "" : " -> ");
            }
            cout << " | Bottleneck Capacity: " << new_flow << "\n";

            for (int v = t; v != s; v = parent[v]) {
                int u = parent[v];
                capacity[u][v] -= new_flow;
                capacity[v][u] += new_flow;
            }
        }

        cout << "Max Flow Value: " << flow << "\n\n";

        // Minimum Cut Detection via Reachability in Residual Graph
        vector<bool> visited(V, false);
        queue<int> q;
        q.push(s);
        visited[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (!visited[v] && capacity[u][v] > 0) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }

        cout << "Minimum Cut Edges:\n";
        int minCutCap = 0;
        for (int u = 0; u < V; ++u) {
            if (visited[u]) {
                for (int v : adj[u]) {
                    if (!visited[v] && capacity[v][u] > 0) {
                        cout << u << " -> " << v << "\n";
                        minCutCap += capacity[v][u];
                    }
                }
            }
        }
        cout << "Min-Cut Capacity: " << minCutCap << "\n\n";
    }
};

// Part (b): Maximum Bipartite Matching
bool bpm(const vector<vector<int>>& bpGraph, int u, vector<bool>& seen, vector<int>& matchR) {
    for (size_t v = 0; v < bpGraph[u].size(); ++v) {
        if (bpGraph[u][v] && !seen[v]) {
            seen[v] = true;
            if (matchR[v] < 0 || bpm(bpGraph, matchR[v], seen, matchR)) {
                matchR[v] = u;
                return true;
            }
        }
    }
    return false;
}

void maxBipartiteMatching(const vector<vector<int>>& bpGraph, int M, int N) {
    vector<int> matchR(N, -1);
    int result = 0;

    for (int u = 0; u < M; ++u) {
        vector<bool> seen(N, false);
        if (bpm(bpGraph, u, seen, matchR)) result++;
    }

    cout << "--- Maximum Bipartite Matching ---\n";
    cout << "Matching Size: " << result << "\nMatched Pairs:\n";
    for (int i = 0; i < N; ++i) {
        if (matchR[i] >= 0) {
            cout << "Left Node " << matchR[i] << " <-> Right Node " << i << "\n";
        }
    }
    cout << "\n";
}

// Part (c): Min-Cost Max-Flow (MCMF)
struct MCMFEdge {
    int to, rev, cap, cost, flow;
};

class MinCostMaxFlow {
    int N;
    vector<vector<MCMFEdge>> adj;

public:
    MinCostMaxFlow(int N) : N(N), adj(N) {}

    void addEdge(int from, int to, int cap, int cost) {
        adj[from].push_back({to, (int)adj[to].size(), cap, cost, 0});
        adj[to].push_back({from, (int)adj[from].size() - 1, 0, -cost, 0});
    }

    pair<int, int> solve(int s, int t) {
        int flow = 0, cost = 0;

        while (true) {
            vector<int> dist(N, INF), p_node(N, -1), p_edge(N, -1);
            vector<bool> in_queue(N, false);
            queue<int> q;

            dist[s] = 0;
            q.push(s);
            in_queue[s] = true;

            while (!q.empty()) {
                int u = q.front(); q.pop();
                in_queue[u] = false;

                for (size_t i = 0; i < adj[u].size(); ++i) {
                    MCMFEdge& e = adj[u][i];
                    if (e.cap - e.flow > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        p_node[e.to] = u;
                        p_edge[e.to] = i;
                        if (!in_queue[e.to]) {
                            q.push(e.to);
                            in_queue[e.to] = true;
                        }
                    }
                }
            }

            if (dist[t] == INF) break;

            int push = INF;
            for (int u = t; u != s; u = p_node[u]) {
                int prev = p_node[u];
                int edge_idx = p_edge[u];
                push = min(push, adj[prev][edge_idx].cap - adj[prev][edge_idx].flow);
            }

            for (int u = t; u != s; u = p_node[u]) {
                int prev = p_node[u];
                int edge_idx = p_edge[u];
                adj[prev][edge_idx].flow += push;
                int rev_idx = adj[prev][edge_idx].rev;
                adj[u][rev_idx].flow -= push;
            }

            flow += push;
            cost += push * dist[t];
        }

        return {flow, cost};
    }
};

int main() {
    // Part (a)
    EdmondsKarp ek(6);
    ek.addEdge(0, 1, 16); ek.addEdge(0, 2, 13);
    ek.addEdge(1, 2, 10); ek.addEdge(1, 3, 12);
    ek.addEdge(2, 1, 4);  ek.addEdge(2, 4, 14);
    ek.addEdge(3, 2, 9);  ek.addEdge(3, 5, 20);
    ek.addEdge(4, 3, 7);  ek.addEdge(4, 5, 4);
    ek.solve(0, 5);

    // Part (b)
    vector<vector<int>> bpGraph = {
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {1, 0, 1, 0},
        {0, 0, 0, 1}
    };
    maxBipartiteMatching(bpGraph, 4, 4);

    // Part (c)
    MinCostMaxFlow mcmf(4);
    mcmf.addEdge(0, 1, 2, 1);
    mcmf.addEdge(0, 2, 1, 2);
    mcmf.addEdge(1, 2, 1, 1);
    mcmf.addEdge(1, 3, 1, 3);
    mcmf.addEdge(2, 3, 2, 1);

    auto result = mcmf.solve(0, 3);
    cout << "--- Min-Cost Max-Flow ---\n";
    cout << "Max Flow: " << result.first << ", Total Min Cost: " << result.second << "\n";

    return 0;
}