#include<iostream>
#include<vector>
#include<unordered_map>
#include<map>
using namespace std;

//303. 区域和检索 - 数组不可变
class NumArray {
    vector<int> prefix;
public:
    NumArray(vector<int>& nums) : prefix(nums) {
        for (int i = 1; i < (int)prefix.size(); ++i) {
            prefix[i] += prefix[i - 1];
        }
    }

    int sumRange(int left, int right) {
        if (left == 0) return prefix[right];
        return prefix[right] - prefix[left - 1];
    }
};

//560.和为k的子数组个数
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> prefix;
        //无数字时, 0这个前缀和已经有一次了
        prefix[0] = 1;
        int n = nums.size();
        int ans = 0, sum = 0;
        for(int i = 0; i < n; ++i){
            sum += nums[i];
            ans += prefix[sum - k];
            ++prefix[sum];
        }

        return ans;
    }
};

//1124. 表现良好的最长时间段 ⭐
class Solution {
public:
    int longestWPI(vector<int>& hours) {
        int n = hours.size();
        int ans = 0, sum = 0;
        unordered_map<int, int> prefix;
        prefix[0] = -1;                       // 空前缀位置 -1

        for (int i = 0; i < n; ++i) {
            sum += (hours[i] > 8 ? 1 : -1);

            if (sum > 0) {
                ans = i + 1;                  // 从 0 到 i 全段都 > 0
            } else if (prefix.count(sum - 1)) {
                ans = max(ans, i - prefix[sum - 1]);   // 注意没有 +1
            }

            if (!prefix.count(sum))           // 只记录首次出现
                prefix[sum] = i;
        }
        return ans;
    }
};

//1590. 使数组和能被 P 整除
//返回要移除的子数组最短长度
//同余原理⭐
class Solution {
public:
    int minSubarray(vector<int>& nums, int p) {
        int n = nums.size();
        long long total = 0;
        for (int x : nums) total += x;

        int target = total % p;
        if (target == 0) return 0;

        int ans = n;                       // 最优解不会超过 n
        long long sum = 0;                 // 防溢出
        unordered_map<int, int> prefix;
        prefix[0] = -1;                    // 空前缀

        for (int i = 0; i < n; ++i) {
            sum += nums[i];
            int cur = sum % p;
            int need = ((cur - target) % p + p) % p;   // 修正负数

            auto it = prefix.find(need);
            if (it != prefix.end()) {
                ans = min(ans, i - it->second);         // 长度 = i - j
            }

            prefix[cur] = i;               // 覆盖：存最晚位置（求最短）
        }

        return ans == n ? -1 : ans;
    }
};


//1371. 每个元音包含偶数次的最长子字符串
//每个元音字母 'a'，'e'，'i'，'o'，'u'在子字符串中都恰好出现了偶数次。
//状态压缩（位掩码）+ 前缀异或
class Solution {
public:
    int findTheLongestSubstring(string s) {
        int status = 0;
        int ans = 0;
        int n = s.size();
        vector<int> pos(1<<5, -1);
        pos[0] = 0;
        for(int i = 0; i < n; ++i){
            char c = s[i];
            if(c == 'a') status ^= 1 << 0;
            else if(c == 'e') status ^= 1 << 1;
            else if(c == 'i') status ^= 1 << 2;
            else if(c == 'o') status ^= 1 << 3;
            else if(c == 'u') status ^= 1 << 4;

            //-1在计算机里是补码 : 	1111 1111
            if(~pos[status]){
                ans = max(ans, i + 1 - pos[status]);
            }else{
                pos[status] = i + 1;
            }
        }
        return ans;
    }
};


int main()
{
    return 0;
}