#include<iostream>
#include<stack>
#include<vector>
#include<array>
#include<cmath>
using namespace std;

//单调栈可以查询每个数左右两边第一个小于(或小于)它的数 O(n)
int main()
{
    int n;
    cin >> n;
    vector<int> nums(n);
    for(int &i : nums)  cin >> i;

    //vector模拟栈
    //C++里stack是用deque实现的, 导致stack没vector快
    //单调递增栈
    vector<int> st;                 // 存下标，栈中值严格递增
    st.reserve(n);
    vector<vector<int>> ans(n, vector<int>(2, -1));
    vector<int> equal_next(n, -1);  // 相等链：cur 的答案继承自 equal_next[cur]

    for(int i = 0; i < n; ++i){
        while(!st.empty() && nums[i] <= nums[st.back()]){
            int cur = st.back();
            st.pop_back();

            if(nums[i] == nums[cur]){   //相等
                equal_next[cur] = i;    //相等时没有记录答案, 后续处理相等数字
            }else{                      //小于
                ans[cur][1] = i;        //存右边的答案
                if(!st.empty()) ans[cur][0] = st.back();  //存左边的答案
            }

        }

        st.push_back(i);
    }

    //处理栈中剩余元素, 右边没有更小数
    while (!st.empty()) {
        int cur = st.back();
        st.pop_back();
        // ans[cur][1] 保持 -1
        if (!st.empty()) ans[cur][0] = st.back();
    }

    //修正重复数字的答案
    for(int i = n - 1; i >= 0; --i){
        if(equal_next[i] != -1){
            int j = equal_next[i];
            ans[i][0] = ans[j][0];
            ans[i][1] = ans[j][1];
        }
    }

    // 从右往左传播相等链的答案（左右都要继承）
    for(int i = 0; i < n; ++i){
        cout << ans[i][0] << " " << ans[i][1] << endl;
    }
    return 0;
}


//739. 每日温度
//返回一个数组ans 其中ans[i]是指对于第i天, 下一个更高温度出现在几天后
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        auto &t = temperatures;

        int n = t.size();
        vector<int> ans(n, 0);
        vector<int> st;
        st.reserve(n);
        
        //单调递减栈, 这里不用处理相等的情况
        for(int i = 0; i < n; ++i){
            while(!st.empty() && t[i] > t[st.back()]){
                int cur = st.back(); 
                st.pop_back();

                ans[cur] = i - cur;
            }

            st.push_back(i);
        }

        //栈中剩余元素没有答案, 所以不用处理

        return ans;
    }
};

//907. 子数组的最小值之和
//给定一个整数数组arr，找到 min(b)的总和, 其中b的范围为arr的每个(连续)子数组
//返回答案模 10^9 + 7
class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        int Mod = pow(10, 9) + 7;
        int n = arr.size();
        long long ans = 0;
        vector<int> st;
        st.reserve(n);
        
        //严格的递增
        for(int i = 0; i < n; ++i){
            while(!st.empty() && arr[i] <= arr[st.back()]){
                int cur = st.back();
                st.pop_back();
                int l = -1, r = i;
                if(!st.empty()) l = st.back();

                ans += (long long)(cur - l) * (r - cur) * arr[cur] % Mod;
            }
            st.push_back(i);
        }

        while(!st.empty()){
            int cur = st.back(); st.pop_back();
            int l = -1;
            if(!st.empty()) l = st.back();

            //右边没有更大的了, 所以r = n
            ans += (long long)(cur - l) * (n - cur) * arr[cur] % Mod;
        }

        return ans % Mod;
    }
};

//84. 柱状图中最大的矩形
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        auto &h = heights;
        int n = h.size();
        int ans = 0;
        vector<int> st;

        st.reserve(n);
        for(int i = 0; i < n; ++i){
            while(!st.empty() && h[i] < h[st.back()]){
                int cur = st.back(); st.pop_back();
                int l = -1, r = i;
                if(!st.empty()) l = st.back();
                ans = max(ans, (r - l - 1) * h[cur]);
            }
            st.push_back(i);
        }
        
        while(!st.empty()){
            int cur = st.back(); st.pop_back();
            int l = -1, r = n;
            if(!st.empty()) l = st.back();
            ans = max(ans, (r - l - 1) * h[cur]);
        }
        return ans;
    }
};

//85. 最大矩形
//仅包含0和1、大小为 rows x cols 的二维二进制矩阵，找出只包含 1 的最大矩形，并返回其面积。
//时间复杂度：O(mn)
class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return 0;
        int r = matrix.size(), c = matrix[0].size();
        int ans = 0;
        //这样写空间复杂度是O(mn), 实际上空间复杂度可以优化成O(n)
        vector<vector<int>> m(r, vector<int>(c, 0));

        for(int x = 0; x < r; ++x){
            for(int y = 0; y < c; ++y){
                if(matrix[x][y] == '1'){
                    if(x - 1 >= 0) m[x][y] += m[x-1][y];
                    ++m[x][y];
                }
            }
        }

        vector<int> st;
        st.reserve(c);
        for(int i = 0; i < r; ++i){
            for(int j = 0; j < c; ++j){
                 while(!st.empty() && m[i][j] < m[i][st.back()]){
                    int cur = st.back(); st.pop_back();
                    int left = -1, right = j;
                    if(!st.empty()) left = st.back();
                    ans = max(ans, (right - left - 1)*m[i][cur]);
                 }
                 st.push_back(j);
            }

            while(!st.empty()){
                int cur = st.back(); st.pop_back();
                int left = -1, right = c;
                if(!st.empty()) left = st.back();
                ans = max(ans, (right - left - 1)*m[i][cur]);
            }

            st.clear();
        }

        return ans;
    }
};