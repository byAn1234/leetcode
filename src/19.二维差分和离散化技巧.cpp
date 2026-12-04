#include<iostream>
#include<vector>
#include<algorithm>
#include<unordered_map>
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
//洛谷P3397 地毯
//在 n×n 的格子上有 m 个地毯。给出这些地毯的信息，问每个点被多少个地毯覆盖。
int main()
{
    int n = 0, m = 0;
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    cin >> n >> m;
    vector<vector<int>> grid(n+2, vector<int>(n+2, 0));
    for(int i = 0; i < m; ++i){
        cin >> x1 >> y1 >> x2 >> y2;
        grid[x1][y1] += 1;
        grid[x1][y2+1] -= 1;
        grid[x2+1][y1] -= 1;
        grid[x2+1][y2+1] += 1;
    }

    //求前缀和
    for(int x = 1; x < n + 1; ++x){
        for(int y = 1; y < n + 1; ++y){
            grid[x][y] += grid[x-1][y] + grid[x][y-1] - grid[x-1][y-1];
            cout << grid[x][y] << " ";
        }
        cout << "\n";
    }

    return 0;
}

//2132. 用邮票贴满网格图
class Solution {
public:
    bool possibleToStamp(vector<vector<int>>& grid, int stampHeight, int stampWidth) {
        int ans = true;
        int x = grid.size();
        int y = grid[0].size();
        int h = stampHeight, w = stampWidth;
        vector<vector<int>> DiffMatrix(x+2, vector<int>(y+2,0));
        vector<vector<int>> pre(x+2, vector<int>(y+2,0));

        //二维前缀和处理grid
        for(int i = 1; i < x + 1; ++i){
            for(int j = 1; j < y + 1; ++j){
                pre[i][j] = grid[i-1][j-1] + pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1];
            }
        }

        //检查x, y点能不能放邮票
        auto check = [](vector<vector<int>> &pre, int x, int y, int h, int w){
            int num = -1;
            num = pre[x+h-1][y+w-1] + pre[x-1][y-1] 
                  -pre[x-1][y+w-1] - pre[x+h-1][y-1]; 
            if(num == 0) return true;
            else return false;
        };

        //二维差分
        for(int i = 0; i < x; ++i){
            for(int j = 0; j < y; ++j){
                if(i+h-1 < x && j+w-1 < y && check(pre,i+1,j+1,h,w)){
                    DiffMatrix[i+1][j+1] += 1;
                    DiffMatrix[i+h+1][j+w+1] += 1;
                    DiffMatrix[i+1][j+w+1] -= 1;
                    DiffMatrix[i+h+1][j+1] -= 1;
                }
            }
        }

        for(int i = 1; i < x+1; ++i){
            for(int j = 1; j < y+1; ++j){
                DiffMatrix[i][j] += DiffMatrix[i-1][j] + DiffMatrix[i][j-1] - DiffMatrix[i-1][j-1];
                if(DiffMatrix[i][j] == 0 && grid[i-1][j-1] == 0) ans = false;
            }
        }
        return ans;
    }
};

// LCP 74. 最强祝福力场
//离散化 + 二维前缀和
//[x,y,side]
class Solution {
public:
    int fieldOfGreatestBlessing(vector<vector<int>>& forceField) {
        int n = forceField.size();
        vector<long long> xn(n << 1), yn(n << 1);
        for(int i = 0, k = 0, p = 0; i < n; ++i){
            long long x = forceField[i][0];
            long long y = forceField[i][1];
            long long side = forceField[i][2];
            //离散化
            //原来计算四条边在哪里的公式是 x + side/2等
            //同时乘二避免了0.5的出现
            xn[k++] = 2*x + side;
            xn[k++] = 2*x - side;
            yn[p++] = 2*y + side;
            yn[p++] = 2*y - side;
        }

        //二维差分
        int Xsize = uniqueSort(xn);
        int Ysize = uniqueSort(yn);
        vector<vector<int>> diff(2*n+2, vector<int>(2*n+2, 0));
        for(int i = 0; i < n; ++i){
            long long x = forceField[i][0];
            long long y = forceField[i][1];
            long long side = forceField[i][2];
            int x1 = rank(xn, 2*x + side, Xsize); 
            int x2 = rank(xn, 2*x - side, Xsize); 
            int y1 = rank(yn, 2*y + side, Ysize); 
            int y2 = rank(yn, 2*y - side, Ysize); 
            
            diff[x2][y2] += 1;
            diff[x2][y1+1] -= 1;
            diff[x1+1][y2] -= 1;
            diff[x1+1][y1+1] += 1;
        }

        //前缀和 + 统计答案
        int ans = 0;
        for(int x = 1; x < 2*n+1; ++x){
            for(int y = 1; y < 2*n+1; ++y){
                diff[x][y] = diff[x][y] 
                             +diff[x-1][y] 
                             +diff[x][y-1]
                             -diff[x-1][y-1];

                ans = max(ans, diff[x][y]);
            }
        }
        return ans;
    }

    //快慢指针原地逻辑去重, 不改变nums中的元素个数, 返回不重复数的数量size, 后续操作根据size就行
    int uniqueSort(vector<long long> &nums){
        if(nums.empty()) return 0;
        int size = 1;   //size是已去重部分的长度
        sort(nums.begin(), nums.end());
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] != nums[size - 1]) {
                nums[size] = nums[i];
                ++size;
            }
        }
        return size;
    }

    //二分查找, 把实际的坐标映射成编号
    //防止实际的坐标过大导致浪费空间
    int rank(vector<long long>& nums, long long v, int size) {
        int l = 0, r = size;
        while (l < r) {
            int m = l + (r - l) / 2;
            if (nums[m] < v) l = m + 1;
            else r = m;
        }
        return l + 1;   // 1-based
    }
};