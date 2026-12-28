#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

const int N = 5;
const int INF = 1e9;

struct Node {
    vector<vector<int>> reducedMatrix;
    int cost;
    int vertex;
    int level;
    vector<int> path;

    bool operator>(const Node& other) const {
        return cost > other.cost; // Min-heap based on cost bound
    }
};

int reduceMatrix(vector<vector<int>>& mat) {
    int reductionCost = 0;

    // Row reduction
    for (int i = 0; i < N; ++i) {
        int minVal = INF;
        for (int j = 0; j < N; ++j) {
            if (mat[i][j] < minVal) minVal = mat[i][j];
        }
        if (minVal != INF && minVal != 0) {
            reductionCost += minVal;
            for (int j = 0; j < N; ++j) {
                if (mat[i][j] != INF) mat[i][j] -= minVal;
            }
        }
    }

    // Column reduction
    for (int j = 0; j < N; ++j) {
        int minVal = INF;
        for (int i = 0; i < N; ++i) {
            if (mat[i][j] < minVal) minVal = mat[i][j];
        }
        if (minVal != INF && minVal != 0) {
            reductionCost += minVal;
            for (int i = 0; i < N; ++i) {
                if (mat[i][j] != INF) mat[i][j] -= minVal;
            }
        }
    }

    return reductionCost;
}

void solveTSP(const vector<vector<int>>& costMatrix) {
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    long long nodes_expanded = 0;

    Node root;
    root.reducedMatrix = costMatrix;
    for (int i = 0; i < N; ++i) root.reducedMatrix[i][i] = INF;

    root.level = 0;
    root.vertex = 0;
    root.path.push_back(0);
    root.cost = reduceMatrix(root.reducedMatrix);

    pq.push(root);

    while (!pq.empty()) {
        Node minNode = pq.top();
        pq.pop();

        nodes_expanded++;

        int u = minNode.vertex;
        if (minNode.level == N - 1) {
            minNode.path.push_back(0);
            cout << "Optimal Tour: ";
            char cities[] = {'A', 'B', 'C', 'D', 'E'};
            for (int i = 0; i <= N; ++i) {
                cout << cities[minNode.path[i]] << (i == N ? "" : " -> ");
            }
            cout << "\nTotal Cost: " << minNode.cost << endl;
            cout << "Nodes Expanded: " << nodes_expanded << endl;
            return;
        }

        for (int v = 0; v < N; ++v) {
            if (minNode.reducedMatrix[u][v] != INF) {
                Node child;
                child.path = minNode.path;
                child.path.push_back(v);
                child.reducedMatrix = minNode.reducedMatrix;

                // Set row u and column v to INF
                for (int k = 0; k < N; ++k) {
                    child.reducedMatrix[u][k] = INF;
                    child.reducedMatrix[k][v] = INF;
                }
                child.reducedMatrix[v][0] = INF;

                child.level = minNode.level + 1;
                child.vertex = v;

                child.cost = minNode.cost + minNode.reducedMatrix[u][v] + reduceMatrix(child.reducedMatrix);
                pq.push(child);
            }
        }
    }
}

int main() {
    vector<vector<int>> costMatrix = {
        {  0, 10, 15, 20, 10},
        { 10,  0, 35, 25, 17},
        { 15, 30,  0, 35, 28},
        { 20, 25, 30,  0, 22},
        { 10, 17, 28, 22,  0}
    };

    solveTSP(costMatrix);
    return 0;
}