// LeetCode 454. 四数相加 II
// 题目：https://leetcode.cn/problems/4sum-ii/
// 输入：第一行 n，接下来 4 行每行 n 个整数（分别对应 nums1~nums4）
// 输出：满足和为 0 的四元组个数
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int fourSumCount(vector<int>& nums1, vector<int>& nums2,
                     vector<int>& nums3, vector<int>& nums4) {
        // TODO
        (void)nums1;
        (void)nums2;
        (void)nums3;
        (void)nums4;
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
    vector<int> a(n), b(n), c(n), d(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    for (int i = 0; i < n; i++) cin >> c[i];
    for (int i = 0; i < n; i++) cin >> d[i];

    cout << Solution().fourSumCount(a, b, c, d) << "\n";
    return 0;
}
