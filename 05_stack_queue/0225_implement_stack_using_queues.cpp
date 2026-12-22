// LeetCode 225. 用队列实现栈
// 题目：https://leetcode.cn/problems/implement-stack-using-queues/
// 输入：第一行操作数 q，接下来 q 行每行一个操作：push x / pop / top / empty
// 输出：pop / top 输出返回值，empty 输出 true 或 false
#include <bits/stdc++.h>
using namespace std;

class MyStack {
public:
    MyStack() {
        // TODO
    }

    void push(int x) {
        // TODO
        (void)x;
    }

    int pop() {
        // TODO
        return 0;
    }

    int top() {
        // TODO
        return 0;
    }

    bool empty() {
        // TODO
        return true;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    if (!(cin >> q)) return 0;
    MyStack obj;
    while (q--) {
        string op;
        cin >> op;
        if (op == "push") {
            int x;
            cin >> x;
            obj.push(x);
        } else if (op == "pop") {
            cout << obj.pop() << "\n";
        } else if (op == "top") {
            cout << obj.top() << "\n";
        } else if (op == "empty") {
            cout << (obj.empty() ? "true" : "false") << "\n";
        }
    }
    return 0;
}
