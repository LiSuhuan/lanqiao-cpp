// LeetCode 242. 有效的字母异位词
// 题目：https://leetcode.cn/problems/valid-anagram/
// 输入：两个字符串 s t
// 输出：true 或 false
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
        // TODO
        (void)s;
        (void)t;
        return false;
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
    cout << (Solution().isAnagram(s, t) ? "true" : "false") << "\n";
    return 0;
}
