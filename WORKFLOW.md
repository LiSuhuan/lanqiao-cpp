# 每道题的完整流程（VS Code + Git 速查）

> 第一次用先通读一遍，之后当速查表用。快捷键都是 Windows 下的。

---

## 0. 一次性准备

### 打开刷题文件夹

- VS Code 菜单 **文件 → 打开文件夹**，选 `E:\resposity\code\algorithm`
- 或者在任意终端输入：`code E:\resposity\code\algorithm`
- 如果弹出「是否信任此文件夹的作者」→ 点 **信任**（不信任的话编译任务和调试都用不了）

> ⚠️ 一定要**打开整个文件夹**，不要只打开单个 .cpp 文件，否则 `.vscode` 里的编译/调试配置不会生效。

### 认识界面（左侧竖排图标）

| 图标 | 名称 | 快捷键 | 用途 |
|---|---|---|---|
| 📄 | 资源管理器 | `Ctrl+Shift+E` | 看文件、新建文件 |
| 🔍 | 搜索 | `Ctrl+Shift+F` | 全局搜索 |
| 🔀 | 源代码管理 | `Ctrl+Shift+G` | Git 提交、推送 |
| ▶🐞 | 运行和调试 | `Ctrl+Shift+D` | 断点调试 |
| 🧪 | CPH（一个烧杯/对勾图标） | — | 跑样例 |
| — | 终端 | `` Ctrl+` `` | 打开/关闭底部终端 |

---

## 1. 每道题的流程（7 步）

以 **LeetCode 27. 移除元素** 为例。

### ① 力扣上做题

在 leetcode.cn 读题 → 先自己想 10~20 分钟 → 写核心代码 → 提交通过（做不出来就看代码随想录的讲解）。

### ② 在 VS Code 里新建文件

1. 资源管理器里，在 `01_array` 文件夹上**右键 → 新建文件**
2. 文件名输入：`0027_remove_element.cpp`，回车

命名规则：**4 位题号 + 下划线 + 英文小写名**。不要用中文、不要有空格。
卡码网题：`kamacoder/km0058_range_sum.cpp`；蓝桥真题：`lanqiao/2024_provincial_B/a_xxx.cpp`。

### ③ 写 ACM 形式的代码

在空文件里输入 `acm`，按 **Tab** → 自动展开模板。然后：

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 1) 把力扣上通过的 Solution 原样粘过来
class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int slow = 0;
        for (int fast = 0; fast < (int)nums.size(); fast++)
            if (nums[fast] != val) nums[slow++] = nums[fast];
        return slow;
    }
};

int main() {
#ifdef LOCAL
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 2) 自己设计输入格式：第一行 n val，第二行 n 个数
    int n, val;
    cin >> n >> val;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];

    // 3) 调用并输出
    int k = Solution().removeElement(nums, val);
    cout << k << "\n";
    for (int i = 0; i < k; i++) cout << nums[i] << (i + 1 < k ? " " : "\n");
    return 0;
}
```

其他片段：`readvec`（读 n 个数）、`listnode`（链表工具）、`treenode`（二叉树工具）。

`Ctrl+S` 保存。

### ④ 运行代码 & 跑样例（VS Code 怎么运行代码）

先看总览表，根据场景挑一种用：

