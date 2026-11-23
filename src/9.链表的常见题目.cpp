#include<iostream>
#include<queue>
#include<stack>
#include<algorithm>
using namespace std;


//Definition for singly-linked list.
  struct ListNode {
      int val;
      ListNode *next;
      ListNode(int x) : val(x), next(NULL) {}
  };
 

//160. 相交链表
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        int ABminus = 0;
        bool AisShort = true;
        if(headA == nullptr || headB == nullptr) return nullptr;
        ListNode *aH = headA, *bH = headB;
        //统计AB的长度差值
        while(aH != nullptr || bH != nullptr){
            aH = aH->next;
            bH = bH->next;
            if(aH == nullptr){
                AisShort = true;
                while(bH != nullptr){
                    ++ABminus;
                    bH = bH->next;
                }
            }else if(bH == nullptr){
                AisShort = false;
                while(aH != nullptr){
                    ++ABminus;
                    aH = aH->next;
                }                
            }
        }

        ListNode *shortH, *longH;   
        if(AisShort){
            shortH = headA;
            longH = headB;
        }else{
            shortH = headB;
            longH = headA;
        }
        
        for(int i = 0; i < ABminus; ++i){
            longH = longH->next;
        }

        while(longH != shortH){
            longH = longH->next;
            shortH = shortH->next;
        }

        return shortH;

    }
};

//更精简的写法: 双指针法
// 指针 a：走完 A（a+c） → 跳到 B 头 → 走 b 步 → 到达交点
//        总共 = a + c + b 步
// 指针 b：走完 B（b+c） → 跳到 A 头 → 走 a 步 → 到达交点
//        总共 = b + c + a 步
// 两个指针的总步数完全相等 = a + b + c，
// 而且每一步都是同步前进（一次各走一格），
// 所以它们必然在同一步到达交点（a == b，循环结束）。
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        ListNode *a = headA, *b = headB;
        while (a != b) {
            a = a ? a->next : headB;
            b = b ? b->next : headA;
        }
        return a;
    }
};


// 142. 环形链表 II
// 返回第一个入环节点
// 快慢指针法

//方法成立的证明:
// head 到环入口距离 = a
// 环入口到相遇点距离 = b（沿环前进方向）
// 环长 = L
// 慢指针每次 1 步，快指针每次 2 步。相遇时：
// text
// 慢指针走了：a + b
// 快指针走了：2(a + b)
// 快指针比慢指针多走了一个环长的整数倍：
// 2(a+b) - (a+b) = a + b = nL      （n 为正整数）
// 变形得到关键等式：
// a = nL - b = (n-1)L + (L - b)
// 这意味着什么？
// 从 head 走 a 步 → 到达环入口。
// 从相遇点走 a 步 → 先走 L-b 步到环入口，再绕 (n-1) 整圈回到环入口。
// 两边同时出发、同速走 a 步，必然同时到达环入口

class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {              // 第一次相遇
                slow = head;
                while (slow != fast) {       // 同步走到环入口
                    slow = slow->next;
                    fast = fast->next;
                }
                return slow;
            }
        }
        return nullptr;
    }
};

//25. K 个一组翻转链表 ⭐
//给你链表的头节点 head,每 k 个节点一组进行翻转,返回修改后的链表。
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (head == nullptr || k <= 1) return head;

        ListNode* newHead = head;
        ListNode* prevTail = nullptr; // 上一组反转后的尾节点
        bool first = true;

        while (head != nullptr) {
            // 检查剩余节点是否至少有 k 个
            ListNode* temp = head;
            for (int i = 0; i < k; ++i) {
                if (temp == nullptr) {
                    return newHead; // 不足 k 个，剩余部分保持原样
                }
                temp = temp->next;
            }

            ListNode* oldHead = head; // 当前组原头，反转后变成当前组尾
            ListNode* pre = nullptr;
            ListNode* cur = head;
            ListNode* nextNode = nullptr;

            // 反转当前组 k 个节点
            for (int i = 0; i < k; ++i) {
                nextNode = cur->next;
                cur->next = pre;
                pre = cur;
                cur = nextNode;
            }

            // pre 是当前组新头，cur 是下一组原头
            if (first) {
                newHead = pre;
                first = false;
            } else {
                prevTail->next = pre;
            }

            // 当前组尾接下一组
            oldHead->next = cur;

            // 更新上一组尾
            prevTail = oldHead;
            head = cur;
        }

        return newHead;
    }
};

