// LeetCode 49. 字母异位词分组（242 相关题目推荐）
// 题目：https://leetcode.cn/problems/group-anagrams/
// 输入：第一行 n，第二行 n 个小写字符串（空格分隔）
// 输出：每行一组（main 中已对组内和组间排序方便对比）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // TODO
        (void)strs;
        return {};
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
    vector<string> strs(n);
    for (int i = 0; i < n; i++) cin >> strs[i];
    vector<vector<string>> ans = Solution().groupAnagrams(strs);
    for (size_t i = 0; i < ans.size(); i++) sort(ans[i].begin(), ans[i].end());
    sort(ans.begin(), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        for (size_t j = 0; j < ans[i].size(); j++)
            cout << ans[i][j] << (j + 1 < ans[i].size() ? " " : "");
        cout << "\n";
    }
    return 0;
}
