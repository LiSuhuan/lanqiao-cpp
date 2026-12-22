// LeetCode 1. 两数之和
// 题目：https://leetcode.cn/problems/two-sum/
// 输入：第一行 n target，第二行 n 个整数
// 输出：两个下标（空格分隔，main 中已按升序输出）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        // TODO
        (void)nums;
        (void)target;
        return {};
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

    vector<int> ans = Solution().twoSum(nums, target);
    sort(ans.begin(), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 < ans.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
