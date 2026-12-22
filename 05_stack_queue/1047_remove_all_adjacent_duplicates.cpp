// LeetCode 1047. 删除字符串中的所有相邻重复项
// 题目：https://leetcode.cn/problems/remove-all-adjacent-duplicates-in-string/
// 输入：一个字符串 s
// 输出：删除相邻重复项后的字符串
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string removeDuplicates(string s) {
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
    if (!(cin >> s)) return 0;
    cout << Solution().removeDuplicates(s) << "\n";
    return 0;
}
