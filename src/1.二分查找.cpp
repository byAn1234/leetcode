#include<iostream>
#include<vector>
using namespace std;
//p704
//查找target
class Solution1 {
public:
    int search(vector<int>& nums, int target) {
        int l = 0, r = nums.size() -1;
        while (l <= r){
            int m = l + (r - l)/2;
            if(nums[m] > target){
                r = m - 1;
            }else if(nums[m] < target){
                l = m + 1;
            }else{
                return m;
            }
        }
        return -1;
        
    }
};

//35. 搜索插入位置
//查找第一个>=target的下标
class Solution2{
public:
    int searchInsert(vector<int>& nums, int target) {
        int l = 0, r = nums.size() - 1;
        while(l <= r){
            int m = l + (r - l)/2;
            if(nums[m] < target){
                l = m + 1;
            }else if(nums[m] >= target){
                r = m -1;//继续搜索更小
            }
        }
        return l;
    }
};


//162. 寻找峰值 ⭐
class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int l = 0, r = (int)nums.size() - 1;
        while (l < r) {
            int m = l + (r - l) / 2;
            if (nums[m] < nums[m + 1]) {
                l = m + 1;   // 上坡，峰值在右侧
            } else {
                r = m;       // 下坡，峰值在左侧（含 m）
            }
        }
        return l;
    }
};


int main()
{

    return 0;
}