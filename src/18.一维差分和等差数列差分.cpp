#include<iostream>
#include<vector>
using namespace std;

//1109. 航班预订统计
//一维差分(不支持边操作边查询)
class Solution {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int> ans(n);
        for(const vector<int> &v : bookings){
            int l = v[0] - 1;
            int r = v[1];
            int num = v[2];
            ans[l] += num;
            if(r < n) ans[r] -= num;
        }

        //求ans的前缀和
        for(int i = 1; i < n; ++i){
            ans[i] += ans[i - 1];
        }

        return ans;
    }
};

//洛谷P4231 三步必杀
void Numset(vector<long long> &ans, int l, int r, int s, int e, int N){
    if (l == r) {
        ans[l] += s;
        if (l + 1 < N) ans[l + 1] -= 2 * s;
        if (l + 2 < N) ans[l + 2] += s;
        return;
    }
    int d = (e - s) / (r - l);
    ans[l] += s;
    ans[l+1] += d-s;
    if(r+1 < N) ans[r+1] += -e-d;
    if(r+2 < N) ans[r+2] += e;
}

int main()
{   
    int N, M;
    cin >> N >> M;
    vector<long long> ans(N, 0);
    int l, r , s, e;
    for(int i = 0; i < M; ++i){
        cin >> l >> r >> s >> e;
        //l和r是 1base
        Numset(ans, l - 1, r - 1, s, e, N);
    }

    //进行两次前缀和
    for(int i = 0; i < 2; ++i){
        for(int j = 1; j < N; ++j){
            ans[j] += ans[j-1];
        }
    }

    long long maxNum = 0;
    long long ansNum = 0;
    for(long long &i : ans){
        maxNum = max(i, maxNum);
        ansNum ^= i;
    }
    cout << ansNum << " " << maxNum << "\n";
    return 0;
}



//一群人落水后求每个位置的水位高度
//洛谷P5026 Lycanthropy
const int N = 1e6 + 5;
//利用offset减少了复杂的边界判断
const int OFFSET = 4e4; // 偏移量，防止下标为负
int d[N << 1]; // 二阶差分数组

// 在二阶差分数组上，对区间 [l, r] 进行操作
// s: 区间起点的水位差值
// e: 区间终点的水位差值
// delta: 水位差值的变化率 (斜率)
void add(int l, int r, int s, int e, int delta) {
    d[l] += s;
    d[l + 1] += delta - s;
    d[r + 1] -= e + delta;
    d[r + 2] += e;
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    
    for (int i = 0; i < n; ++i) {
        int v, x;
        scanf("%d%d", &v, &x);
        x += OFFSET; // 将入水点平移到安全区域
        
        // 四次操作，对应四个线性变化的区间
        // 区间1: [x-3v+1, x-2v], 从0递增到v
        add(x - 3 * v + 1, x - 2 * v, 1, v, 1);
        // 区间2: [x-2v+1, x], 从v-1递减到-v
        add(x - 2 * v + 1, x, v - 1, -v, -1);
        // 区间3: [x+1, x+2v], 从-v+1递增到v
        add(x + 1, x + 2 * v, -v + 1, v, 1);
        // 区间4: [x+2v+1, x+3v-1], 从v-1递减到1
        add(x + 2 * v + 1, x + 3 * v - 1, v - 1, 1, -1);
    }
    
    // 两次前缀和，还原水位值
    for (int i = 1; i <= m + OFFSET + 3 * 10000; ++i) {
        d[i] += d[i - 1];
    }
    for (int i = 1; i <= m + OFFSET + 3 * 10000; ++i) {
        d[i] += d[i - 1];
    }
    
    // 输出，注意索引加上了偏移量
    for (int i = 1; i <= m; ++i) {
        printf("%d ", d[i + OFFSET]);
    }
    printf("\n");
    
    return 0;
}

