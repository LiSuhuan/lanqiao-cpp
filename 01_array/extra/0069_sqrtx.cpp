// LeetCode 69. x 的平方根（704 相关题目推荐）
// 题目：https://leetcode.cn/problems/sqrtx/
// 输入：一个非负整数 x
// 输出：算术平方根的整数部分
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int mySqrt(int x) {
        // TODO
        (void)x;
        return 0;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x;
    if (!(cin >> x)) return 0;
    cout << Solution().mySqrt(x) << "\n";
    return 0;
}
