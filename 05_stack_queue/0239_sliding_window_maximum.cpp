// LeetCode 239. 滑动窗口最大值（单调队列）
// 题目：https://leetcode.cn/problems/sliding-window-maximum/
// 输入：第一行 n k，第二行 n 个整数
// 输出：每个滑动窗口的最大值，空格分隔
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        // TODO
        (void)nums;
        (void)k;
        return {};
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];

    vector<int> ans = Solution().maxSlidingWindow(nums, k);
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 < ans.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
