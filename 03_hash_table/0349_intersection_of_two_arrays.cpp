// LeetCode 349. 两个数组的交集
// 题目：https://leetcode.cn/problems/intersection-of-two-arrays/
// 输入：第一行 n m，第二行 n 个整数，第三行 m 个整数
// 输出：交集元素（去重），main 中已排序方便对比
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        // TODO
        (void)nums1;
        (void)nums2;
        return {};
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> nums1(n), nums2(m);
    for (int i = 0; i < n; i++) cin >> nums1[i];
    for (int i = 0; i < m; i++) cin >> nums2[i];

    vector<int> ans = Solution().intersection(nums1, nums2);
    sort(ans.begin(), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 < ans.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
