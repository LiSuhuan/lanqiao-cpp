// 链表题 ACM 模板（示例：LeetCode 206 反转链表）
// 输入格式：第一行 n，第二行 n 个整数
// 输出：处理后的链表，空格分隔
#include <bits/stdc++.h>
using namespace std;

// ===== 力扣给的结构体，原样抄过来 =====
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// ===== 工具函数：用数组构造链表 / 打印链表 =====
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
    for (ListNode* p = head; p; p = p->next) {
        cout << p->val << (p->next ? " " : "");
    }
    cout << "\n";
}

// ===== 力扣上写的 Solution，原样放这里 =====
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* pre = nullptr;
        ListNode* cur = head;
        while (cur) {
            ListNode* nxt = cur->next;
            cur->next = pre;
            pre = cur;
            cur = nxt;
        }
        return pre;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    int n;
    while (cin >> n) {              // 支持多组数据
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        ListNode* head = buildList(a);
        printList(Solution().reverseList(head));
    }
    return 0;
}
