#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Item {
    int profit, weight, id;
};

struct Node {
    int level;
    int profit;
    int weight;
    double bound;
    vector<int> items_taken;

    bool operator<(const Node& other) const {
        return bound < other.bound; // Max-heap based on upper bound
    }
};

double calculateBound(Node u, int n, int C, const vector<Item>& items) {
    if (u.weight >= C) return 0;

    double bound = u.profit;
    int j = u.level + 1;
    int totalWeight = u.weight;

    while (j < n && totalWeight + items[j].weight <= C) {
        totalWeight += items[j].weight;
        bound += items[j].profit;
        j++;
    }

    if (j < n) {
        bound += (C - totalWeight) * ((double)items[j].profit / items[j].weight);
    }

    return bound;
}

void solveKnapsack() {
    int C = 9;
    vector<Item> items = {{20, 2, 1}, {30, 5, 2}, {35, 7, 3}, {12, 3, 4}, {3, 1, 5}};
    int n = items.size();

    // Sort items by profit-to-weight ratio descending
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return (double)a.profit / a.weight > (double)b.profit / b.weight;
    });

    priority_queue<Node> pq;
    Node u, v;

    u.level = -1;
    u.profit = 0;
    u.weight = 0;
    u.bound = calculateBound(u, n, C, items);
    pq.push(u);

    int maxProfit = 0;
    vector<int> bestItems;
    long long nodes_expanded = 0;
    long long nodes_pruned = 0;

    while (!pq.empty()) {
        u = pq.top();
        pq.pop();

        if (u.bound <= maxProfit) {
            nodes_pruned++;
            continue;
        }

        nodes_expanded++;

        v.level = u.level + 1;
        if (v.level == n) continue;

        // Choice 1: Include item
        v.weight = u.weight + items[v.level].weight;
        v.profit = u.profit + items[v.level].profit;
        v.items_taken = u.items_taken;
        v.items_taken.push_back(items[v.level].id);

        if (v.weight <= C && v.profit > maxProfit) {
            maxProfit = v.profit;
            bestItems = v.items_taken;
        }

        v.bound = calculateBound(v, n, C, items);
        if (v.bound > maxProfit) {
            pq.push(v);
        } else {
            nodes_pruned++;
        }

        // Choice 2: Exclude item
        v.weight = u.weight;
        v.profit = u.profit;
        v.items_taken = u.items_taken;
        v.bound = calculateBound(v, n, C, items);

        if (v.bound > maxProfit) {
            pq.push(v);
        } else {
            nodes_pruned++;
        }
    }

    cout << "Optimal Profit: " << maxProfit << "\nItems Taken (IDs): ";
    for (int id : bestItems) cout << id << " ";
    cout << "\nNodes Expanded: " << nodes_expanded;
    cout << "\nNodes Pruned: " << nodes_pruned << endl;
}

int main() {
    solveKnapsack();
    return 0;
}