// LeetCode 344. 反转字符串
// 题目：https://leetcode.cn/problems/reverse-string/
// 输入：一个字符串 s
// 输出：反转后的字符串
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void reverseString(vector<char>& s) {
        // TODO
        (void)s;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string str;
    if (!(cin >> str)) return 0;
    vector<char> s(str.begin(), str.end());
    Solution().reverseString(s);
    cout << string(s.begin(), s.end()) << "\n";
    return 0;
}
