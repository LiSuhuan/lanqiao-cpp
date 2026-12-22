// LeetCode 59. 螺旋矩阵 II
// 题目：https://leetcode.cn/problems/spiral-matrix-ii/
// 输入：一个正整数 n
// 输出：n 行，每行 n 个空格分隔的整数
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> generateMatrix(int n) {
        // TODO
        (void)n;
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
    vector<vector<int>> mat = Solution().generateMatrix(n);
    for (size_t i = 0; i < mat.size(); i++) {
        for (size_t j = 0; j < mat[i].size(); j++) {
            cout << mat[i][j] << (j + 1 < mat[i].size() ? " " : "");
        }
        cout << "\n";
    }
    return 0;
}
