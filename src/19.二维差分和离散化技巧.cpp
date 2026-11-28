#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

//304. 二维区域和检索 - 矩阵不可变
//二维前缀和
class NumMatrix {
    vector<vector<long long>> m_matrix;
public:
    NumMatrix(vector<vector<int>>& matrix){
 int x1 = matrix.size();
        int y1 = matrix[0].size();

        //尺寸 (x1+1) x (y1+1)，全部初始化为 0
        m_matrix.assign(x1 + 1, vector<long long>(y1 + 1, 0));
        // 原数据搬到右下角，第0行/第0列留作 padding
        for (int r = 0; r < x1; ++r){
            for (int c = 0; c < y1; ++c){
                m_matrix[r+1][c+1] = matrix[r][c];
            }
        }

        //二维前缀和(容斥原理)
        //此位置 + 左 + 上 - 左上
        for(int x = 1; x < x1+1; ++x){
            for(int y = 1; y < y1+1; ++y){
                m_matrix[x][y] += m_matrix[x][y-1] + m_matrix[x-1][y] - m_matrix[x-1][y-1];
            }
        }
    }
    
    int sumRegion(int row1, int col1, int row2, int col2) {
        //因为前缀和多了一行一列
        int r1 = row1+1, r2 = row2+1;
        int c1 = col1+1, c2 = col2+1;
        //容斥原理
        return m_matrix[r2][c2] + m_matrix[r1-1][c1-1]
               - m_matrix[r2][c1-1] - m_matrix[r1-1][c2];
    }
};

//1139. 最大的以 1 为边界的正方形
class Solution {
public:

    int largest1BorderedSquare(vector<vector<int>>& grid) {
        vector<vector<int>> prefixSum;
        int x1 = grid.size();
        int y1 = grid[0].size();
        prefixSum.assign(x1 + 1, vector<int>(y1+1, 0));
        for(int i = 1; i < x1+1; ++i){
            for(int j = 1; j < y1+1; ++j){
                prefixSum[i][j] = grid[i-1][j-1];
            }
        }
        //前缀和
        for(int x = 1; x < x1+1; ++x){
            for(int y = 1; y < y1+ 1; ++y){
                prefixSum[x][y] += prefixSum[x-1][y] + prefixSum[x][y-1] - prefixSum[x-1][y-1];
            }
        }

        //计算
        auto cal = [](const vector<vector<int>>& pre, int x, int y, int len){
            if(len <= 0) return 0;
            return pre[x][y] + pre[x-len][y-len]
                    - pre[x-len][y] - pre[x][y-len];
        };

        int minNum = min(x1, y1);
        int ans = 0;
        int target = 1;
        //len是正方形的边长
        for(int len = 1; len <= minNum; ++len){
            if(len != 1) target = len * 4 - 4;
            bool found = false;
            //每个位置都搜索一遍
            for(int x = len; x < x1+1 && !found; ++x){
                for(int y = len; y < y1+1; ++y){
                    if(cal(prefixSum, x, y, len) - cal(prefixSum, x-1, y-1, len-2) == target){
                        ans = len*len;
                        found = true;
                        break;
                    }
                }
            }
        }

        return ans;
    }
};

//二维差分最好用一圈0包裹原数组
//可以减少边界讨论
int main()
{

    return 0;
}