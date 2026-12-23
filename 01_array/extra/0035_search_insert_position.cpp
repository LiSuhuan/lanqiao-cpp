// LeetCode 35. 搜索插入位置（704 相关题目推荐）
// 题目：https://leetcode.cn/problems/search-insert-position/
// 输入：第一行 n target，第二行 n 个升序整数
// 输出：target 所在下标或应插入的位置
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        // TODO
        (void)nums;
        (void)target;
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
    cout << Solution().searchInsert(nums, target) << "\n";
    return 0;
}
