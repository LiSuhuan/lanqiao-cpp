// LeetCode 367. 有效的完全平方数（704 相关题目推荐）
// 题目：https://leetcode.cn/problems/valid-perfect-square/
// 输入：一个正整数 num
// 输出：true 或 false
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPerfectSquare(int num) {
        // TODO
        (void)num;
        return false;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int num;
    if (!(cin >> num)) return 0;
    cout << (Solution().isPerfectSquare(num) ? "true" : "false") << "\n";
    return 0;
}
