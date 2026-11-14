#include<iostream>
#include<vector>
#include<string>
#include<bitset>
using namespace std;

//268. 丢失的数字
class Solution {
public:
    int missingNumber(vector<int>& nums) {
        //一个数字异或两次会变成0
        int n = nums.size();
        int ans = n;
        for (int i = 0; i < n; ++i) {
            ans ^= i;
            ans ^= nums[i];
        }
        return ans;
    }
};

//136. 只出现一次的数字
//用异或找只出现奇数次的数字
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;
        for(int i = 0; i < n; ++i){
            ans ^= nums[i];
        }
        return ans;
    }
};

//260. 只出现一次的数字 III

//有两个数字
// Brian Kernighan算法 (n &= n - 1;)
// 可以清除二进制里最后一个1
//变形: int lowbit = x & -x;
// 可以提取出二进制里最右侧的1

//这里通过最右侧的1 给两个数字分类
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        int n = nums.size();
        long num12 = 0, num1 = 0, num2 = 0;
        vector<int> ans;
        for(int i = 0; i < n; ++i){
            num12 ^= nums[i];
        }
        num12 &= -(num12);
        for(int i = 0; i < n; ++i){
            if(num12 & nums[i]){
                num1 ^= nums[i];
            }else{
                num2 ^= nums[i];
            }
        }

        ans.push_back(num1);
        ans.push_back(num2);
        return ans;
    }
};

//137. 只出现一次的数字 II
class Solution {
public:
    int findNum(vector<int>& nums, int m){
        unsigned int ans = 0;
        int cnts[32] = { 0 };
        for(int n : nums){
            for(int i = 0; i < 32; ++i){
                cnts[i] += (n >> i) & 1;
            }
        }

        for(int i = 0; i < 32; ++i){
            if(cnts[i] % m == 1){
                ans |= 1 << i;
            }
        }

        return ans;
    }
    int singleNumber(vector<int>& nums) {
        //力扣里的题目规定了出现3次
        //实际上m次情况这种方法都可以处理
        int ans = findNum(nums, 3);
        return ans;
    }
};

//231. 2 的幂
//判断一个数是不是2的x次方
// Brian Kernighan算法 (n &= n - 1;)
class Solution {
public:
    bool isPowerOfTwo(int n) {
        return n > 0 && (n &= (n-1)) == 0;
    }
};

//326. 3 的幂
//1162261467是int范围内最大的3次幂
class Solution {
public:
    bool isPowerOfThree(int n) {
        return n > 0 && 1162261467 % n == 0;
    }
};

//201. 数字范围按位与
//区间 [left, right] ，返回此区间内所有数字 按位与 的结果
//结果等价于等于：
//left 和 right 的二进制公共前缀，后面全部补 0。
class Solution {
public:
    int rangeBitwiseAnd(int left, int right) {
        while(left < right){
            right -= (right & -right);
        }
        return right;
    }
};

//190. 颠倒二进制位
//利用分治法
class Solution {
public:
    int reverseBits(int n) {
        //0101 == 0x5  (0x5是16进制)         1010 == 0xa
        n = (n >> 1 & 0x55555555) | (n << 1 & 0xaaaaaaaa);

        //0011 == 0x3                       1100 == 0xc
        n = (n >> 2 & 0x33333333) | (n << 2 & 0xcccccccc);

        //00001111 == 0x0f                   11110000 == 0xf0
        n = (n >> 4 & 0x0f0f0f0f) | (n << 4 & 0xf0f0f0f0);
        
        //0000000011111111 == 0x00ff
        n = (n >> 8 & 0x00ff00ff) | (n << 8 & 0xff00ff00);

        n = (n >> 16 & 0x0000ffff) | (n << 16 & 0xffff0000);
        
        return n;
    }
};


//461. 汉明距离
//两个整数之间的 汉明距离 指的是这两个数字对应二进制位不同的位置的数目。
//利用16进制, 逐步把不同的位数压缩成数字
class Solution {
public:
    int hammingDistance(int x, int y) {
        int ans = x ^ y;
        //0101 == 0x5  (0x5是16进制)
        ans = (ans >> 1 &0x55555555) + (ans &0x55555555);
        //0011 == 0x3
        ans = (ans >> 2 &0x33333333) + (ans &0x33333333);
        //00001111 == 0x0f
        ans = (ans >> 4 &0x0f0f0f0f) + (ans &0x0f0f0f0f);
        //0000000011111111 == 0x00ff
        ans = (ans >> 8 &0x00ff00ff) + (ans &0x00ff00ff);

        ans = (ans >> 16 &0x0000ffff) + (ans &0x0000ffff);

        return ans;

        //C++里也内置了这个函数
        //return __builtin_popcount(x ^ y);
    }
};


//位图
class Bitset {
private:
    vector<int> set;
    int m_size = 0;
    int m_n = 0;
    int m_nums = 0;
    bool m_isReverse = false;
public:
    Bitset(int size) {
        //(size+31) / 32是向上取整的除法
        this->m_size = size;
        m_n = (size+31) / 32;
        set.assign(m_n, 0);
    }
    
    void fix(int idx) {
        int w = idx / 32, b = idx % 32;
        if (!m_isReverse) {
            if (((set[w] >> b) & 1u) == 0) {
                set[w] |= (1u << b);
                ++m_nums;
            }
        } else {
            if (((set[w] >> b) & 1u) == 1) {
                set[w] &= ~(1u << b);
                ++m_nums;
            }
        }
    }
    
    void unfix(int idx) {
        int w = idx / 32, b = idx % 32;
        if (!m_isReverse) {
            if (((set[w] >> b) & 1u) == 1) {
                set[w] &= ~(1u << b);
                --m_nums;
            }
        } else {
            if (((set[w] >> b) & 1u) == 0) {
                set[w] |= (1u << b);
                --m_nums;
            }
        }
    }

    //反转每一位
    void flip() {
        if(m_isReverse){
            m_isReverse = false;
            m_nums = m_size - m_nums;
            return;
        }
        m_isReverse = true;
        m_nums = m_size - m_nums; 
    }
    //检查 Bitset 中 每一位 的值是否都是 1
    bool all() {
        return count() == m_size;
    }
    
    bool one() {
        return count() > 0;
    }
    
    int count() {
        return m_nums;
    }
    

    string toString() {
        string str;
        int bit = 0;
        for(int i = 0; i < m_size; ++i){
            bit = (set[i / 32] >> (i % 32)) & 1;
            if (m_isReverse) bit ^= 1;
            str += ('0' + bit);
        }
        return str;
    }
};

int main(){

    return 0;
}