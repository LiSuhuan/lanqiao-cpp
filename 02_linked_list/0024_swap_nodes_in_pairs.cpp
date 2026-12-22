// LeetCode 24. 两两交换链表中的节点
// 题目：https://leetcode.cn/problems/swap-nodes-in-pairs/
// 输入：第一行 n，第二行 n 个整数（n=0 时可不给第二行）
// 输出：交换后的链表，空链表输出 empty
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
    ListNode* swapPairs(ListNode* head) {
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

    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    printList(Solution().swapPairs(buildList(a)));
    return 0;
}