| 方式 | 怎么触发 | 适用场景 | 推荐度 |
|---|---|---|---|
| **A. CPH 插件** | 点左侧 CPH 图标（或 `Ctrl+Alt+B`）→ 点 `Run All` | 刷题日常主力：多组样例自动对比对错 & 测超时 | ⭐⭐⭐⭐⭐ |
| **B. 快捷键编译运行** | 按 `Ctrl+Shift+B` | 临时在底部终端手动敲输入、看输出 | ⭐⭐⭐⭐ |
| **C. 从 `in.txt` 读入运行** | `Ctrl+Shift+P` → 输入「运行任务」→ `run < in.txt` | 样例很长不想每次手敲，但又不想开 CPH | ⭐⭐⭐ |
| **D. 断点调试运行** | 行号左边点红点 → 按 `F5` | 代码跑错了，需要一步步看变量值（自动读同目录 `in.txt`） | ⭐⭐⭐⭐ |
| **E. 底部终端手动敲命令** | `` Ctrl+` `` 打开终端，自己敲 `g++` 命令 | 熟悉编译命令、排查奇怪报错、或没开工作区文件夹时 | ⭐⭐⭐ |

> ⚠️ **注意编辑器右上角的 `▷`（运行 C/C++ 文件）小三角按钮**：这是微软 C/C++ 插件自带的快捷按钮，**本仓库刷题不建议点它**——它不会走我们配好的 `-std=c++11` / 256MB 栈 / `build/` 输出目录，而是会在源文件旁边生成一堆 `.exe` 垃圾文件。平时认准上面的 **CPH / `Ctrl+Shift+B` / `F5`** 就好。

#### A. CPH 插件（推荐，能自动判对错）

1. 打开 `.cpp` 文件，点左侧 **CPH 图标**（或按 `Ctrl+Alt+B`）
2. 第一次会问「创建测试用例？」→ 点 **Create Problem**（或 **New Testcase**）
3. **Input** 框粘贴：
   ```
   4 3
   3 2 2 3
   ```
   **Expected Output** 框粘贴：
   ```
   2
   2 2
   ```
4. 点 **+ New Testcase** 可以再加几组，最后点 **Run All**
5. 结果：绿色 **Passed** ✅ / 红色 **Failed** ❌（会显示你的输出和期望输出对比）/ **TLE** 超时

> 在洛谷、Codeforces 等网站，装了浏览器插件 Competitive Companion 后点一下就能自动导入样例，不用手动粘贴。

#### B. 快捷键编译并运行（手动输入）：`Ctrl+Shift+B`

1. 确保光标在你要运行的 `.cpp` 文件里，按 `Ctrl+Shift+S` / `Ctrl+S` 保存
2. 按 **`Ctrl+Shift+B`**（会自动用 `g++ -std=c++11 -O2` 编译到 `build/` 并立即运行）
3. 底部终端弹出来后，直接把样例输入打进去（或右键粘贴），按回车就能看到输出
4. 如果代码是 `while (cin >> n)` 多组输入，程序会一直等待下一组；输完后按 **`Ctrl+Z` 再回车** 表示输入结束（Windows 的 EOF）；想强行终止程序按 **`Ctrl+C`**

#### C. 从文件读：`in.txt`

1. 在**同一个文件夹**里新建 `in.txt`，把样例粘进去
2. `Ctrl+Shift+P` → 输入「运行任务」（英文界面输 `Run Task`）→ 选 **run < in.txt**

> `in.txt` 已经被 git 忽略，不会提交上去；每个文件夹一个，做下一题时直接覆盖内容即可。

#### D. 断点调试运行：`F5`（见下面第 ⑤ 步）

#### E. 底部终端手动编译运行（最原始、任何电脑通用）

按 `` Ctrl+` `` 打开底部终端，敲两行命令：

```powershell
# 1. 编译（把 01_array/0704_binary_search.cpp 编译成 build/test.exe）
g++ -std=c++11 -O2 -Wall 01_array/0704_binary_search.cpp -o build/test.exe

# 2. 运行
.\build\test.exe

# （可选）如果不想手动输入，用重定向从 in.txt 读入（PowerShell 写法）：
Get-Content 01_array\in.txt | .\build\test.exe
```

### ⑤ 出错了就调试：`F5`

1. 把样例写进同目录的 `in.txt`（调试时自动从这里读，不用手动输入）
2. 在行号左边**单击**，出现红点 = 断点
3. 按 **F5** 开始调试，程序停在断点处

| 操作 | 快捷键 |
|---|---|
| 继续运行到下一个断点 | `F5` |
| 单步跳过（不进函数） | `F10` |
| 单步进入函数 | `F11` |
| 跳出当前函数 | `Shift+F11` |
| 停止调试 | `Shift+F5` |

- 左侧 **变量** 面板能看到所有局部变量，vector 也能展开看
- 鼠标悬停在变量上能看值
- **监视** 面板可以输入表达式，比如 `nums[slow]`、`fast - slow`

