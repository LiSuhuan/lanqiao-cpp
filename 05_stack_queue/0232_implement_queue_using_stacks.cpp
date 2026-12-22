// LeetCode 232. 用栈实现队列
// 题目：https://leetcode.cn/problems/implement-queue-using-stacks/
// 输入：第一行操作数 q，接下来 q 行每行一个操作：push x / pop / peek / empty
// 输出：pop / peek 输出返回值，empty 输出 true 或 false
#include <bits/stdc++.h>
using namespace std;

class MyQueue {
public:
    MyQueue() {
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

    int peek() {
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
    MyQueue obj;
    while (q--) {
        string op;
        cin >> op;
        if (op == "push") {
            int x;
            cin >> x;
            obj.push(x);
        } else if (op == "pop") {
            cout << obj.pop() << "\n";
        } else if (op == "peek") {
            cout << obj.peek() << "\n";
        } else if (op == "empty") {
            cout << (obj.empty() ? "true" : "false") << "\n";
        }
    }
    return 0;
}
