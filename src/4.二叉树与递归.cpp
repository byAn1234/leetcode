#include<iostream>
#include<vector>
#include<stack>
#include<queue>
#include<algorithm>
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

//144. 二叉树的前序遍历
//前序: 顺序是根 → 左 → 右
//递归写法         
class Solution {
public:
    void pushTo(vector<int> &ans, TreeNode* head){
        if(head == nullptr) return;
        ans.push_back(head->val);
        pushTo(ans, head->left);
        pushTo(ans, head->right);
    }
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> ans;
        pushTo(ans,root);
        return ans;
    }
};

//非递归前序遍历
class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> ans;
        stack<TreeNode*> s;
        if(root != nullptr){
            s.push(root);
            while(!s.empty()){

                root = s.top();
                s.pop();
                ans.push_back(root->val);

                if(root->right != nullptr){
                    s.push(root->right);
                }
                if(root->left != nullptr){
                    s.push(root->left);
                }
            }
        }
        return ans;
    }
};

// 94. 二叉树的中序遍历
//中序: 顺序是左 → 根 → 右
//递归写法
class Solution {
public:
    void push(vector<int> &ans, TreeNode* root){
        if(root == nullptr) return;
        push(ans, root->left);
        ans.push_back(root->val);
        push(ans, root->right);
    }
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> ans;
        push(ans, root);
        return ans;
    }
};

//非递归中序遍历
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> ans;
        stack<TreeNode*> st;
        while(root != nullptr || !st.empty()){
            //向左压到底
            while(root != nullptr){
                st.push(root);
                root = root->left;
            }
            //栈顶是最左
            root = st.top();
            st.pop();
            ans.push_back(root->val);
            //转向右树
            root = root->right;
        }
        return ans;
    }
};


//145. 二叉树的后序遍历
//中序: 顺序是左 → 右 → 根
//递归写法
class Solution {
public:
    void push(vector<int> &ans, TreeNode* root){
        if(root == nullptr) return;
        push(ans, root->left);
        push(ans, root->right);
        ans.push_back(root->val);
    }
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> ans;
        push(ans, root);
        return ans;
    }
};

//后序遍历非递归写法
//1.两个栈
//这里的写法用reverse把两个栈优化成了一个
class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {
        vector<int> ans;
        stack<TreeNode*> st;
        if (root) st.push(root);

        while (!st.empty()) {
            TreeNode* node = st.top();
            st.pop();
            ans.push_back(node->val);          // 根 → 右 → 左

            if (node->left)  st.push(node->left);   // 先压左
            if (node->right) st.push(node->right);  // 再压右
        }

        reverse(ans.begin(), ans.end());       // 反转成 左 → 右 → 根
        return ans;
    }
};

//正统的单栈后序
//利用 pre 记录上一个被访问（输出）的节点
vector<int> postorderTraversal(TreeNode* root) {
    vector<int> ans;
    stack<TreeNode*> st;
    TreeNode* cur = root;
    TreeNode* pre = nullptr;   // 上一个被访问的节点

    while (cur != nullptr || !st.empty()) {
        // 一路向左压栈
        while (cur != nullptr) {
            st.push(cur);
            cur = cur->left;
        }

        cur = st.top();

        // 右子树为空，或右子树已访问完 → 可以访问 cur
        if (cur->right == nullptr || cur->right == pre) {
            ans.push_back(cur->val);
            st.pop();
            pre = cur;
            cur = nullptr;      // 防止再次进入内层 while
        } else {
            // 右子树还没处理，转向右子树
            cur = cur->right;
        }
    }
    return ans;
}



//102. 二叉树的层序遍历
//层序: 逐层地，从左到右访问所有节点
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        queue<TreeNode*> ql;
        if(root == nullptr) return ans;
        ql.push(root);
        while(!ql.empty()){
            int n = ql.size();
            vector<int> vl;
            for(int i = 0; i < n; ++i){
                TreeNode *node = ql.front();
                ql.pop();
                vl.push_back(node->val);

                if(node->left != nullptr) ql.push(node->left);
                if(node->right != nullptr) ql.push(node->right);
            }
            ans.push_back(vl);
        }
        return ans;
    }
};
int main()
{


    return 0;
}