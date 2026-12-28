#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

long long nodes_generated = 0;
long long nodes_pruned = 0;

bool isSafe(const vector<int>& board, int row, int col) {
    for (int i = 0; i < row; ++i) {
        // Check column conflict or diagonal conflict
        if (board[i] == col || abs(board[i] - col) == abs(i - row)) {
            return false;
        }
    }
    return true;
}

void solveNQueens(int row, int n, vector<int>& board) {
    if (row == n) {
        // Print solution tuple (1-based column indexing)
        cout << "(";
        for (int i = 0; i < n; ++i) {
            cout << board[i] + 1 << (i == n - 1 ? "" : ", ");
        }
        cout << ")\n";
        return;
    }

    for (int col = 0; col < n; ++col) {
        nodes_generated++;
        if (isSafe(board, row, col)) {
            board[row] = col;
            solveNQueens(row + 1, n, board);
        } else {
            nodes_pruned++;
        }
    }
}

int main() {
    int n = 4;
    vector<int> board(n, -1);
    
    cout << "Solutions for N = " << n << ":\n";
    solveNQueens(0, n, board);

    cout << "\nTotal nodes generated: " << nodes_generated << endl;
    cout << "Total nodes pruned: " << nodes_pruned << endl;

    return 0;
}