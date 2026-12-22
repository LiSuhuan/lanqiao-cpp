// LeetCode 202. 快乐数
// 题目：https://leetcode.cn/problems/happy-number/
// 输入：一个正整数 n
// 输出：true 或 false
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isHappy(int n) {
        // TODO
        (void)n;
        return false;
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
    cout << (Solution().isHappy(n) ? "true" : "false") << "\n";
    return 0;
}
