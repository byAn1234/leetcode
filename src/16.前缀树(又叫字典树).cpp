#include<iostream>
#include <cstring>
#include <string>
#include<memory>
#include<vector>
#include<unordered_map>
using namespace std;

//类的方式实现前缀树
class trieTree1 {
private:
    struct Node {
        int m_pass = 0;          //默认成员初始化器,彻底避免未初始化
        int m_end  = 0;
        //26个字母不够的话, 这里可以用哈希表存储
        //unordered_map<char, Node*> next;   //任意 char 作 key
        Node* next[26] = {};
    };

    Node* root;

public:
    trieTree1() : root(new Node()) {

    }

    ~trieTree1() {
        if (!root) return;
        vector<Node*> stk{root};
        while (!stk.empty()) {
            Node* n = stk.back();
            stk.pop_back();
            for (int i = 0; i < 26; ++i)
                if (n->next[i]) stk.push_back(n->next[i]);
            delete n;
        }
    }

    //禁止拷贝,避免 double-free
    trieTree1(const trieTree1&) = delete;
    trieTree1& operator=(const trieTree1&) = delete;
    void insert(const string& word) {
        Node* p = root;
        for (char c : word) {
            int i = c - 'a';
            if (!p->next[i]) p->next[i] = new Node();
            p = p->next[i];
            ++p->m_pass;
        }
        ++p->m_end;
    }

    int search(const string& word) const {
        Node* p = root;
        for (char c : word) {
            p = p->next[c - 'a'];
            if (!p) return 0;
        }
        return p->m_end;
    }

    int prefixNumber(const string& prefix) const {
        Node* p = root;
        for (char c : prefix) {
            p = p->next[c - 'a'];
            if (!p) return 0;
        }
        return p->m_pass;
    }

    void erase(const string& word) {
        if (search(word) == 0) return;
        Node* p = root;
        for (char c : word) {
            p = p->next[c - 'a'];
            --p->m_pass;
        }
        --p->m_end;
    }
};


//用数组模拟前缀树
const int MAXN = 1000005;

struct Node {
    int next[26];   // 子节点下标,0 = 无
    int pass;       // 经过次数
    int end;        // 结尾次数
};

Node pool[MAXN];
int cnt = 1;       // 1 号是 root

// 插入
void insert(const string& word) {
    int p = 1;                       // 从 root 开始
    for (char c : word) {
        int i = c - 'a';
        if (!pool[p].next[i])        // 没有 → 分配新节点
            pool[p].next[i] = ++cnt;
        p = pool[p].next[i];         // 走到子节点
        ++pool[p].pass;
    }
    ++pool[p].end;
}

// 查完整单词出现次数
int search(const string& word) {
    int p = 1;
    for (char c : word) {
        int i = c - 'a';
        p = pool[p].next[i];
        if (!p) return 0;            // 断了
    }
    return pool[p].end;
}

// 查以 prefix 为前缀的单词数
int prefixNumber(const string& prefix) {
    int p = 1;
    for (char c : prefix) {
        int i = c - 'a';
        p = pool[p].next[i];
        if (!p) return 0;
    }
    return pool[p].pass;
}

// 删除(只减计数,不回收节点)
void erase(const string& word) {
    if (search(word) == 0) return;
    int p = 1;
    for (char c : word) {
        p = pool[p].next[c - 'a'];
        --pool[p].pass;
    }
    --pool[p].end;
}

// 多组测试用例时清空(只清用过的部分,别 memset 整个大数组)
void clear() {
    memset(pool, 0, sizeof(Node) * (cnt + 1));
    cnt = 1;
}





int main()
{
    return 0;
}