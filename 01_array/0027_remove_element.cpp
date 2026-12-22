#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 1) 把力扣上通过的 Solution 原样粘过来
class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int slow = 0;
        for (int fast = 0; fast < (int)nums.size(); fast++)
            if (nums[fast] != val) nums[slow++] = nums[fast];
        return slow;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 2) 自己设计输入格式：第一行 n val，第二行 n 个数
    int n, val;
    cin >> n >> val;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];

    // 3) 调用并输出
    int k = Solution().removeElement(nums, val);
    cout << k << "\n";
    for (int i = 0; i < k; i++) cout << nums[i] << (i + 1 < k ? " " : "\n");
    return 0;
}
