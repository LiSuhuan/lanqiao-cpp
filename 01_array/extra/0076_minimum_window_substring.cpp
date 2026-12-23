// LeetCode 76. 最小覆盖子串（209 相关题目推荐，Hard）
// 题目：https://leetcode.cn/problems/minimum-window-substring/
// 输入：两个字符串 s t
// 输出：最小覆盖子串，不存在输出 empty
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        // TODO
        (void)s;
        (void)t;
        return "";
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    if (!(cin >> s >> t)) return 0;
    string ans = Solution().minWindow(s, t);
    cout << (ans.empty() ? "empty" : ans) << "\n";
    return 0;
}
