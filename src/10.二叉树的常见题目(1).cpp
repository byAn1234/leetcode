#include<iostream>
#include<vector>
#include<queue>
#include<stack>
#include<algorithm>
#include<sstream>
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
 


//103. 二叉树的锯齿形层序遍历
//锯齿形层序遍历, 即先从左往右, 再从右往左进行下一层遍历
class Solution {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        if (root == nullptr) return ans;

        queue<TreeNode*> q;
        q.push(root);
        bool leftToRight = true;

        while (!q.empty()) {
            int sz = q.size();
            vector<int> level;
            level.reserve(sz);
            for (int i = 0; i < sz; ++i) {
                TreeNode* node = q.front();
                q.pop();
                level.push_back(node->val);
                if (node->left)  q.push(node->left);
                if (node->right) q.push(node->right);
            }
            if (!leftToRight) reverse(level.begin(), level.end());
            ans.push_back(move(level));
            leftToRight = !leftToRight;
        }
        return ans;
    }
};

// 662. 二叉树最大宽度
class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        if (root == nullptr) return 0;

        queue<pair<TreeNode*, unsigned long long>> qLevel;
        qLevel.push({root, 0});
        int ans = 0;

        while (!qLevel.empty()) {
            int n = qLevel.size();
            unsigned long long first = qLevel.front().second;  // 本层最左编号
            unsigned long long last = first;

            for (int i = 0; i < n; ++i) {
                auto [node, id] = qLevel.front();
                qLevel.pop();
                last = id;                          // 本层最右编号

                unsigned long long idx = id - first;  // 归零，防溢出
                if (node->left)  qLevel.push({node->left,  idx * 2});
                if (node->right) qLevel.push({node->right, idx * 2 + 1});
            }

            ans = max(ans, (int)(last - first + 1));
        }
        return ans;
    }
};

//104. 二叉树的最大深度
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if(root == nullptr) return 0;
        return max(maxDepth(root->left), maxDepth(root->right)) + 1;
    }
};

//297. 二叉树的序列化与反序列化
//前序遍历实现
class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string ans;
        if(root == nullptr) return ans;
        stack<TreeNode*> st;
        TreeNode *NoData = nullptr;
        st.push(root);

        while(!st.empty()){
            TreeNode *topNode = st.top();
            st.pop();
            if(topNode == nullptr){
                ans += "#,";
                continue;
            }
            ans += to_string(topNode->val) + ",";

            if(topNode->right != nullptr){
                st.push(topNode->right);
            }else if (topNode->right == nullptr){
                st.push(NoData);
            }

            if(topNode->left != nullptr){
                st.push(topNode->left);
            }else if (topNode->left == nullptr){
                st.push(NoData);
            }
        }

        return ans;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        stringstream ss(data);
        return build(ss);
    }

    TreeNode* build(stringstream &ss){
        string token;
        if(!getline(ss, token, ',')) return nullptr;
        if(token == "#") return nullptr;
        TreeNode *Node = new TreeNode(stoi(token));
        Node->left = build(ss);
        Node->right = build(ss);
        return Node;
    }
};

//297. 二叉树的序列化与反序列化
//层序遍历实现
class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string ans;
        if(root == nullptr) return ans;
        queue<TreeNode*> qLevel;
        int levelSize = 0;
        TreeNode *topNode;
        TreeNode *NoData = nullptr;
        qLevel.push(root);
        while(!qLevel.empty()){
            levelSize = qLevel.size();
            for(int i = 0; i < levelSize; ++i){
                topNode = qLevel.front();
                qLevel.pop();
                if(topNode == nullptr){
                    ans += "#,";
                    continue;
                }
                ans += to_string(topNode->val) + ",";

                qLevel.push(topNode->left);
                qLevel.push(topNode->right);
            }
        }

        return ans;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        //切分data
        if(data.empty()) return nullptr;
        string token;
        stringstream ss(data);
        vector<string> vDatas;
        while(getline(ss, token, ',')){
            vDatas.push_back(token);
        };
        int n = vDatas.size();

        //建立队列
        TreeNode *root = new TreeNode(stoi(vDatas[0]));
        queue<TreeNode*> q;
        q.push(root);

        //父节点消耗两个token
        int i = 1;
        while(!q.empty()){
            TreeNode* parent = q.front();
            q.pop();
            if(vDatas[i] != "#"){
                parent->left = new TreeNode(stoi(vDatas[i]));
                q.push(parent->left);
            }
            ++i;
             if(vDatas[i] != "#"){
                parent->right = new TreeNode(stoi(vDatas[i]));
                q.push(parent->right);
            }
            ++i;
        }
        
        return root;
    }

};


