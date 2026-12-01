// 示例：LeetCode 704. 二分查找（改写成 ACM 模式）
// 做法：Solution 类和力扣上提交的一模一样，main 负责读输入、调用、输出。
// 输入：第一行 n target，第二行 n 个升序整数
// 输出：target 的下标，不存在输出 -1
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0, right = (int)nums.size() - 1;   // 左闭右闭 [left, right]
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (nums[mid] > target) right = mid - 1;
            else if (nums[mid] < target) left = mid + 1;
            else return mid;
        }
        return -1;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, target;
    while (cin >> n >> target) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) cin >> nums[i];
        cout << Solution().search(nums, target) << "\n";
    }
    return 0;
}
