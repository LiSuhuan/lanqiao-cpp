// LeetCode 19. 删除链表的倒数第 N 个结点
// 题目：https://leetcode.cn/problems/remove-nth-node-from-end-of-list/
// 输入：第一行 len n，第二行 len 个整数
// 输出：删除后的链表，空链表输出 empty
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
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        // TODO
        (void)head;
        (void)n;
        return nullptr;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int len, n;
    if (!(cin >> len >> n)) return 0;
    vector<int> a(len);
    for (int i = 0; i < len; i++) cin >> a[i];

    printList(Solution().removeNthFromEnd(buildList(a), n));
    return 0;
}
