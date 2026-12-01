// 二叉树题 ACM 模板（示例：LeetCode 104 二叉树的最大深度）
// 输入格式：一行层序遍历，空节点写 null 或 #
//   既可以写  3 9 20 null null 15 7
//   也可以直接粘贴力扣格式  [3,9,20,null,null,15,7]
#include <bits/stdc++.h>
using namespace std;

// ===== 力扣给的结构体，原样抄过来 =====
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== 工具函数：读一行 -> 构造二叉树 / 层序打印 =====
bool isNull(const string& s) { return s == "null" || s == "#"; }

vector<string> readTokens(const string& line) {
    string s = line;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == '[' || s[i] == ']' || s[i] == ',') s[i] = ' ';
    stringstream ss(s);
    vector<string> t;
    string x;
    while (ss >> x) t.push_back(x);
    return t;
}

TreeNode* buildTree(const vector<string>& t) {
    if (t.empty() || isNull(t[0])) return nullptr;
    TreeNode* root = new TreeNode(stoi(t[0]));
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < t.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < t.size() && !isNull(t[i])) {
            cur->left = new TreeNode(stoi(t[i]));
            q.push(cur->left);
        }
        i++;
        if (i < t.size() && !isNull(t[i])) {
            cur->right = new TreeNode(stoi(t[i]));
            q.push(cur->right);
        }
        i++;
    }
    return root;
}

// 按力扣格式打印：[3,9,20,null,null,15,7]
void printTree(TreeNode* root) {
    vector<string> out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front(); q.pop();
        if (cur) {
            out.push_back(to_string(cur->val));
            q.push(cur->left);
            q.push(cur->right);
        } else {
            out.push_back("null");
        }
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    cout << "[";
    for (size_t i = 0; i < out.size(); i++) cout << (i ? "," : "") << out[i];
    cout << "]\n";
}

// ===== 力扣上写的 Solution，原样放这里 =====
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    string line;
    while (getline(cin, line)) {    // 每行一棵树
        vector<string> t = readTokens(line);
        if (t.empty()) continue;
        TreeNode* root = buildTree(t);
        cout << Solution().maxDepth(root) << "\n";
    }
    return 0;
}
