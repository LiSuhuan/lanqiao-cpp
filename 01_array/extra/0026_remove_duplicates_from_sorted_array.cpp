// LeetCode 26. 删除有序数组中的重复项（27 相关题目推荐）
// 题目：https://leetcode.cn/problems/remove-duplicates-from-sorted-array/
// 输入：第一行 n，第二行 n 个非递减整数
// 输出：第一行新长度 k，第二行去重后的前 k 个元素（空格分隔）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // TODO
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

    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    int k = Solution().removeDuplicates(nums);
    cout << k << "\n";
    for (int i = 0; i < k; i++) cout << nums[i] << (i + 1 < k ? " " : "");
    cout << "\n";
    return 0;
}
