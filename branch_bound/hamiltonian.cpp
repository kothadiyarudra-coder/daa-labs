#include <iostream>
#include <vector>

using namespace std;

const int V = 6;

bool isSafe(int v, const vector<vector<int>>& graph, const vector<int>& path, int pos) {
    // Check if edge exists
    if (graph[path[pos - 1]][v] == 0)
        return false;

    // Check if vertex has already been visited
    for (int i = 0; i < pos; ++i) {
        if (path[i] == v)
            return false;
    }
    return true;
}

bool hamiltonianCycleUtil(const vector<vector<int>>& graph, vector<int>& path, int pos) {
    if (pos == V) {
        // Return true if there is an edge from last vertex to starting vertex
        return graph[path[pos - 1]][path[0]] == 1;
    }

    for (int v = 1; v < V; ++v) {
        if (isSafe(v, graph, path, pos)) {
            path[pos] = v;
            if (hamiltonianCycleUtil(graph, path, pos + 1))
                return true;
            path[pos] = -1; // Backtrack
        }
    }
    return false;
}

void solveHamiltonianCycle() {
    // Edges: (1,2),(2,3),(3,4),(4,5),(5,6),(6,1),(1,3),(2,5)
    // Converted to 0-indexed vertices (0 to 5)
    vector<vector<int>> graph = {
        {0, 1, 1, 0, 0, 1}, // 1
        {1, 0, 1, 0, 1, 0}, // 2
        {1, 1, 0, 1, 0, 0}, // 3
        {0, 0, 1, 0, 1, 0}, // 4
        {0, 1, 0, 1, 0, 1}, // 5
        {1, 0, 0, 0, 1, 0}  // 6
    };

    vector<int> path(V, -1);
    path[0] = 0; // Start at vertex 1 (index 0)

    if (hamiltonianCycleUtil(graph, path, 1)) {
        cout << "Hamiltonian Cycle starting and ending at 1:\n";
        for (int i = 0; i < V; ++i) {
            cout << path[i] + 1 << " -> ";
        }
        cout << path[0] + 1 << endl;
    } else {
        cout << "none" << endl;
    }
}

int main() {
    solveHamiltonianCycle();
    return 0;
}