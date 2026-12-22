// LeetCode 209. 长度最小的子数组
// 题目：https://leetcode.cn/problems/minimum-size-subarray-sum/
// 输入：第一行 n target，第二行 n 个正整数
// 输出：满足和 >= target 的最短连续子数组长度，不存在输出 0
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        // TODO
        (void)target;
        (void)nums;
        return 0;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, target;
    if (!(cin >> n >> target)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];

    cout << Solution().minSubArrayLen(target, nums) << "\n";
    return 0;
}
