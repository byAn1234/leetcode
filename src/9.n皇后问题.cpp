#include<iostream>
#include<vector>
#include<cmath>
using namespace std;

class Solution {
public:
    // 检查在第 i 行第 j 列放皇后是否有效
    bool check(vector<int> &path, int i, int j) {
        for (int k = 0; k < i; k++) {
            // path[k] 表示第 k 行皇后所在的列
            if (j == path[k] || abs(i - k) == abs(j - path[k])) {
                return false;
            }
        }
        return true;
    }

    // i 表示当前处理到第 i 行，path[i] 表示第 i 行皇后所在列
    int solve(int i, vector<int> &path, int &n) {
        if (i == n) return 1;

        int ans = 0;
        for (int j = 0; j < n; ++j) {
            if (check(path, i, j)) {
                path[i] = j;  // 关键修改：第 i 行放在第 j 列
                ans += solve(i + 1, path, n);
            }
        }

        return ans;
    }

    int totalNQueens(int n) {
        vector<int> path(n);
        return solve(0, path, n);
    }
};

//n皇后问题的位运算版本





int main() {
    Solution s;
    cout << s.totalNQueens(4) << endl; // 输出 2
    cout << s.totalNQueens(8) << endl; // 输出 92
    return 0;
}