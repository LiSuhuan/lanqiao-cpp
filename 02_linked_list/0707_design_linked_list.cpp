// LeetCode 707. 设计链表
// 题目：https://leetcode.cn/problems/design-linked-list/
// 输入：第一行操作数 q，接下来 q 行每行一个操作：
//   get index
//   addAtHead val
//   addAtTail val
//   addAtIndex index val
//   deleteAtIndex index
// 输出：每个 get 操作输出一行结果
#include <bits/stdc++.h>
using namespace std;

class MyLinkedList {
public:
    MyLinkedList() {
        // TODO
    }

    int get(int index) {
        // TODO
        (void)index;
        return -1;
    }

    void addAtHead(int val) {
        // TODO
        (void)val;
    }

    void addAtTail(int val) {
        // TODO
        (void)val;
    }

    void addAtIndex(int index, int val) {
        // TODO
        (void)index;
        (void)val;
    }

    void deleteAtIndex(int index) {
        // TODO
        (void)index;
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
    MyLinkedList obj;
    while (q--) {
        string op;
        cin >> op;
        if (op == "get") {
            int idx;
            cin >> idx;
            cout << obj.get(idx) << "\n";
        } else if (op == "addAtHead") {
            int val;
            cin >> val;
            obj.addAtHead(val);
        } else if (op == "addAtTail") {
            int val;
            cin >> val;
            obj.addAtTail(val);
        } else if (op == "addAtIndex") {
            int idx, val;
            cin >> idx >> val;
            obj.addAtIndex(idx, val);
        } else if (op == "deleteAtIndex") {
            int idx;
            cin >> idx;
            obj.deleteAtIndex(idx);
        }
    }
    return 0;
}