> 编译报错时：看底部 **问题** 面板（`Ctrl+Shift+M`），双击错误能跳到对应行。

### ⑥ Git 提交

**方法一：VS Code 图形界面（推荐）**

1. 按 `Ctrl+Shift+G` 打开源代码管理
2. 「更改」下面会列出新增/修改的文件（`U` = 新文件，`M` = 修改过）
3. 点文件可以看改了什么；鼠标移到「更改」那一行点 **+**，全部暂存
4. 上方输入框写提交信息，例如：`0027 移除元素`
5. 点 **✓ 提交**（或 `Ctrl+Enter`）

**方法二：终端命令**

```bash
git add .
git commit -m "0027 移除元素"
```

### ⑦ 推送到 GitHub

你的仓库地址：<https://github.com/LiSuhuan/lanqiao-cpp>（已经和本地 `E:\resposity\code\algorithm` 绑定好了，以后不用再建仓库或配置地址）。

**方法一：VS Code 图形界面（最简单）**

1. 做完上面第 ⑥ 步「提交」后，原来的 **✓ 提交** 按钮会变成蓝色的 **同步更改（Sync Changes）**
2. 点一下 **同步更改**，等几秒转圈结束就推上去了（也可以点窗口最左下角状态栏里的 `main` 旁边的 **↑↓** 图标）

**方法二：终端命令**

在 VS Code 里按 `` Ctrl+` `` 打开终端，直接输入：

```bash
git push
```

如果把 ⑥ 和 ⑦ 合并成三行命令，每次刷完直接敲：

```bash
git add .
git commit -m "0027 移除元素"
git push
```

> 不用每道题都推送，**每天刷完一次性 push** 就行，GitHub 主页就会多一个绿格子。

### 关于代理 / 不开代理也能推送（SSH 原理与配置）

本仓库已经切到 **SSH 协议**（`git@github.com:LiSuhuan/lanqiao-cpp.git`），**开代理、不开代理都能直接 `git push` / `git pull`**，不用来回改代理设置。

#### 1. 为什么把公钥加到 GitHub 就能免密推送？

这用的是 **非对称加密**，你电脑上有一对密钥文件（在 `C:\Users\lenovo\.ssh\` 里）：

- **公钥**（`id_ed25519.pub`）：相当于「挂锁」，可以公开。你刚才把它粘贴到了 GitHub 的 SSH Keys 设置里，等于在 GitHub 仓库门上挂上了你的锁。
- **私钥**（`id_ed25519`）：相当于「钥匙」，**绝对不要发给别人或传到网上**。它只存在你自己的电脑里。

每次 `git push` 时：GitHub 用你上传的公钥发一道验证题 → 你电脑上的 SSH 自动用私钥算出答案 → 验证通过，直接放行，全程不用输密码。

#### 2. 为什么 SSH 走 443 端口可以不管开不开代理？

- **HTTPS 方式**（`https://github.com/...`）：在国内直连容易超时；而如果给 git 写死本地代理端口，一旦关掉代理软件又会报 `Failed to connect to 127.0.0.1`。
- **SSH 方式**（`git@github.com:...`）：不走 HTTP 代理配置，直连 GitHub 很稳；但默认用的是 22 端口，部分校园网/公司网会封 22 端口。
- **折中方案（本机已配好）**：GitHub 官方支持把 SSH 流量走 **443 端口**（`ssh.github.com:443`）。我们在 `C:\Users\lenovo\.ssh\config` 里加了这段配置：

```sshconfig
Host github.com
    HostName ssh.github.com
    Port 443
    User git
    IdentityFile C:/Users/lenovo/.ssh/id_ed25519
    IdentitiesOnly yes
```

含义：凡是连接 `github.com` 的 SSH 请求，自动改连 `ssh.github.com` 的 `443` 端口，并指定用 `id_ed25519` 这把私钥验证。所以**开代理（系统代理或 TUN 模式）和关代理都能稳定推拉**。

#### 3. 以后换新电脑怎么配这套 SSH？

