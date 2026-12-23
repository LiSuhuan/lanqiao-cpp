// LeetCode 54. 螺旋矩阵（59 姊妹题）
// 题目：https://leetcode.cn/problems/spiral-matrix/
// 输入：第一行 m n，接下来 m 行每行 n 个整数
// 输出：按顺时针螺旋顺序遍历的结果（空格分隔）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        // TODO
        (void)matrix;
        return {};
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    if (!(cin >> m >> n)) return 0;
    vector<vector<int>> matrix(m, vector<int>(n));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cin >> matrix[i][j];
    vector<int> ans = Solution().spiralOrder(matrix);
    for (size_t i = 0; i < ans.size(); i++) cout << ans[i] << (i + 1 < ans.size() ? " " : "");
    cout << "\n";
    return 0;
}