// 234. 回文链表
//快慢指针找中点
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        if (head == nullptr || head->next == nullptr) return true;

        // 找中点，prev 用于记录 slow 的前一个节点
        ListNode* slow = head;
        ListNode* fast = head;
        ListNode* prev = nullptr;

        while (fast != nullptr && fast->next != nullptr) {
            prev = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        // 切断后半段
        ListNode* secondHead;
        if (fast != nullptr) {
            // 奇数：slow 是中间节点，后半段从 slow->next 开始
            secondHead = slow->next;
            slow->next = nullptr;
        } else {
            // 偶数：slow 是后半段第一个，切断 prev->next
            secondHead = slow;
            prev->next = nullptr;
        }

        // 反转后半段
        ListNode* pre = nullptr;
        ListNode* cur = secondHead;
        while (cur != nullptr) {
            ListNode* nextNode = cur->next;
            cur->next = pre;
            pre = cur;
            cur = nextNode;
        }

        // 比较
        ListNode* p1 = head;
        ListNode* p2 = pre;
        bool ans = true;
        while (p2 != nullptr) {
            if (p1->val != p2->val) {
                ans = false;
                break;
            }
            p1 = p1->next;
            p2 = p2->next;
        }

        // 恢复（可选）：把 pre 再反转回去
        ListNode* rPre = nullptr;
        ListNode* rCur = pre;
        while (rCur != nullptr) {
            ListNode* nextNode = rCur->next;
            rCur->next = rPre;
            rPre = rCur;
            rCur = nextNode;
        }
        if (fast != nullptr) {
            slow->next = rPre;
        } else {
            prev->next = rPre;
        }

        return ans;
    }
};


//148. 排序链表
//时间复杂度O(nlogn), 空间复杂度O(1), 完成对链表的排序
//利用归并排序
//递归版本
class Solution {
public:
    //归并
    ListNode *ListMerge(ListNode *head1, ListNode *head2){
        ListNode dummy(0);
        ListNode *head = &dummy;
        while(head1 != nullptr && head2 != nullptr){
            if(head1->val < head2->val){
                head->next = head1;
                head = head1;
                head1 = head1->next;
            }else{
                head->next = head2;
                head = head2;
                head2 = head2->next;                
            }
        }
        if(head1 != nullptr) head->next = head1;
        if(head2 != nullptr) head->next = head2;
        return dummy.next;
    }

    ListNode* sortList(ListNode* head) {
        if(head == nullptr) return nullptr;
        if(head->next == nullptr) return head;

        ListNode *fast = head->next, *slow = head;
        
        //切链表
        while(fast != nullptr && fast->next != nullptr){
            fast = fast->next->next;
            slow = slow->next;
        }

        ListNode *head1 = head, *head2 = slow->next;
        slow->next = nullptr;
        head1 = sortList(head1);
        head2 = sortList(head2);
        return ListMerge(head1, head2);

    }
};

//非递归版本
class Solution {
public:
    ListNode* ListMerge(ListNode* head1, ListNode* head2) {
        ListNode dummy(0);
        ListNode* cur = &dummy;
        while (head1 && head2) {
            if (head1->val < head2->val) {
                cur->next = head1;
                head1 = head1->next;
            } else {
                cur->next = head2;
                head2 = head2->next;
            }
            cur = cur->next;
        }
        cur->next = head1 ? head1 : head2;
        return dummy.next;
    }

    // 从 cur 开始切下 n 个节点，返回「切掉之后剩余部分」的头
    ListNode* split(ListNode* cur, int n) {
        if (!cur) return nullptr;
        for (int i = 1; i < n && cur->next; ++i) cur = cur->next;
        ListNode* rest = cur->next;
        cur->next = nullptr;   // 切断
        return rest;
    }

    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;

        // 1. 求链表长度
        int n = 0;
        for (ListNode* p = head; p; p = p->next) ++n;

        ListNode dummy(0);
        dummy.next = head;

        // 2. 自底向上：step = 1, 2, 4, ...
        for (int step = 1; step < n; step *= 2) {
            ListNode* tail = &dummy;       // 上一段合并结果的尾巴
            ListNode* cur  = dummy.next;   // 本轮扫描起点

            while (cur) {
                ListNode* h1  = cur;                 // 第一段
                ListNode* h2  = split(h1, step);     // 第二段起点
                cur = split(h2, step);     // 下一轮起点

                tail->next = ListMerge(h1, h2);      // 接到结果链上
                while (tail->next) tail = tail->next; // tail 挪到合并后的末尾
            }
        }

        return dummy.next;
    }
};
int main()
{

    return 0;
}