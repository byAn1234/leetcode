#include<iostream>
#include<vector>
#include<stack>
#include<map>
#include<functional>
#include <cctype>
using namespace std;
//表达式求值 ⭐
//整数计算器，支持加减乘三种运算和括号
//递归下降 + 双栈
class Solution {
public:
    int solve(string s) {
        int n = s.size();
        int idx = 0;

        function<int()> parseExpr = [&]() -> int {
            stack<long long> nums;
            stack<char> ops;

            auto apply = [&]() {
                long long b = nums.top(); nums.pop();
                long long a = nums.top(); nums.pop();
                char op = ops.top(); ops.pop();
                if (op == '+') nums.push(a + b);
                else if (op == '-') nums.push(a - b);
                else if (op == '*') nums.push(a * b);
                else if (op == '/') nums.push(a / b);
            };

            auto priority = [](char op) {
                return (op == '*' || op == '/') ? 2 : 1;
            };

            while (idx < n) {
                char c = s[idx];

                if (c == ' ') { ++idx; continue; }

                if (c == ')') { ++idx; break; }  // 遇到右括号，当前层结束

                if (c == '(') {
                    ++idx;
                    int val = parseExpr();       // 递归解析括号内
                    nums.push(val);
                    continue;
                }

                if (isdigit(c)) {
                    long long num = 0;
                    while (idx < n && isdigit(s[idx])) {
                        num = num * 10 + (s[idx] - '0');
                        ++idx;
                    }
                    nums.push(num);
                    continue;
                }

                // 运算符：先弹出所有优先级 >= 当前的
                while (!ops.empty() && priority(ops.top()) >= priority(c)) {
                    apply();
                }
                ops.push(c);
                ++idx;
            }

            while (!ops.empty()) apply();
            return (int)nums.top();
        };

        return parseExpr();
    }
};

//394. 字符串解码⭐
//示例:
//输入：s = "3[a2[c]]"
//输出："accaccacc"
class Solution {
public:
    string decodeString(string s) {
        int n = s.size();
        int idx = 0;

        function<string()> decode = [&]() -> string {
            string str;
            while (idx < n) {
                char c = s[idx];

                if (c == ']') {              // 右括号：返回
                    ++idx;
                    break;
                }
                else if (isdigit(c)) {        // 数字：解析 → 跳 '[' → 递归一次 → 重复
                    int num = 0;
                    while (idx < n && isdigit(s[idx])) {
                        num = num * 10 + (s[idx] - '0');
                        ++idx;
                    }
                    ++idx;                    // 主动跳过 '['，递归从括号内开始
                    string inner = decode();
                    for (int i = 0; i < num; ++i) str += inner;
                }
                else {                        // 字母：直接拼
                    str += c;
                    ++idx;
                }
            }
            return str;
        };

        return decode();
    }
};

//726. 原子的数量⭐
//给你一个字符串化学式 formula, 返回每种原子的数量
class Solution {
public:
    string countOfAtoms(string formula) {
        int n = formula.size();
        int idx = 0;

        function<map<string,int>()> parse = [&]() -> map<string, int> {
            map<string, int> m;
            while (idx < n) {
                char c = formula[idx];

                if (c == '(') {
                    ++idx;
                    map<string, int> inner = parse();   // 递归拿括号内
                    ++idx;                              // 跳过 ')'
                    int num = 0;
                    while (idx < n && isdigit(formula[idx])) {
                        num = num * 10 + (formula[idx] - '0');
                        ++idx;
                    }
                    if (num == 0) num = 1;              // 默认 1
                    //结构化绑定C++17        
                    for (auto& [atom, cnt] : inner)
                        m[atom] += cnt * num;           // 乘倍数后合并
                }
                else if (c == ')') {                    //子层递归 parse() 自己的出口
                    break;                              // 交给上层处理 ')'
                }
                else if (isupper(c)) {
                    string atom(1, c);                  //单字符转字符串
                    ++idx;
                    while (idx < n && islower(formula[idx])) {
                        atom += formula[idx];
                        ++idx;
                    }
                    int num = 0;
                    while (idx < n && isdigit(formula[idx])) {
                        num = num * 10 + (formula[idx] - '0');
                        ++idx;
                    }
                    if (num == 0) num = 1;              
                    m[atom] += num;                     
                }
                else {
                    ++idx;
                }
            }
            return m;
        };

        map<string, int> res = parse();
        string ans;
        for (auto& [atom, cnt] : res) {
            ans += atom;
            if (cnt > 1) ans += to_string(cnt);         //1 不输出
        }
        return ans;
    }
};


int main()
{

    return 0;
}