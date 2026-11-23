#include<iostream>
#include<vector>
#include<cmath>
using namespace std;

//52. N 皇后 II
class Solution {
public:
    //检查摆在i行 j列的皇后是否有效
    bool check(int i, int j, vector<int> &path){
        for(int k = 0; k < i; ++k){
            if(j == path[k] || (abs(i - k) == abs(j - path[k]))){
                return false;
            }
        }
        return true;
    }
    int solve(int i, vector<int> &path, int n){
        //搜寻到底返回1
        if(i == n) return 1;
        int ans = 0;
        for(int j = 0; j < n; ++j){
            if(check(i, j, path)){
                path[i] = j;
                ans += solve(i+1, path, n);
            }
        }
        return ans;
    }
    int totalNQueens(int n) {
        vector<int> path(n);//path[i] = j表示将第i行的皇后摆在j列
        return solve(0, path, n);
    }
};

//n皇后问题的位运算版本⭐
class Solution {
public:
	// limit : 当前是几皇后问题
	// 之前皇后的列影响：col
    // col也代表了第几列放了皇后
	// 之前皇后对左下对角线影响：left
	// 之前皇后对右下对角线影响：right
    int solve(int left, int right, int col, int limit){
        //所有皇后放完, 返回1
        if(col == limit) return 1;

        int ban = col | left | right;   //ban上是1的位置都是不可以放的位置
        int candidate = ~ban & limit;   //candidate里1的位置都是可以放皇后的位置
        int place = 0;                  //尝试放置皇后
        int ans = 0;                    //统计结果

        while(candidate != 0){
            place = candidate & (-candidate);   //place提取出candidate最右侧的1
            candidate ^= place;                 //candidate消去已经提取出的1
            ans += solve((left | place) << 1, (right | place) >> 1, col | place, limit);
        }
        return ans;
    }
    int totalNQueens(int n) {
        int limit = (1 << n) - 1;
        return solve(0, 0, 0, limit);
    }
};


//51. N 皇后
class Solution {
public:
    bool check(int i, int j, vector<int> &path){
        for(int k = 0; k < i; ++k){
            if(j == path[k] || abs(i - k) == abs(j - path[k])){
                return false;
            }
        }
        return true;
    }
    void solve(int i, vector<int> &path, int n, vector<vector<string>> &ans){
        //找到符合条件的
        if(i == n){
            vector<string> board;
            for(int k = 0; k < n; ++k){
                string line;
                int idx = path[k];
                for(int l = 0; l < idx; ++l){
                    line += '.';
                }
                line += 'Q';
                for(int m = 0; m < n - idx - 1; ++m){
                    line += '.';
                }
                board.push_back(line);
            }
            ans.push_back(board);
            return;
        }

        for(int j = 0; j < n; ++j){
            if(check(i, j, path)){
                path[i] = j;
                solve(i + 1, path, n, ans);
            }
        }
    }
    vector<vector<string>> solveNQueens(int n) {
        vector<int> path(n);
        vector<vector<string>> ans;
        solve(0, path, n, ans);
        return ans;
    }
};







int main() {
    return 0;
}