//105. 从前序与中序遍历序列构造二叉树
//preorder 和 inorder 均无重复元素
//递归写法:
//核心递归思想:
// 前序: [pl] [pl+1 ...... pl+leftSize] [pl+leftSize+1 ...... pr]
//        根        左子树                    右子树
//
// 中序: [il ...... k-1]  [k]  [k+1 ...... ir]
//         左子树          根       右子树

class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int pSize = preorder.size();
        int iSize = inorder.size();
        return build(preorder, 0, pSize - 1, inorder, 0, iSize - 1);
    }
    TreeNode* build(vector<int>& preorder, int pl, int pr, vector<int>& inorder, int il, int ir){
        if(pl > pr) return nullptr;
        TreeNode *root = new TreeNode(preorder[pl]);
        int k = static_cast<int>(find(inorder.begin(), inorder.end(), preorder[pl]) - inorder.begin());
        int leftSize = k - il;
        root->left = build(preorder, pl + 1, pl + leftSize, inorder, il, k - 1);
        root->right = build(preorder, pl + leftSize + 1, pr, inorder,  k + 1, ir);

        return root;
    }
};

//958. 二叉树的完全性检验
//判断一个树是不是完全二叉树
//bfs
class Solution {
public:
    bool isCompleteTree(TreeNode* root) {
        bool ans = true;
        if(root == nullptr) return ans;

        queue<TreeNode*> qL;
        qL.push(root);
        bool haveEmpty = false;
        while(!qL.empty()){
            int n = qL.size();
            for(int i = 0; i < n; ++i){
                TreeNode *Node = qL.front();
                qL.pop();
                if(Node->left != nullptr && !haveEmpty){
                    qL.push(Node->left);
                }else if(Node->left != nullptr && haveEmpty){
                    ans = false;
                    break;
                }else if(Node->left == nullptr){
                    haveEmpty = true;
                }

                if(Node->right != nullptr&& !haveEmpty){
                    qL.push(Node->right);
                }else if(Node->right != nullptr && haveEmpty){
                    ans = false;
                    break;
                }else if(Node->right == nullptr){
                    haveEmpty = true;
                }
            }
        }

        return ans;
    }
};

//222. 完全二叉树的节点个数
//满二叉树节点数: 2^h-1
//利用二分搜索
//递归版
class Solution {
public:
    int search(TreeNode *root, int h){
        if(h == 1) return 1;
        if(h == 2 && root->right == nullptr) return 2;
        TreeNode *Node = root;
        int curH = 1;
        int lT = 0, rT = 0;
        Node = Node->right;
        while(Node->left != nullptr){
            ++curH;
            Node = Node->left;
        }
        //左树满
        if(curH + 1 == h){
            lT = pow(2, curH) - 1;
            rT = search(root->right, h - 1);
        }else{//右树少最后一层
            rT = pow(2, curH) - 1;
            lT = search(root->left, h - 1);
        }

        return lT + rT + 1;
    }
    int countNodes(TreeNode* root) {
        int h = 1, ans = 0;
        if(root == nullptr) return ans;
        TreeNode *Node = root;
        while(Node->left != nullptr){
            ++h;
            Node = Node->left;
        }
        
        return search(root, h);
    }
};

//非递归版
class Solution {
public:
    int countNodes(TreeNode* root) {
        if (!root) return 0;

        // 求整棵树高度（沿最左路径）
        int h = 0;
        for (TreeNode* p = root; p; p = p->left) ++h;

        int ans = 0;
        TreeNode* node = root;

        while (true) {
            if (h == 1) {                 // 只剩一个节点
                ans += 1;
                break;
            }
            if (h == 2) {                 // 最多 2 层：满 3 个，或只有左孩子 2 个
                ans += (node->right ? 3 : 2);
                break;
            }

            // 求右子树高度（从 node->right 沿最左）
            int curH = 0;
            for (TreeNode* p = node->right; p; p = p->left) ++curH;

            // 无论哪边满，满子树节点数都是 2^curH - 1
            ans += (1 << curH) - 1;
            ans += 1;                     // 当前 node 自己

            if (curH + 1 == h)            // 左右等高 → 左子树满 → 进入右子树
                node = node->right;
            else                          // 右子树矮一层 → 右子树满 → 进入左子树
                node = node->left;
            --h;                          // 高度减一，继续
        }
        return ans;
    }
};
int main()
{
    return 0;
}