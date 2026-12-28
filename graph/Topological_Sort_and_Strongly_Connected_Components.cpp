#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

class DirectedGraph {
    int V;
    vector<vector<int>> adj;

    void topoSortUtil(int u, vector<bool>& visited, stack<int>& st) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) topoSortUtil(v, visited, st);
        }
        st.push(u);
    }

    void dfsFillOrder(int u, vector<bool>& visited, stack<int>& st) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) dfsFillOrder(v, visited, st);
        }
        st.push(u);
    }

    void dfsPrint(int u, vector<bool>& visited, const vector<vector<int>>& transposeAdj) {
        visited[u] = true;
        cout << u << " ";
        for (int v : transposeAdj[u]) {
            if (!visited[v]) dfsPrint(v, visited, transposeAdj);
        }
    }

public:
    DirectedGraph(int V) : V(V), adj(V) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    // Part (a): Topological Sort[cite: 3]
    void topologicalSort() {
        stack<int> st;
        vector<bool> visited(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) topoSortUtil(i, visited, st);
        }

        cout << "Topological Sort: ";
        while (!st.empty()) {
            cout << st.top() << " ";
            st.pop();
        }
        cout << "\n";
    }

    // Part (b): Kosaraju's Algorithm for Strongly Connected Components (SCCs)[cite: 3]
    void findSCCs() {
        stack<int> st;
        vector<bool> visited(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) dfsFillOrder(i, visited, st);
        }

        // Transpose Graph
        vector<vector<int>> transposeAdj(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                transposeAdj[v].push_back(u);
            }
        }

        fill(visited.begin(), visited.end(), false);
        cout << "\nStrongly Connected Components (SCCs):\n";
        int compNum = 1;
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (!visited[u]) {
                cout << "Component " << compNum++ << ": { ";
                dfsPrint(u, visited, transposeAdj);
                cout << "}\n";
            }
        }
    }
};

int main() {
    // Directed Graph for Topological Sort & SCCs
    DirectedGraph dag(6);
    dag.addEdge(5, 2);
    dag.addEdge(5, 0);
    dag.addEdge(4, 0);
    dag.addEdge(4, 1);
    dag.addEdge(2, 3);
    dag.addEdge(3, 1);
    dag.topologicalSort();

    DirectedGraph sccGraph(5);
    sccGraph.addEdge(1, 0);
    sccGraph.addEdge(0, 2);
    sccGraph.addEdge(2, 1);
    sccGraph.addEdge(0, 3);
    sccGraph.addEdge(3, 4);
    sccGraph.findSCCs();

    return 0;
}