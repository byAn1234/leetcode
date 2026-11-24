#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
// //最大公约数
// int gcd(int a, int b){
//     return b == 0 ? a : gcd(b, a % b);
// }

// //最小公倍数
// int lcm(int a, int b){
//     return a / gcd(a, b) * b;
// }


//1979. 找出数组的最大公约数
class Solution {
public:
    //找公约数的算法 : 辗转相除法
    //这是数学中数论的相关内容
    int gcd(long a, long b){
        return b == 0 ? a : gcd(b, a%b);
    }
    int findGCD(vector<int>& nums) {
        if (nums.empty()) return 0;
        int mn = nums[0], mx = nums[0];

        for (int x : nums) {
            mn = min(mn, x);
            mx = max(mx, x);
        }
        return gcd(mx, mn);
    }
};

// 878. 第 N 个神奇数字
//容斥原理 + 二分查找
class Solution {
public:
    long gcd(int a, int b){
        return b == 0 ? a : gcd(b, a%b);
    }
    long lcm(int a, int b){
        return a / gcd(a, b) * b;
    }
    int nthMagicalNumber(int n, int a, int b) {
        unsigned long long ABlcm = lcm(a, b);
        unsigned long long  r = (long)n * min(a, b);
        for(unsigned long long l = 0, m = 0; l < r;){
            m = l + (r - l) / 2;
            if(m/a + m/b - m/ABlcm >= n){
                r = m;
            }else{
                l = m + 1;
            }
        }

        return r % 1000000007;
    }
};


//同余原理(数论内容)
//具体介绍略

int main()
{
    return 0;
}