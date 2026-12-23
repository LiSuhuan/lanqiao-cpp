// LeetCode 904. 水果成篮（209 相关题目推荐）
// 题目：https://leetcode.cn/problems/fruit-into-baskets/
// 输入：第一行 n，第二行 n 个整数表示水果种类
// 输出：最多能收集的水果总数（至多包含 2 种元素的最长连续子数组）
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int totalFruit(vector<int>& fruits) {
        // TODO
        (void)fruits;
        return 0;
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
    vector<int> fruits(n);
    for (int i = 0; i < n; i++) cin >> fruits[i];
    cout << Solution().totalFruit(fruits) << "\n";
    return 0;
}
