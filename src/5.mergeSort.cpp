#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

//归并
void merge(vector<int> &nums, int l, int m, int r){

    vector<int> temp(r - l + 1);
    int k = 0, i = l, j = m + 1;
    while(i <= m && j <= r){
        if(nums[i] < nums[j]){
            temp[k++] = nums[i++];
        }else{
            temp[k++] = nums[j++];
        }
    }
    while(i <= m) temp[k++] = nums[i++];
    while(j <= r) temp[k++] = nums[j++];

    //拷贝
    for(int n = 0; n < k; ++n){
        nums[l + n] = temp[n];
    }
}

//归并排序
void mergeSort(vector<int> &nums, int l, int r){

    //递归结束条件
    if(l >= r) return;
    int m = l + (r - l)/2;
    mergeSort(nums, l, m);
    mergeSort(nums, m+1, r);
    merge(nums, l, m, r);
}

int main()
{
    int N, num;
    cin >> N;
    vector<int> nums(N);
    for(int i = 0; i < N; ++i){
        cin >> num;
        nums[i] = num;
    } 

    int l = 0, r = nums.size() - 1;
    mergeSort(nums, l, r);
    
    for(int a : nums){
        cout << a << " ";
    }

    return 0;
}

//归并分治
//493. 翻转对
class Solution {
    void mergeAndCount(vector<int> &nums, vector<int> &temp,int l, int m, int r, int &ans){
        int i = l, j = m + 1, k = 0;
        //统计
        while(i <= m && j <= r){
            //统计左右两边
            if((long long)nums[i] > 2LL * nums[j]){
                ans += (m - i + 1);
                ++j;
            }else{
                ++i;
            }
        } 

        //归并排序
        i = l, j = m + 1, k = 0;
        while(i <= m && j <= r){
            if(nums[i] <= nums[j]) temp[k++] = nums[i++];
            else temp[k++] = nums[j++];
        } 
        while(i <= m) temp[k++] = nums[i++];
        while(j <= r) temp[k++] = nums[j++];

        //拷贝
        for(int n = 0; n < k; n++){
            nums[n+l] = temp[n];
        }
    }

    void mergeSortAndCount(vector<int> &nums, vector<int> &temp, int l, int r, int &ans){
        if(l >= r) return;
        int m = l + (r - l)/2;
        mergeSortAndCount(nums, temp, l, m, ans);
        mergeSortAndCount(nums, temp, m+1, r, ans);
        mergeAndCount(nums, temp, l, m, r, ans);
    }

public:
    int reversePairs(vector<int>& nums) {
        int l = 0, r = nums.size() - 1;
        vector<int> temp(nums.size());
        int ans = 0;
        mergeSortAndCount(nums, temp, l, r, ans);
        return ans;
    }
};