// LeetCode 150. 逆波兰表达式求值
// 题目：https://leetcode.cn/problems/evaluate-reverse-polish-notation/
// 输入：第一行 n，第二行 n 个以空格分隔的 token
// 输出：表达式计算结果
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        // TODO
        (void)tokens;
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
    vector<string> tokens(n);
    for (int i = 0; i < n; i++) cin >> tokens[i];

    cout << Solution().evalRPN(tokens) << "\n";
    return 0;
}
