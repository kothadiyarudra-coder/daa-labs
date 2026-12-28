#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    int e, f;
    cin >> e >> f;
    int dp[e + 1][f + 1];
    for (int i = 1; i <= e; i++) {
        dp[i][0] = 0;
        dp[i][1] = 1;
    }
    for (int j = 1; j <= f; j++) {
        dp[1][j] = j;
    }

    for (int i = 2; i <= e; i++) {
        for (int j = 2; j <= f; j++) {
            dp[i][j] = INT_MAX;
            for (int k = 1; k <= j; k++) {
                int broken = dp[i - 1][k - 1];
                int not_broken = dp[i][j - k];
                int attempts = 1 + max(broken, not_broken);
                dp[i][j] = min(dp[i][j], attempts);
            }
        }
    }
    cout << dp[e][f] << endl;
    return 0;
}