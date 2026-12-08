#include<iostream>
#include<vector>
#include<random>
#include<algorithm>
using namespace std;
int main()
{
    return 0;
}

//生成随机数
int randomInt(int lo, int hi) {
    static std::mt19937 gen(std::random_device{}());  // 只初始化一次
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(gen);
}

//75. 颜色分类(荷兰国旗问题)
class Solution {
public:
    void sortColors(vector<int>& nums) {
        int l = 0, r = nums.size() - 1;
        int lt = l - 1, gt = r + 1, i = l;
        int pivot  = 1;
        while(i < gt){
            if(nums[i] < pivot){
                swap(nums[i++], nums[++lt]);
            }else if(nums[i] > pivot){
                swap(nums[i], nums[--gt]);
            }else{
                ++i;
            }
        }
    }
};


//912. 排序数组
//用荷兰国旗优化过的快速排序(时间复杂度O(nlogn))
class Solution {
public:                         //lt小于区的最后一个位置  gt大于区的第一个位置
    void partition(vector<int> &nums, int l, int r, int &lt, int &gt){
        //取随机数
        int m = randomInt(l, r);
        lt = l - 1;
        gt = r + 1;
        int pivot = nums[m];
        int i = l;
        while(i < gt){
            if(nums[i] < pivot){    //如果小于随机数
                swap(nums[i], nums[++lt]);
                ++i;
            }else if(nums[i] > pivot){  //大于的话交换但不递增i
                swap(nums[i], nums[--gt]);//因为交换后的数字没有被检查
            }else{  //相等
                ++i;
            }
        }
    }

    void quickSort(vector<int> &nums, int l, int r){
        //递归终点
        if(l >= r) return;
        int lt, gt;
        //partition会修改边界
        partition(nums, l, r, lt, gt);
        //递归左右
        quickSort(nums, l, lt);
        quickSort(nums, gt, r);
    }

    vector<int> sortArray(vector<int>& nums) {
        int l = 0 ,r = nums.size() - 1;
        quickSort(nums, l, r);
        return nums;
    }
};

//215. 数组中的第K个最大元素 ⭐
//要求返回数组中第k个最大的元素
//改写随机快速排序来实现随机选择算法(时间复杂度O(n))
class Solution {
public:
    void partition2(vector<int> &nums, int l, int r, int &lt, int &gt){
        int m = randomInt(l, r);
        int pivot = nums[m];
        lt = l - 1;
        gt = r + 1;
        int i = l;
        while(i < gt){
            if(nums[i] < pivot){
                swap(nums[i], nums[++lt]);
                ++i;
            }else if(nums[i] > pivot){
                swap(nums[i], nums[--gt]);
            }else{
                ++i;
            }
        }
    }
    int quickSelect(vector<int> &nums, int l, int r, const int &target){
        if(l >= r){
            return nums[l];
        }
        int lt, gt;
        partition2(nums, l, r, lt, gt);
        
        int left = lt + 1, right = gt - 1;
        if(left <= target && target <= right){  //命中
            return nums[left];
        }

        if(target < left){  //在左边
            return quickSelect(nums, l, lt, target);
        }

        //在右边
        return quickSelect(nums, gt, r, target);
        
    }
    int findKthLargest(vector<int>& nums, int k) {
        int l = 0, r = nums.size() - 1;
        int target = (int)nums.size() - k;
        return quickSelect(nums, l, r, target);
        
    }
}; 
