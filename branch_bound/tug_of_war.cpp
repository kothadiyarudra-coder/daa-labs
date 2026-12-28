#include <iostream>
#include <vector>
#include <cmath>
#include <climits>

using namespace std;

void tugOfWarUtil(const vector<int>& arr, int idx, int count1, int sum1, int totalSum, 
                  vector<bool>& current_elements, vector<bool>& best_elements, int& min_diff) {
    int n = arr.size();
    
    if (idx == n) {
        if (count1 == n / 2) {
            int diff = abs(totalSum - 2 * sum1);
            if (diff < min_diff) {
                min_diff = diff;
                best_elements = current_elements;
            }
        }
        return;
    }

    // Prune if remaining elements aren't enough to form a valid subset size
    if (count1 + (n - idx) < n / 2) return;
    if (count1 > n / 2) return;

    // Include current element in Set 1
    current_elements[idx] = true;
    tugOfWarUtil(arr, idx + 1, count1 + 1, sum1 + arr[idx], totalSum, current_elements, best_elements, min_diff);

    // Exclude current element from Set 1 (place in Set 2)
    current_elements[idx] = false;
    tugOfWarUtil(arr, idx + 1, count1, sum1, totalSum, current_elements, best_elements, min_diff);
}

void solveTugOfWar(const vector<int>& arr) {
    int n = arr.size();
    int totalSum = 0;
    for (int x : arr) totalSum += x;

    vector<bool> current_elements(n, false);
    vector<bool> best_elements(n, false);
    int min_diff = INT_MAX;

    tugOfWarUtil(arr, 0, 0, 0, totalSum, current_elements, best_elements, min_diff);

    cout << "Subset 1: ";
    for (int i = 0; i < n; ++i) {
        if (best_elements[i]) cout << arr[i] << " ";
    }
    cout << "\nSubset 2: ";
    for (int i = 0; i < n; ++i) {
        if (!best_elements[i]) cout << arr[i] << " ";
    }
    cout << "\nMinimal Difference: " << min_diff << endl;
}

int main() {
    vector<int> arr = {23, 45, -34, 12, 0, 98, -99, 4, 189, -1, 4};
    solveTugOfWar(arr);
    return 0;
}