#include<iostream>
#include<algorithm>
#include<vector>
#include<set>
#include<unordered_set>
#include<functional>
using namespace std;

//90. 子集 II
//返回该数组所有可能的 子集
class Solution {
public:
    void dfs(vector<vector<int>> &ans, vector<int> &nums, vector<int> &path, set<vector<int>> &exist, int i, int size){
        if(i == size){
            if(!exist.count(path)){
                exist.insert(path);
                ans.push_back(path);
            }
            return;
        }

        //选nums[i]
        path.push_back(nums[i]);
        dfs(ans, nums, path, exist, i + 1, size);
        //不选nums[i]
        path.pop_back();
        dfs(ans, nums, path, exist, i + 1, size);
    }
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        set<vector<int>> exist;
        int size = nums.size();
        vector<int> path;
        vector<vector<int>> ans;
        dfs(ans, nums, path, exist, 0, size);
        return ans;
    }
};

//标准答案
//组合型 DFS + 剪枝 ⭐
class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());           // ① 排序，保证子集内部有序、避免伪重复

        vector<vector<int>> ans;
        vector<int> path;

        function<void(int)> dfs = [&](int start) {
            ans.push_back(path);                  // ② 每次进入先记录当前 path，保证长度递增
            for (int i = start; i < (int)nums.size(); ++i) {
                if (i > start && nums[i] == nums[i - 1]) continue; // ③ 同层跳过重复
                path.push_back(nums[i]);
                dfs(i + 1);
                path.pop_back();
            }
        };

        dfs(0);
        return ans;
    }
};

//LCR 083. 全排列
//没有重复的数字
class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> ans;
        int n = nums.size();
        function<void(int)> dfs = [&](int start){
            if(start == n){
                ans.push_back(nums);
            }else{
                for(int i = start; i < n; ++i){
                    swap(nums[i], nums[start]);
                    dfs(start + 1);
                    swap(nums[i], nums[start]);
                }
            }
        };
        dfs(0);
        return ans;
    }
};

//LCR 084. 全排列 II 
//有重复的数字
class Solution {
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> ans;
        int n = nums.size();
        function<void(int)> dfs = [&](int start) {
            if (start == n) {
                ans.emplace_back(nums);
                return;
            }
            unordered_set<int> seen;          // 本层试过的值
            for (int i = start; i < n; ++i) {
                //unordered_set::insert 的返回值类型是：pair<iterator, bool>
                //第二个返回值表示是否插入成功
                if (!seen.insert(nums[i]).second) continue;  // 本层已试过相同值，跳过
                swap(nums[i], nums[start]);
                dfs(start + 1);
                swap(nums[i], nums[start]);
            }
        };
        dfs(0);
        return ans;
    }
};

//力扣官方题解
class Solution {
    vector<int> vis;

public:
    void backtrack(vector<int>& nums, vector<vector<int>>& ans, int idx, vector<int>& path) {
        if (idx == nums.size()) {
            ans.emplace_back(path);
            return;
        }
        for (int i = 0; i < (int)nums.size(); ++i) {
            //!vis[i-1]（前一个相同的数还没被用过）就是"约定"：相同的数只能按照从左到右的顺序被选
            //有了vis就会让path里[1a, 1b, 2]和[1b, 1a, 2]中后者的情况不会再出现
            //从而完成去重
            if (vis[i] || (i > 0 && nums[i] == nums[i - 1] && !vis[i - 1])) {
                continue;
            }
            path.emplace_back(nums[i]);
            vis[i] = 1;
            backtrack(nums, ans, idx + 1, path);
            vis[i] = 0;
            path.pop_back();
        }
    }

    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> ans;
        vector<int> path;
        vis.resize(nums.size());
        sort(nums.begin(), nums.end());
        backtrack(nums, ans, 0, path);
        return ans;
    }
};

class Solution {

public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> ans;
        vector<int> path;
        vector<int> vis;
        int n = nums.size();
        vis.resize(n);
        sort(nums.begin(), nums.end());
        function<void(int)> dfs = [&](int idx){
            if(idx == n){
                ans.emplace_back(path);
                return ;
            }

            for(int i = 0; i < n; ++i){
                if(vis[i] == 1 || ( i > 0 && nums[i] == nums[i - 1] && !vis[i - 1])){
                    continue;
                }
                
                path.emplace_back(nums[i]);
                vis[i] = 1;
                dfs(idx + 1);
                vis[i] = 0;
                path.pop_back();
            }
        };
        dfs(0);
        return ans;
    }
};

//面试题 08.06. 汉诺塔问题
class Solution {
public:
    // 把 A 上 i 个盘子，借助 B，移动到 C
    void Solve(vector<int>& A, vector<int>& B, vector<int>& C, int i) {
        if (i == 0) return;

        Solve(A, C, B, i - 1);          // ① 上面 i-1 个：A → B（借 C）
        C.push_back(A.back());           // ② 最大的那个：A → C
        A.pop_back();
        Solve(B, A, C, i - 1);          // ③ 那 i-1 个：B → C（借 A）
    }

    void hanota(vector<int>& A, vector<int>& B, vector<int>& C) {
        Solve(A, B, C, A.size());
    }
};


int main()
{
    return 0;
}