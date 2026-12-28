#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

void subsetSum(const vector<int>& S, int idx, int currentSum, int remainingSum, 
               int T, vector<int>& currentSubset) {
    if (currentSum == T) {
        cout << "{ ";
        for (size_t i = 0; i < currentSubset.size(); ++i) {
            cout << currentSubset[i] << (i + 1 == currentSubset.size() ? "" : ", ");
        }
        cout << " }\n";
        return;
    }

    if (idx == S.size()) return;

    // Prune if currentSum exceeds T, or remainingSum cannot reach T
    if (currentSum + S[idx] <= T && currentSum + remainingSum >= T) {
        // Include element
        currentSubset.push_back(S[idx]);
        subsetSum(S, idx + 1, currentSum + S[idx], remainingSum - S[idx], T, currentSubset);
        currentSubset.pop_back(); // Backtrack
    }

    // Exclude element
    if (currentSum + remainingSum - S[idx] >= T) {
        subsetSum(S, idx + 1, currentSum, remainingSum - S[idx], T, currentSubset);
    }
}

int main() {
    vector<int> S = {3, 4, 5, 6, 7};
    int T = 12;
    int totalSum = accumulate(S.begin(), S.end(), 0);
    vector<int> currentSubset;

    cout << "Subsets that sum to " << T << ":\n";
    subsetSum(S, 0, 0, totalSum, T, currentSubset);

    return 0;
}