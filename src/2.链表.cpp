#include<iostream>
using namespace std;

//206. 反转链表
//反转单链表

//Definition for singly-linked list.
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode *pre = nullptr, *nextNode = nullptr;
        while(head != nullptr){
            nextNode = head->next;
            head->next = pre;
            pre = head;
            head = nextNode;
        }
        return pre;
       
    }
};



//21. 合并两个有序链表
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        if(list1 == nullptr || list2 == nullptr)
            return list1 == nullptr ? list2 : list1;

        ListNode *head, *pre, *cur1, *cur2;
        head = list1->val <= list2->val ? list1 : list2;  // 选较小的头
        pre = head;
        cur1 = head->next;
        cur2 = (head == list1) ? list2 : list1;

        while(cur1 != nullptr && cur2 != nullptr){
            if(cur1->val <= cur2->val){
                pre->next = cur1;
                pre = cur1;              // 关键：移动 pre
                cur1 = cur1->next;
            }else{
                pre->next = cur2;
                pre = cur2;              // 关键：移动 pre
                cur2 = cur2->next;
            }
        }
        pre->next = (cur1 == nullptr) ? cur2 : cur1;

        return head;
    }
};

//2. 两数相加⭐
//哑节点（dummy node，也叫哨兵节点、sentinel node） 
//是一个不存实际数据、只用来占位的辅助节点。
//它本身不属于结果链表，它的 next 才指向结果链表的第一个真实节点。
//是栈上的对象，dummy.next 指向堆上 new 出来的真实节点。
//函数返回后, 哑节点自动销毁
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);          //哑节点(栈上的对象)，方便处理头
        ListNode* cur = &dummy;
        int carry = 0;

        while (l1 != nullptr || l2 != nullptr || carry != 0) {
            int sum = carry;
            if (l1 != nullptr) {
                sum += l1->val;
                l1 = l1->next;
            }
            if (l2 != nullptr) {
                sum += l2->val;
                l2 = l2->next;
            }

            carry = sum / 10;
            cur->next = new ListNode(sum % 10);
            cur = cur->next;
        }

        return dummy.next;
    }
};


//86. 分隔链表
class Solution {
public:
    ListNode* partition(ListNode* head, int x) {
        ListNode dummy1(0), dummy2(0);
        ListNode *cur1 = &dummy1, *cur2 = &dummy2;
        while(head != nullptr){
            if(head->val < x){
                cur1->next = head;
                cur1 = cur1->next;
            }else{
                cur2->next = head;
                cur2 = cur2->next;               
            }
            head = head->next;
        }

        //会有一种隐秘的情况会成环, 所以拼接前要写cur2->next = nullptr
        cur2->next = nullptr;    // 关键：切断大节点链的尾巴
        cur1->next = dummy2.next;
        return dummy1.next;
    }
};

int main()
{

    return 0;
}