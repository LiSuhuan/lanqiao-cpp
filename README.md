# C++ 算法刷题仓库

目标：**夯实数据结构与算法基础（面试机试 + 编程思维）**，主线跟 [代码随想录](https://programmercarl.com/) + 力扣 Hot 100 / 卡码网。

> 📖 **每道题怎么建文件、编译、调试、提交 git：见 [WORKFLOW.md](WORKFLOW.md)**
> 🛠️ **C++ 编译链、MinGW/GCC/MSVC、VS Code 配置与大项目工程指南：见 [docs/CPP_TOOLCHAIN_GUIDE.md](docs/CPP_TOOLCHAIN_GUIDE.md)**
> 🚀 **研一 → 2029 届大厂 AI Infra 学习与求职路线图：见 [docs/AI_INFRA_ROADMAP.md](docs/AI_INFRA_ROADMAP.md)**
> 🧩 **底层系统 / 嵌入式拓展（李述铜 x86OS & TCP/IP）：见 [docs/SYSTEMS_OS_TCPIP_GUIDE.md](docs/SYSTEMS_OS_TCPIP_GUIDE.md)**
> 💰 **26 家头部企业（互联网 + 大模型 + 半导体芯片）校招待遇与技术栈：见 [docs/COMPANIES_AI_INFRA_PAY_2026.md](docs/COMPANIES_AI_INFRA_PAY_2026.md)**

---

## 一、环境说明（已配置好）

| 项目 | 配置 |
|---|---|
| 编辑器 | VS Code + C/C++ 插件 + CPH（Competitive Programming Helper） |
| 编译器 | MinGW-w64 g++ 8.1.0（`D:\MingW\mingw64`），gdb 调试 |
| 编译参数 | `-std=c++11 -O2 -Wall -Wextra`（如需使用 `auto [a, b]` 等现代语法，可在 `.vscode/tasks.json` 改为 `-std=c++17`） |

### 快捷键

| 操作 | 方式 | 用途 |
|---|---|---|
| 跑样例 + 自动对比 | 右侧 CPH 面板 → `Run All` | 日常主力。粘贴样例输入/期望输出，一键判对错 |
| 编译并运行 | `Ctrl+Shift+B` | 在终端里手动输入数据 |
| 从 in.txt 运行 | `Ctrl+Shift+P` → 运行任务 → `run < in.txt` | 读源文件**同目录**的 `in.txt` |
| 断点调试 | 打断点后按 `F5` | 用 gdb 调试；自动加 `-DLOCAL`，从同目录 `in.txt` 读入 |

### 代码片段（在 .cpp 里输入前缀后按 Tab）

| 前缀 | 内容 |
|---|---|
| `acm` | ACM 模板（含 `#ifdef LOCAL freopen`） |
| `listnode` | `ListNode` 结构体 + `buildList` + `printList` |
| `treenode` | `TreeNode` 结构体 + 层序构造/打印（可直接粘贴力扣 `[3,9,20,null,null,15,7]` 格式） |
| `readvec` | 读入 `n` 和 `n` 个数 |

片段由 `templates/` 里的模板生成，改了模板后执行：
`powershell -ExecutionPolicy Bypass -File templates/gen_snippets.ps1`

### 推荐：浏览器插件 Competitive Companion

在 Chrome/Edge 装上 [Competitive Companion](https://github.com/jmerle/competitive-companion)，在洛谷 / Codeforces / AtCoder 等题目页点一下插件图标，CPH 会自动新建文件并导入所有样例。

---

## 二、力扣 → ACM 的做法

1. 在力扣上用核心模式写、提交，学算法。
2. 本地用 ACM 形式再写一遍：**`class Solution` 原样保留，自己写 `main()` 负责读入、调用、输出**。
   参考：[0704_binary_search.cpp](01_array/0704_binary_search.cpp)、[linked_list_acm.cpp](templates/linked_list_acm.cpp)、[binary_tree_acm.cpp](templates/binary_tree_acm.cpp)
3. 每个专题刷完，去 [卡码网](https://kamacoder.com/)（代码随想录的 ACM 题库）做几道纯 ACM 题（大厂笔试基本都是 ACM 模式）。

### ACM 模式常见坑

- `long long`：答案可能超过 int（约 2.1×10⁹）时一定要用 `long long`。
- 多组输入：`while (cin >> n) { ... }`。
- 读整行：`getline(cin, s)`；如果前面用了 `cin >>`，先 `cin.ignore()` 吃掉换行。
- 大量输入输出：`ios::sync_with_stdio(false); cin.tie(nullptr);`，并用 `"\n"` 代替 `endl`；开了这句就**不要再混用** `scanf/printf`。
- 输出格式严格匹配：行尾空格、换行、大小写。
- `main` 必须 `return 0;`；不能用 `conio.h`、`windows.h`。

---

## 三、目录结构

```
templates/        ACM 模板、链表/二叉树工具、片段生成脚本
01_array/         数组
02_linked_list/   链表
03_hash_table/    哈希表
04_string/        字符串
05_stack_queue/   栈与队列
06_binary_tree/   二叉树
07_backtracking/  回溯
08_greedy/        贪心
09_dp/            动态规划
10_monotonic_stack/ 单调栈
11_graph/         图论（卡码网）
kamacoder/        卡码网其他题
build/            编译产物（已 gitignore）
```

文件命名：`题号_英文名.cpp`，如 `0704_binary_search.cpp`（不要用中文文件名，gdb 调试可能出问题）。

---

## 四、刷题路线（代码随想录 + 面试高频）

按每天 **1.5~2.5 小时**估算。每天：新题 2~4 道 + 复习前一天错题。每天结束 `git commit` 打卡。

### 第一阶段：数据结构基础

| 周 | 内容 | 重点题 |
|---|---|---|
| 1 | 熟悉环境 + **数组** | 704 二分、27 移除元素、977、209 滑动窗口、59 螺旋矩阵；卡码网 58 区间和 |
| 2 | **链表** | 203、707、206、24、19、面试题 02.07、142 |
| 3 | **哈希表** | 242、349、202、1、454、383、15、18 |
| 4 | **字符串** + 双指针复习 | 344、541、卡码网 54 替换数字、151、卡码网 55 右旋字符串、28 KMP、459 |
| 5 | **栈与队列** | 232、225、20、1047、150、239 单调队列、347 优先队列 |
| 6–7 | **二叉树** | 遍历（递归+迭代+层序）、226、101、104、111、222、110、257、404、513、112、106、654、617、700、98、530、501、236、235、701、450、669、108、538 |

### 第二阶段：核心算法专题

| 周 | 内容 | 重点 |
|---|---|---|
| 8 | **回溯** | 77、216、17、39、40、131、93、78、90、491、46、47、51 N 皇后 |
| 9–10 | **贪心** | 455、376、53、122、55、45、1005、134、135、860、406、452、435、763、56 |
| 11–12 | **动态规划** | 基础（509、70、746、62、63、343、96）、01/完全背包（卡码网 46、52，416、1049、494、474、518、377、322、279、139）、打家劫舍、股票、子序列（300、1143、72） |
| 13 | **单调栈 + 图论 上**（卡码网） | 739、496、42、84；DFS/BFS、岛屿系列 |
| 14 | **图论 下** | 并查集、最小生成树（Kruskal/Prim）、拓扑排序、Dijkstra |

### 第三阶段：面试冲刺

- 刷完 **力扣 Hot 100**（查漏补缺，重点练手撕高频题：LRU 146、快排/归并、反转链表 II、K 个一组翻转链表、岛屿数量、合并区间、无重复字符最长子串）。
- 面试笔试前两周集中练 **ACM 模式限时模拟**（读输入/边界/复杂度估算：1 秒大约跑 10⁸ 次简单运算）。
