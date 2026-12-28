#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length();
    vector<vector<bool>> palindrome(n, vector<bool>(n, false));
    vector<int> dp(n + 1, 0);
    for (int i = 0; i < n; i++) {
        palindrome[i][i] = true;
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            if (s[i] == s[j] && (len == 2 || palindrome[i + 1][j - 1])) {
                palindrome[i][j] = true;
            }
        }
    }
    dp[0] = -1;
    for (int i = 1; i <= n; i++) {
        dp[i] = i - 1;
        for (int j = 0; j < i; j++) {
            if (palindrome[j][i - 1]) {
                dp[i] = min(dp[i], dp[j] + 1);
            }
        }
    }
    cout << dp[n] << endl;
    return 0;
}