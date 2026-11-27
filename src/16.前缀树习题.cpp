#include<iostream>
#include<vector>
#include<cstring>
using namespace std;
//接头密匙 (牛客上的问题)
struct Node1{
    int next[10] = {};
    int pass = 0;
    int end = 0;
};
int cnt1 = 1;
const int MAXN1 = 10005;
Node1 pool1[MAXN1];

void insert1(const vector<int> &Anums){
    int n = Anums.size();
    int p = 1;
    for(int i = 1; i < n - 1; ++i){
        int temp = Anums[i] - Anums[i-1];
        if(!pool1[p].next[temp])        //没有就分配
            pool1[p].next[temp] = ++cnt1;
        p = pool1[p].next[temp];
        ++pool1[p].pass;
    }
    ++pool1[p].end;
}

int search1(const vector<int> &Bnums){
    int n = Bnums.size();
    int p = 1;
    for(int i = 1; i < n - 1; ++i){
        int temp = Bnums[i] - Bnums[i-1];
        if(pool1[p].next[temp] == 0) return 0;
        p = pool1[p].next[temp];
    }
    return pool1[p].pass;
}
class Solution {
public:
    vector<int> countConsistentKeys(vector<vector<int> >& b, vector<vector<int> >& a) {
        vector<int> ans;
        for(vector<int> &v : a) insert1(v);
        for(vector<int> &v : b) ans.push_back(search1(v));
        return ans;
    }
};

//421. 数组中两个数的最大异或值
class Solution {
    struct Node {
        int nxt[2];
        Node() { nxt[0] = nxt[1] = -1; }
    };

    vector<Node> pool;

    void insert(const vector<int>& nums) {
        for (int num : nums) {
            int p = 0;
            for (int i = 30; i >= 0; --i) {
                int bit = (num >> i) & 1;
                if (pool[p].nxt[bit] == -1) {
                    pool[p].nxt[bit] = (int)pool.size();
                    pool.push_back(Node());
                }
                p = pool[p].nxt[bit];
            }
        }
    }

    int search(int x) {
        int p = 0, ans = 0;
        for (int i = 30; i >= 0; --i) {
            int bit = (x >> i) & 1;
            int want = bit ^ 1;
            if (pool[p].nxt[want] != -1) {
                ans |= (1 << i);
                p = pool[p].nxt[want];
            } else {
                p = pool[p].nxt[bit];
            }
        }
        return ans;
    }

public:
    int findMaximumXOR(vector<int>& nums) {
        pool.clear();
        pool.reserve(nums.size() * 31 + 1);
        pool.push_back(Node());   // 根节点

        insert(nums);
        int ans = 0;
        for (int x : nums) ans = max(ans, search(x));
        return ans;
    }
};


int main()
{

    return 0;
}