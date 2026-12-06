#include<iostream>
#include<vector>
#include<algorithm>
#include<cmath>
using namespace std;

//922. 按奇偶排序数组 II
class Solution {
public:
    vector<int> sortArrayByParityII(vector<int>& nums) {
        int odd = 1, even = 0;
        int n = nums.size();
        while(odd < n && even < n){
            if(nums[odd] % 2 == 1)   odd += 2;
            if(nums[even] % 2 == 0)   even += 2;
            if(odd < n && even < n)swap(nums[odd], nums[even]);
        }
        return nums;
    }
};

//287. 寻找重复数
//快慢指针
//根据数组i位置存的数字走, 重复的数字处一定会成环
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int fast = 0, slow = 0;
        fast = nums[fast];
        fast = nums[fast];
        slow = nums[slow];
        while(nums[fast] != nums[slow]){
            fast = nums[fast];
            fast = nums[fast];
            slow = nums[slow];
        }
        fast = 0;
        while(nums[fast] != nums[slow]){
            fast = nums[fast];
            slow = nums[slow];
        }

        return nums[slow];
    }
};

//42. 接雨水
class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        int m1 = height[0], m2 = height[n - 1];
        //维护两个数组, 记录i位置左右两边最高的高度
        vector<int> lMax(n);
        vector<int> rMax(n);
        for(int i = 1; i < n; ++i){
            lMax[i] = m1;
            rMax[n-1-i] = m2;
            if(height[i] > m1) m1 = height[i];
            if(height[n-1-i] > m2) m2 = height[n-1-i];
        }

        //计算每个位置上方能有多少水
        int sum = 0, num = 0;
        for(int i = 1; i < n - 1; ++i){
            if(height[i] >= lMax[i] || height[i] >= rMax[i]) continue;
            sum += min(lMax[i], rMax[i]) - height[i];
        }
        return sum;
    }
};

//利用单调性, 用双指针优化版本的接雨水
class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        int l = 1, r = n - 2, lm = height[0], rm = height[n-1];
        int sum = 0;
        while(l < r){
            if(lm <= rm && height[l] < lm) {
                sum += lm - height[l];
                ++l;
            }
            if(lm >= rm && height[r] < rm) {
                sum += rm - height[r];
                --r;
            }
            if(height[l] >= lm){
                lm = height[l];
                ++l;
            }
            if(height[r] >= rm) {
                rm = height[r];
                --r;
            }

        }
        //最后处理左右指针指向同一个地方
        if(l == r){
            if(height[l] < lm && height[r] < rm){
                sum += min(lm, rm) - height[l];
            }
        }

        return sum;
    }
};


//881. 救生艇
//返回载所有人所需的最小船数
class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        int n = people.size();
        int l = 0, r = n - 1, ans = 0;
        sort(people.begin(), people.end());
        while(l < r){
            if(people[l] + people[r] <= limit){
                ++ans, ++l, --r;
            }else{
                ++ans, --r;
            }
        }

        if(l == r) ++ans;
        return ans;
    }
};

//11. 盛最多水的容器
class Solution {
public:
    int maxArea(vector<int>& height) {
        int n = height.size();
        int l = 0, r = n - 1, ans = 0;
        while(l < r){
            ans = max(ans, min(height[l], height[r])*(r-l));
            if(height[l] <= height[r]){
                ++l;
            }else{
                --r;
            }
        }
        return ans;
    }
};

//475. 供暖器
//二分答案法
class Solution {
public:
    int findRadius(vector<int>& houses, vector<int>& heaters) {
        sort(houses.begin(), houses.end());
        sort(heaters.begin(), heaters.end());

        int n1 = houses.size(), n2 = heaters.size();
        int r = max(houses.back(), heaters.back()) - min(houses.front(), heaters.front()) + 1;
        int l = 0;

        auto check = [&](int num) {
            int j = 0;
            for (int i = 0; i < n2 && j < n1; ++i) {
                int left = heaters[i] - num;
                int right = heaters[i] + num;

                if (houses[j] < left) return false;

                while (j < n1 && houses[j] <= right) {
                    ++j;
                }
            }
            return j == n1;
        };

        while (l < r) {
            int m = l + (r - l) / 2;
            if (!check(m)) {
                l = m + 1;
            } else {
                r = m;
            }
        }
        return l;
    }
};

//双指针法
class Solution {
public:
    int findRadius(vector<int>& houses, vector<int>& heaters) {
        sort(houses.begin(), houses.end());
        sort(heaters.begin(), heaters.end());

        int n1 = houses.size(), n2 = heaters.size();
        int ans = 0;
        int ht = 0;

        for (int i = 0; i < n1; ++i) {
            // 找到离 houses[i] 最近的供暖器
            while (ht + 1 < n2 && 
                abs(houses[i] - heaters[ht]) >= abs(houses[i] - heaters[ht + 1])) {
                ++ht;
            }
            ans = max(ans, abs(houses[i] - heaters[ht]));
        }

        return ans;
    }
};

//41. 缺失的第一个正数
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();
        // 第一段：循环归位（原地哈希）
        for (int i = 0; i < n; ++i) {
            while (nums[i] > 0 && nums[i] <= n && nums[nums[i]-1] != nums[i]) {
                swap(nums[i], nums[nums[i]-1]);
            }
        }
        // 第二段：扫描找第一个不匹配
        for (int i = 0; i < n; ++i) {
            if (nums[i] != i + 1) return i + 1;
        }
        return n + 1;
    }
};

int main()
{
    return 0;
}