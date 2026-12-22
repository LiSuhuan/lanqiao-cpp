// LeetCode 151. 反转字符串中的单词
// 题目：https://leetcode.cn/problems/reverse-words-in-a-string/
// 输入：一行字符串 s（可能含前后空格和多个连续空格）
// 输出：反转单词顺序后的字符串（单词间单个空格）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string reverseWords(string s) {
        // TODO
        (void)s;
        return "";
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!getline(cin, s)) return 0;
    cout << Solution().reverseWords(s) << "\n";
    return 0;
}
