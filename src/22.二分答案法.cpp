#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

// 875. 爱吃香蕉的珂珂
//返回她可以在 h 小时 内 吃掉所有香蕉的 最小 速度 k（k 为整数）。
class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int r = INT_MIN , l = 1;
        for(int i : piles){
            r = max(r, i);
        }
        auto check = [&](int k){
            int T = 0;
            for(int i : piles){
                T += (i + k - 1)/k;     //向上取整
            }
            if(T <= h) return true;
            return false;
        };

        while(l < r){
            int m = l + (r - l)/2;
            if(check(m)){
                r = m;
            }else{
                l = m + 1;
            }
        }
        return l;
    }
};

//410. 分割数组的最大值(画匠问题)
class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        int r = 0, l = 0, n = nums.size();
        for(int &i : nums){
            r += i;
        }
        auto check = [&](int num){
            int parts = 1, sum = 0;
            for(int i = 0; i < n; ++i){
                if(nums[i] > num) return false;
        
                if(sum + nums[i] <= num){
                    sum += nums[i]; 
                }else{
                    ++parts;
                    sum = nums[i];
                }
            }
            
            return parts <= k;
        };

        while(l < r){
            int m = l + (r - l)/2;
            if(!check(m)){
                l = m + 1;
            }else{
                r = m;
            }
        }

        return l;
    }
};

//719. 找出第 K 小的数对距离
class Solution {
public:
    int smallestDistancePair(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());

        int n = nums.size();
        int l = 0, r = nums.back() - nums.front();

        auto check = [&](int num){
            //滑动窗口统计符合的数对
            int cnt = 0, diff = 0;
            int left = 0;
            for(int right = 0; right < n; ++right){
                diff = nums[right] - nums[left];
                while(diff > num){
                    ++left;
                    diff = nums[right] - nums[left];
                }
                cnt += right - left;
            }
            return cnt >= k;
        };

        while(l < r){
            int m = l + (r - l)/2;
            if(!check(m)){
                l = m + 1;
            }else{
                r = m;
            }
        }
        return l;
    }
};

//2141. 同时运行 N 台电脑的最长时间
//二分
class Solution {
public:
    long long maxRunTime(int n, vector<int>& batteries) {
        int s = batteries.size();
        long long l = 0, r = 0;
        for(int &i : batteries){
            r += i;
        }
        r = r / n + 1;

        auto check = [&](long long t){
            long long need = t * n, total = 0;
            for(int &i : batteries){
                total += min(t, (long long)i);
            }
            if(total >= need) return true;
            return false;
        };

        while(l < r){
            long long m = l + (r - l + 1) / 2; // 向上取整
            if(check(m)){
                l = m;       // m 可行，尝试更大
            }else{
                r = m - 1;   // m 不可行，缩小
            }
        }
        return l;
    }
};

//用最小堆模拟模拟

int main()
{
    return 0;
}