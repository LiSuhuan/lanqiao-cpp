// LeetCode 142. 环形链表 II
// 题目：https://leetcode.cn/problems/linked-list-cycle-ii/
// 输入：第一行 n pos（pos==-1 无环，否则尾节点指向下标 pos），第二行 n 个整数
// 输出：入环节点的值，无环输出 null
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

ListNode* buildList(const vector<int>& a) {
    ListNode dummy;
    ListNode* cur = &dummy;
    for (size_t i = 0; i < a.size(); i++) {
        cur->next = new ListNode(a[i]);
        cur = cur->next;
    }
    return dummy.next;
}

void printList(ListNode* head) {
    if (!head) {
        cout << "empty\n";
        return;
    }
    for (ListNode* p = head; p; p = p->next) {
        cout << p->val << (p->next ? " " : "");
    }
    cout << "\n";
}

class Solution {
public:
    ListNode* detectCycle(ListNode* head) {
        // TODO
        (void)head;
        return nullptr;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, pos;
    if (!(cin >> n >> pos)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<ListNode*> nodes;
    for (int i = 0; i < n; i++) nodes.push_back(new ListNode(a[i]));
    for (int i = 0; i + 1 < n; i++) nodes[i]->next = nodes[i + 1];
    if (pos >= 0 && pos < n) nodes[n - 1]->next = nodes[pos];

    ListNode* head = nodes.empty() ? nullptr : nodes[0];
    ListNode* ans = Solution().detectCycle(head);
    if (ans) cout << ans->val << "\n";
    else cout << "null\n";
    return 0;
}
