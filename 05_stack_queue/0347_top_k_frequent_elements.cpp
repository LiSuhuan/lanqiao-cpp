// LeetCode 347. 前 K 个高频元素（优先队列）
// 题目：https://leetcode.cn/problems/top-k-frequent-elements/
// 输入：第一行 n k，第二行 n 个整数
// 输出：出现频率前 k 高的元素（main 中已排序方便对比）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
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

    vector<int> ans = Solution().topKFrequent(nums, k);
    sort(ans.begin(), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 < ans.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
