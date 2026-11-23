#include<iostream>
#include<vector>
#include<stack>
#include<unordered_map>
#include<algorithm>
#include<cmath>
using namespace std;

//Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//236. 二叉树的最近公共祖先 (重要)
//递归写法
class Solution{
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q){

        if(root == nullptr || root == p || root == q) return root;
        //搜索左树右树
        TreeNode *l = lowestCommonAncestor(root->left, p, q);
        TreeNode *r = lowestCommonAncestor(root->right, p, q);

        //左树右树都搜索到, 返回这个节点
        if(l != nullptr && r != nullptr) return root;
        //都没搜索到, 就返回nullptr
        if(l == nullptr && r == nullptr) return nullptr;
        //其中一个搜索到, 返回不空的节点
        return l == nullptr ? r : l;
    }
};

//235. 二叉搜索树的最近公共祖先
//思路:
// root从上到下
// 如果先遇到了p，说明p是答案
// 如果先遇到了q，说明q是答案
// 如果root在p~q的值之间，不用管p和q谁大谁小，只要root在中间，那么此时的root就是答案
// 如果root在p~q的值的左侧，那么root往右移动
// 如果root在p~q的值的右侧，那么root往左移动
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        while(root->val != p->val && root->val != q->val){
            if(root->val > min(p->val, q->val) && root->val < max(p->val, q->val)){
                break;
            }
            if(root->val < min(p->val, q->val)) root = root->right;
            if(root->val > max(p->val, q->val)) root = root->left;
        }
        return root;
    }
};

//113. 路径总和 II
//收集累加和等于aim的所有路径
//深度优先搜索
class Solution {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<int> path;
        vector<vector<int>> ans;
        int sum = 0;
        dfs(root, targetSum, ans, path, sum);
        return ans;
    }

    void dfs(TreeNode* root, int aim, vector<vector<int>>& ans, vector<int>& path, int &sum) {
        if (root == nullptr) return;

        // 进入当前节点
        path.push_back(root->val);
        sum += root->val;

        // 如果是叶子节点，判断是否满足目标
        if (root->left == nullptr && root->right == nullptr) {
            if (sum == aim) {
                ans.push_back(path); // 这里拷贝一份 path
            }
        } else {
            // 非叶子节点，继续递归
            dfs(root->left, aim, ans, path, sum);
            dfs(root->right, aim, ans, path, sum);
        }

        // 离开当前节点，回溯
        path.pop_back();
        sum -= root->val;
    }
};

// 110. 平衡二叉树
//判断是不是平衡二叉树
class Solution {
public:
    bool isBalanced(TreeNode* root) {
        return height(root) != -1;
    }

    int height(TreeNode* root) {
        if (root == nullptr) return 0;

        int lh = height(root->left);
        if (lh == -1) return -1;   // 左子树已经不平衡，直接剪枝

        int rh = height(root->right);
        if (rh == -1) return -1;   // 右子树已经不平衡，直接剪枝

        if (abs(lh - rh) > 1) return -1;  // 当前节点不平衡

        return max(lh, rh) + 1;
    }
};


//98. 验证二叉搜索树
//上下界递归
class Solution {
public:
    bool check(TreeNode* root, long long low, long long high) {
        if (root == nullptr) return true;

        if (root->val <= low || root->val >= high) {
            return false;
        }

        return check(root->left, low, root->val) &&
               check(root->right, root->val, high);
    }

    bool isValidBST(TreeNode* root) {
        return check(root, LLONG_MIN, LLONG_MAX);
    }
};

//中序遍历
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        stack<TreeNode*> st;
        TreeNode* cur = root;
        long long prev = LLONG_MIN;

        while (cur != nullptr || !st.empty()) {
            while (cur != nullptr) {
                st.push(cur);
                cur = cur->left;
            }
            cur = st.top(); 
            st.pop();

            if (cur->val <= prev) return false;
            prev = cur->val;

            cur = cur->right;
        }
        return true;
    }
};

//669. 修剪二叉搜索树
class Solution {
public:
    TreeNode* trimBST(TreeNode* root, int low, int high) {
        if (root == nullptr) return nullptr;

        // 当前节点太小，它和左子树全删，去修剪右子树
        if (root->val < low) {
            return trimBST(root->right, low, high);
        }

        // 当前节点太大，它和右子树全删，去修剪左子树
        if (root->val > high) {
            return trimBST(root->left, low, high);
        }

        // 当前节点在范围内，递归修剪左右子树，并接住返回值
        root->left  = trimBST(root->left,  low, high);
        root->right = trimBST(root->right, low, high);
        return root;
    }
};

//337. 打家劫舍 III
//递归 + 记忆化搜索
class Solution {
public:
    unordered_map<TreeNode*, int> momRob;
    unordered_map<TreeNode*, int> momNoRob;
    int robMax(TreeNode* root){
        if(root == nullptr) return 0;

        //记忆化搜索, 防止重复计算
        if(momRob.count(root)) return momRob[root];
        //如果没有计算过, 就加入momRob中, 再返回
        return momRob[root] = root->val + noRobMax(root->left) + noRobMax(root->right);
        
    }

    int noRobMax(TreeNode* root){
        if(root == nullptr) return 0;
        if(momNoRob.count(root)) return momNoRob[root];

        return momNoRob[root] = max(noRobMax(root->left), robMax(root->left))
                                +max(noRobMax(root->right), robMax(root->right));
    }

    int rob(TreeNode* root){
        return max(robMax(root), noRobMax(root));
    }
};

//深度优先搜索dfs(速度更快)
class Solution {
public:
    // 返回 {抢当前节点的最优, 不抢当前节点的最优}
    pair<int, int> dfs(TreeNode* root){
        if(root == nullptr) return {0, 0};
        auto left = dfs(root->left);
        auto right = dfs(root->right);
        
        int rob = root->val + left.second + right.second;
        int skip = max(left.first, left.second) + max(right.first, right.second);
        return {rob, skip};
    }

    int rob(TreeNode* root) {
        return max(dfs(root).first, dfs(root).second);
    }
};

int main()
{
    return 0;
}