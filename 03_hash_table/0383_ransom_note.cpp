// LeetCode 383. 赎金信
// 题目：https://leetcode.cn/problems/ransom-note/
// 输入：两个字符串 ransomNote magazine
// 输出：true 或 false
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        // TODO
        (void)ransomNote;
        (void)magazine;
        return false;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string r, m;
    if (!(cin >> r >> m)) return 0;
    cout << (Solution().canConstruct(r, m) ? "true" : "false") << "\n";
    return 0;
}
