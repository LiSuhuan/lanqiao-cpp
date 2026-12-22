// LeetCode 160 / 面试题 02.07. 链表相交
// 题目：https://leetcode.cn/problems/intersection-of-two-linked-lists-lcci/
// 输入：第一行 lenA lenB skipA skipB（skipA==-1 表示不相交，否则表示从 A[skipA]==B[skipB] 开始共享同一批节点）
//       第二行 lenA 个整数，第三行 lenB 个整数
// 输出：相交节点的值，不相交输出 null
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
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        // TODO
        (void)headA;
        (void)headB;
        return nullptr;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int lenA, lenB, skipA, skipB;
    if (!(cin >> lenA >> lenB >> skipA >> skipB)) return 0;
    vector<int> a(lenA), b(lenB);
    for (int i = 0; i < lenA; i++) cin >> a[i];
    for (int i = 0; i < lenB; i++) cin >> b[i];

    ListNode* headA = buildList(a);
    ListNode* headB = nullptr;
    if (skipA == -1 || skipB == -1) {
        headB = buildList(b);
    } else {
        ListNode* tail = headA;
        for (int i = 0; i < skipA && tail; i++) tail = tail->next;
        ListNode dummyB;
        ListNode* cur = &dummyB;
        for (int i = 0; i < skipB; i++) {
            cur->next = new ListNode(b[i]);
            cur = cur->next;
        }
        cur->next = tail;
        headB = dummyB.next;
    }

    ListNode* ans = Solution().getIntersectionNode(headA, headB);
    if (ans) cout << ans->val << "\n";
    else cout << "null\n";
    return 0;
}
