// LeetCode 283. 移动零（27 相关题目推荐）
// 题目：https://leetcode.cn/problems/move-zeroes/
// 输入：第一行 n，第二行 n 个整数
// 输出：所有 0 移到末尾后的数组（空格分隔）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        // TODO
        (void)nums;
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
    Solution().moveZeroes(nums);
    for (int i = 0; i < n; i++) cout << nums[i] << (i + 1 < n ? " " : "");
    cout << "\n";
    return 0;
}
