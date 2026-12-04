#include<iostream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<cstring>
using namespace std;
//209. 长度最小的子数组
//满足其总和大于等于 target 的长度最小的 子数组 
class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size();
        int ans = INT_MAX;
        int sum = 0;
        int l = 0;

        for (int r = 0; r < n; ++r) {
            sum += nums[r];
            while (sum >= target) {
                ans = min(ans, r - l + 1);
                sum -= nums[l];
                ++l;
            }
        }

        return ans == INT_MAX ? 0 : ans;
    }
};

//3. 无重复字符的最长子串
//不含有重复字符的 最长 子串 的长度。
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> seen(256, 0);
        int l = 0, ans = 0;

        for(int r = 0; r < s.size(); ++r){
            while(seen[s[r]]){
                seen[s[l]] = 0;
                ++l;
            }
            seen[s[r]] = 1;
            ans = max(ans, r - l + 1);
        }

        return ans;
    }
};

//76. 最小覆盖子串
//返回 s 中的 最短窗口 子串，使得该子串包含 t 中的每一个字符（包括重复字符）
class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> need;
        int debt = t.size();
        int l = 0, minSize = INT_MAX;
        string ans;
        for(int i = 0; i < t.size(); ++i){
            need[t[i]]++;
        }

        for(int r = 0; r < s.size(); ++r){
            if(need.find(s[r]) != need.end()){
                if(need[s[r]] > 0) --debt;
                --need[s[r]];
            }

            if(debt == 0){
                while(need.find(s[l]) == need.end() || need[s[l]] < 0){
                    if(need.count(s[l])){
                        ++need[s[l]];
                    }
                    ++l;
                }
                
                if(minSize > r - l + 1){
                    minSize = r - l + 1;
                    ans = string(s.begin()+l, s.begin()+r+1);
                }
            }
        }

        return ans;
    }
};

//134. 加油站
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int ans = 0;
        int n = gas.size();
        int sum = 0 , cur = 0, d = 0;

        for(int i = 0; i < n; ++i){
            d = gas[i] - cost[i];
            sum += d;
            cur += d;
            if(cur < 0){
                cur = 0;
                ans = i + 1;
            }
        }
        if(sum < 0) return -1;
        return ans;
    }
};

//1234. 替换子串得到平衡字符串
//自己写的
class Solution {
public:
    int balancedString(string s) {
        int n = s.size();
        int ans = INT_MAX;
        int l = 0;
        vector<int> nums(256);

        for(int i = 0; i < n; ++i){
            nums[s[i]]++;
        }
        if(check(nums, n, 0)) return 0;

        for(int r = 0; r < n; ++r){
            --nums[s[r]];
            if(check(nums, n, r - l + 1)){
                ans = min(ans, r - l + 1);
            }

            while(l < r && nums[s[l]] < n/4){
                ++nums[s[l]];
                ++l;
                if(check(nums, n, r - l + 1))
                    ans = min(ans, r - l + 1);
            }

        }

        return ans;
    }

    bool check(vector<int> &nums, int &n, int len){
        int sum = 0;
        sum += n/4 - nums['Q'];
        sum += n/4 - nums['W'];
        sum += n/4 - nums['E'];
        sum += n/4 - nums['R'];
        if(nums['Q'] <= n/4 && nums['W'] <=n/4 
            && nums['E'] <= n/4 && nums['R'] <= n/4 && len == sum){
                return true;
        }
        return false;
    }
};

//标准写法:
//窗口合法时才收缩
class Solution {
public:
    int balancedString(string s) {
        int n = s.size();
        vector<int> cnt(256);
        for (char c : s) cnt[c]++;

        int target = n / 4;
        auto ok = [&]() {
            return cnt['Q'] <= target && cnt['W'] <= target
                && cnt['E'] <= target && cnt['R'] <= target;
        };

        if (ok()) return 0;

        int ans = INT_MAX;
        int l = 0;
        for (int r = 0; r < n; ++r) {
            --cnt[s[r]];                // s[r] 移入待替换窗口
            while (l <= r && ok()) {    // 窗口外全部 <= target，合法
                ans = min(ans, r - l + 1);
                ++cnt[s[l]];            // 尝试把 s[l] 移出窗口
                ++l;
            }
        }
        return ans;
    }
};

// 992. K 个不同整数的子数组
class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        //转化成不超过k个数的数组减去不超过k-1个数的数组
        return lessK(nums, k) - lessK(nums, k-1);
    }
    int lessK(const vector<int> &nums, int k){
        int l = 0, n = nums.size(), window = 0;
        int ans = 0;
        vector<int> seen(n+1);
        for(int r = 0; r < n; ++r){
            if(seen[nums[r]] == 0) ++window;
            ++seen[nums[r]];
            
            while(window > k){
                if(seen[nums[l]] == 1){
                    --window;
                }
                --seen[nums[l]];
                ++l;
            }
            
            ans += r - l + 1;
        }
        return ans;
    }
};

//395. 至少有 K 个重复字符的最长子串
// 每次要求子串必须含有 require 种字符，每种字符都必须 >= k 次
class Solution {
public:
    int longestSubstring(string str, int k) {
        int n = str.size();
        int cnts[256];
        int ans = 0;

        for (int require = 1; require <= 26; require++) {
            memset(cnts, 0, sizeof(cnts));
            // collect : 窗口中一共收集到的种类数
            // satisfy : 窗口中达标的种类数(次数>=k)
            for (int l = 0, r = 0, collect = 0, satisfy = 0; r < n; r++) {
                cnts[(unsigned char)str[r]]++;
                if (cnts[(unsigned char)str[r]] == 1) collect++;
                if (cnts[(unsigned char)str[r]] == k) satisfy++;

                // l....r 种类超了！l位置的字符，窗口中吐出来！
                while (collect > require) {
                    if (cnts[(unsigned char)str[l]] == 1) collect--;
                    if (cnts[(unsigned char)str[l]] == k) satisfy--;
                    cnts[(unsigned char)str[l++]]--;
                }
                // l.....r : 以r结尾、种类数不超的最大长度
                if (satisfy == require) {
                    ans = max(ans, r - l + 1);
                }
            }
        }
        return ans;
    }
};


int main(){
    return 0;
}