#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>

using namespace std;
int main()
{
    return 0;
}

//912. 排序数组
//堆排序
class Solution {

    // i位置的数，向上调整大根堆
    void heapInsert(vector<int>& nums, int i){
        //如果这个位置i, 比上面的位置(i-1)/2大就交换
        while(nums[i] > nums[(i-1)/2]){
            swap(nums[i], nums[(i-1)/2]);
            i = (i - 1)/2; //更新i, 向下走
        }
    }

	// i位置的数，向下调整大根堆
	// 当前堆的大小为size
    void heapify(vector<int>& nums, int i, int size){
        while(i * 2 + 1 < size){
            int l = i*2+1, r = i*2+2;
            int best = (r < size && nums[r] > nums[l]) ? r : l;
            //i位置小于孩子中更大的那个
            if(nums[i] < nums[best]){
                swap(nums[i], nums[best]);
                i = best;   //更新i
            }else{  //i位置大于等于两个孩子
                break;
            }
        }
    }

    //自顶向下构建堆
    // 从顶到底建立大根堆，O(n * logn)
	// 依次弹出堆内最大值并排好序，O(n * logn)
	// 整体时间复杂度O(n * logn)
    void heapSort1(vector<int>& nums){
        int size = 0, n = nums.size();
        for(int i = 0; i < n; ++i){
            heapInsert(nums, i);
        }

        size = n;
        while(size > 1){
            swap(nums[0], nums[--size]);    // 1. 把堆顶（最大值）换到当前堆的末尾，并把堆大小减 1
            heapify(nums, 0, size);         // 2. 从根节点开始"下沉"，恢复堆的性质
        }
    }

    // 从底到顶建立大根堆，O(n)效率更高
	// 依次弹出堆内最大值并排好序，O(n * logn)
	// 整体时间复杂度O(n * logn)
    void heapSort2(vector<int> &nums){
        int size = 0, n = nums.size();
        // 最后一个非叶子节点下标为 n/2 - 1
        for(int i = n/2 - 1; i >= 0; --i){//注意这里的i
            heapify(nums, i, n);
        }

        size = n;
        while(size > 1){
            swap(nums[0], nums[--size]);
            heapify(nums, 0, size);
        }
    }
public:
     vector<int> sortArray(vector<int>& nums) {
        //heapSort1(nums);
        heapSort2(nums);
        return nums;
    }
};

//用堆解决
//1.用C++自带的priority_queue
//LCR 078. 合并 K 个升序链表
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

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        ListNode dummy(0);
        ListNode *cur = &dummy;
        auto cmp = [](ListNode *l1, ListNode *l2){
            return l1->val > l2->val;
        };
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> heap;
        for(ListNode *l : lists){
            if(l) heap.push(l);
        }

        while(!heap.empty()){
            cur->next = heap.top();
            cur = cur->next;
            heap.pop();
            if(cur->next != nullptr){
                heap.push(cur->next);
            }
        }

        return dummy.next;
    }
};


//自己手搓小根堆
class Solution {
public:
    void heapify(vector<ListNode*> &heap, int i ,int size){
        while(i * 2 + 1 < size){
            int l = i * 2 + 1, r = i * 2 + 2;
            int small = (r < size && heap[r]->val < heap[l]->val) ? r : l;
            if(heap[i]->val > heap[small]->val){
                //交换
                swap(heap[i], heap[small]);
                //更新
                i = small;
            }else{
                break;
            }
        }
    }

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        ListNode dummy(0);
        ListNode *cur = &dummy;
        vector<ListNode*> heap;
        for(ListNode *l : lists){
            //过滤空链表
            if(l != nullptr){
                heap.push_back(l);
            }
        }
        //这里n应该用heap而不是lists, 因为lists中的空链表也算大小
        int n = heap.size();

        for(int i = n/2 - 1; i >= 0; --i){
            heapify(heap, i, n);
        }

        while(n > 0){
            cur->next = heap[0];
            cur = cur->next;
            if(cur->next != nullptr){
                heap[0] = cur->next;
                heapify(heap, 0, n);
            }else{
                --n;
                if (n > 0) {
                    heap[0] = heap[n];
                    heapify(heap, 0, n);
                }
            }

        }

        return dummy.next;
    }
};

//2406. 将区间分为最少组数
class Solution {
public:
    //建小根堆
    void heapify(vector<int> &nums, int i, int size){
        while(i*2+1 < size){
            int l = i*2+1, r = i*2+2;
            int small = (r < size && nums[r] < nums[l]) ? r : l;
            if(nums[i] > nums[small]){
                swap(nums[i], nums[small]);
                //更新i
                i = small;
            }else{
                break;
            }
        }
    }

    void heapInsert(vector<int> &nums, int i){
        while(i > 0){
            if(nums[i] < nums[(i-1)/2]){
                swap(nums[i], nums[(i-1)/2]);
                i = (i-1)/2;
            }else{
                break;
            }
        }
    }

    int popMin(vector<int>& heap) {
        int res = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        
        if (!heap.empty()) {
            heapify(heap, 0, heap.size());
        }
        
        return res;
    }
    int minGroups(vector<vector<int>> &intervals) {
        sort(intervals.begin(), intervals.end());
        int n = intervals.size();
        int ans = 0;
        vector<int> heap;

        //贪心算法
        for(vector<int> interval : intervals){
            int left = interval[0], right = interval[1];
            if(!heap.empty() && heap[0] <  left){
                popMin(heap);
            }
            heapInsert(heap, right);
        }

        return heap.size();
    }
};

//2208. 将数组和减半的最少操作次数
class Solution {
public:
    int halveArray(vector<int>& nums) {
        priority_queue<long double> pq;
        long double sum = 0;

        for (int x : nums) {
            pq.push(x);
            sum += x;
        }

        long double target = sum / 2.0L;
        int ans = 0;

        while (sum > target) {
            long double x = pq.top();
            pq.pop();

            x /= 2.0L;
            sum -= x;

            pq.push(x);
            ++ans;
        }

        return ans;
    }
};