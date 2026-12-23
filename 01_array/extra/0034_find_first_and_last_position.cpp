// LeetCode 34. 在排序数组中查找元素的第一个和最后一个位置（704 相关题目推荐）
// 题目：https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/
// 输入：第一行 n target，第二行 n 个非递减整数（n=0 时可不给第二行）
// 输出：开始位置和结束位置（空格分隔），不存在输出 -1 -1
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        // TODO
        (void)nums;
        (void)target;
        return {-1, -1};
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
    vector<int> ans = Solution().searchRange(nums, target);
    cout << ans[0] << " " << ans[1] << "\n";
    return 0;
}