```powershell
# 1. 生成一对新的 Ed25519 密钥（一路回车即可）
ssh-keygen -t ed25519 -C "你的邮箱"

# 2. 查看公钥内容，复制到 https://github.com/settings/ssh/new
Get-Content $env:USERPROFILE\.ssh\id_ed25519.pub

# 3. 把上面的 Host github.com 配置写进 C:\Users\<用户名>\.ssh\config

# 4. 测试连通性（看到 "Hi LiSuhuan! You've successfully authenticated" 即成功）
ssh -T git@github.com
```

> Windows 上如果提示 `WARNING: UNPROTECTED PRIVATE KEY FILE`（私钥权限太宽），执行一次收紧权限即可：
> `icacls "$env:USERPROFILE\.ssh\id_ed25519" /inheritance:r /grant:r "${env:USERNAME}:(R)"`

---

## 2. 每天的节奏

```
打开 VS Code（会自动打开上次的文件夹）
  ↓
复习：重做昨天的错题（不看答案）
  ↓
新题 × 2~4：每道题 ① → ⑥
  ↓
睡前：git push（⑦）
```

---

## 3. Git 速查

### 概念（只需要懂这四个）

```
工作区（你改的文件） --git add--> 暂存区 --git commit--> 本地仓库 --git push--> GitHub
```

### 常用命令

| 命令 | 作用 |
|---|---|
| `git status` | 看哪些文件改了、哪些还没提交 |
| `git add .` | 暂存所有改动 |
| `git commit -m "说明"` | 提交 |
| `git push` | 推送到 GitHub |
| `git pull` | 从 GitHub 拉取（换电脑时用） |
| `git log --oneline` | 看提交历史 |
| `git diff` | 看还没暂存的改动 |

### 后悔药

| 情况 | 命令 |
|---|---|
| 某个文件改乱了，想恢复到上次提交的样子 | `git restore 文件名`（图形界面：文件上点 ↶ 放弃更改） |
| `git add` 多了，想取消暂存 | `git restore --staged 文件名` |
| 提交信息写错了（还没 push） | `git commit --amend -m "新的说明"` |
| 刚才的提交不要了，但保留代码（还没 push） | `git reset --soft HEAD~1` |

> ⚠️ 已经 push 的提交不要用 `--amend` / `reset`，否则需要强制推送，容易出问题。

### 换一台电脑刷题

```bash
# 配好 SSH 后用 SSH 地址克隆（推荐，不开代理也能推拉）
git clone git@github.com:LiSuhuan/lanqiao-cpp.git
# 刷完照常 add / commit / push；回到原电脑先 git pull
```

---

## 4. 常见问题

| 现象 | 原因 / 解决 |
|---|---|
| `Ctrl+Shift+B` 没反应或提示找不到任务 | 没有用「打开文件夹」方式打开 `algorithm`；或者文件夹没有信任 |
| 编译报 `cannot open output file ... Permission denied` | 上一次运行的程序还没结束（还在等输入）。在终端按 `Ctrl+C` 或点垃圾桶关掉终端再编译 |
| 程序运行后一直不结束 | 在等输入。手动输入模式下按 `Ctrl+Z` 回车结束输入 |
| CPH 显示 TLE | 死循环，或者算法太慢。默认超时 3 秒 |
| 用了 `auto [a, b]` 报错 | 这是 C++17 语法，考场不支持，本地已按 C++11 编译。改成 `.first` / `.second` |
| 中文输出乱码 | 尽量别输出中文（OJ 也不需要）；终端任务里已经设置了 UTF-8 |
| F5 后读不到输入 | 检查 `in.txt` 是否和 .cpp **在同一个文件夹** |
| `git push` 失败提示 `rejected` | 远端有你本地没有的提交（比如在别的电脑推过）。先 `git pull` 再 `git push` |
| `git push` 提示 `Connection timed out` 或 `Failed to connect to 127.0.0.1` | 代理状态和 git 配置不一致。改用 SSH 方式（本仓库已配好 `~/.ssh/config` 走 443 端口）可彻底避开；若用 HTTPS，不开代理时执行 `git config --global --unset http.https://github.com.proxy` |
