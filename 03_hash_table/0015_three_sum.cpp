// LeetCode 15. 三数之和
// 题目：https://leetcode.cn/problems/3sum/
// 输入：第一行 n，第二行 n 个整数
// 输出：每行一个不重复三元组（main 中已排序，无解输出 empty）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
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

    vector<vector<int>> ans = Solution().threeSum(nums);
    for (size_t i = 0; i < ans.size(); i++) sort(ans[i].begin(), ans[i].end());
    sort(ans.begin(), ans.end());
    if (ans.empty()) {
        cout << "empty\n";
    } else {
        for (size_t i = 0; i < ans.size(); i++) {
            for (size_t j = 0; j < ans[i].size(); j++) {
                cout << ans[i][j] << (j + 1 < ans[i].size() ? " " : "");
            }
            cout << "\n";
        }
    }
    return 0;
}
