// LeetCode 977. 有序数组的平方
// 题目：https://leetcode.cn/problems/squares-of-a-sorted-array/
// 输入：第一行 n，第二行 n 个非递减整数
// 输出：每个数字的平方，按非递减顺序空格分隔
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        // TODO
        (void)nums;
        return {};
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];

    vector<int> ans = Solution().sortedSquares(nums);
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 < ans.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
