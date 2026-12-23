// LeetCode 438. 找到字符串中所有字母异位词（242 相关题目推荐）
// 题目：https://leetcode.cn/problems/find-all-anagrams-in-a-string/
// 输入：两个字符串 s p
// 输出：所有异位词子串的起始下标（空格分隔，无解输出 empty）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        // TODO
        (void)s;
        (void)p;
        return {};
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, p;
    if (!(cin >> s >> p)) return 0;
    vector<int> ans = Solution().findAnagrams(s, p);
    sort(ans.begin(), ans.end());
    if (ans.empty()) {
        cout << "empty\n";
    } else {
        for (size_t i = 0; i < ans.size(); i++) cout << ans[i] << (i + 1 < ans.size() ? " " : "");
        cout << "\n";
    }
    return 0;
}
