# MIT Missing Semester（2026）第 1 讲：Shell 工具与脚本 复习手册

> 对应课程：[missing-semester-cn.github.io/2026/course-shell](https://missing-semester-cn.github.io/2026/course-shell/)  
> 练习环境：Windows + WSL（Ubuntu 24.04）+ VS Code，练习目录 `~/practice`

---

## 一、基础概念与 WSL 环境

### 1. Shell 与 Bash 的区别
* **Shell** 是“总称 / 类别”（外壳），负责接收命令、交给操作系统内核执行、返回结果。
* **Bash** 是其中最经典的一种具体实现（就像“浏览器”和“Chrome”的关系）。
* 常见家族：`sh`（最古老基础版）、`bash`（Linux/WSL 默认）、`zsh`（macOS 默认）、`fish`（开箱即用提示强）；Windows 对应 `PowerShell` / `CMD`。

### 2. 提示符与两个核心目录
格式：**`用户名@主机名:当前目录$`**（例如 `imp@Odyssey:~$`）
* `imp`：Linux 用户名
* `Odyssey`：主机名（WSL 默认继承 Windows 电脑名，也可在 `/etc/wsl.conf` 的 `[network]` 下独立修改）
* **`/`（根目录）**：整个 Linux 系统的最顶层（类似 Windows 的“此电脑”）
* **`~`（家目录）**：当前用户的专属目录 `/home/imp`（类似 `C:\Users\你的用户名`）
* `$`：普通用户提示符（管理员 root 为 `#`）
* `pwd`：打印当前完整路径；`mkdir -p a/b/c`：`-p` 表示自动创建多层父目录且目录已存在时不报错

### 3. WSL 文件存在哪里？怎么看最舒服？
* Ubuntu 里的所有文件（包括 `/home/imp/practice`）都打包在 Windows 的**虚拟磁盘镜像文件**中：
  `C:\Users\lenovo\AppData\Local\Packages\CanonicalGroupLimited.Ubuntu_79rhkp1fndgsc\LocalState\ext4.vhdx`
* **推荐查看与编辑方式**：
  1. 在 WSL 终端里敲 `code .` → 用 VS Code 直接打开当前目录（最常用）
  2. 在 WSL 终端里敲 `explorer.exe .` → 弹出 Windows 资源管理器窗口（地址栏显示 `\\wsl$\Ubuntu\home\imp\...`）
  3. 终端里访问 Windows 盘符：E 盘对应 `/mnt/e`（如 `cd /mnt/e/resposity/code/algorithm`）
* **为什么 WSL 里 `echo $PATH` 很长？**  
  WSL 默认把 Windows 的 `PATH` 全部拼进了 Linux 的 `PATH`（所有 `/mnt/c/...`、`/mnt/d/...`、`/mnt/e/...`）。可以一行一个查看：
  ```bash
  echo "$PATH" | tr ':' '\n'
  ```
* **忘记 WSL `sudo` 密码怎么办？**（输密码时屏幕**不会显示任何字符或 `*`**，盲输回车即可）  
  在 Windows PowerShell 中执行：
  ```powershell
  wsl -u root
  # 进入后执行：passwd imp  设置新密码，再 exit
  ```
* **VS Code「端口」面板里的 `41925`（`/home/imp/.vscode-server/...`）**：VS Code 与 WSL 通信的正常内部自动转发端口，不用动它。

---

## 二、常用效率工具选型

| 工具 | 作用 | 建议与注意点 |
| --- | --- | --- |
| `tldr` | `man` 的精简版，直接给常用示例 | Ubuntu 自带的 `tldr-hs 0.9.2-5` 有老版本 bug（缺 `~/.local/share/tldr` 目录 + 旧下载地址失效） |
| `zoxide` | 记住常去路径，`z 关键词` 快速跳转 | 现阶段先用熟 `cd` + `Tab`，后期再装 |
| `eza` | `ls` 的彩色/Git/树形增强版 | 图标需额外配置 Nerd Font 字体，初学者先用熟 `ls -la` |
| **`bat`** | **`cat` 的增强版**（语法高亮、行号、自动分页、Git 标记） | **强烈推荐**；Ubuntu 下命令名默认叫 **`batcat`**，可在 `~/.bashrc` 中加 `alias bat='batcat'` |

> **`cat` vs `bat`**：纯看代码/配置用 `bat`；合并文件、脚本、管道重定向用 `cat`。

---

## 三、核心语法与底层原理

### 1. 文件类型、权限与 `chmod`
`ls -la` 左边 10 个字符（例如 `-rwxr-xr-x`）：
* **第 1 位（文件类型）**：`-` 普通文件、`d` 文件夹（directory）、`l` 软链接/快捷方式（link）
* **后 9 位（权限）**：分 3 组——`自己 | 同组 | 其他人`，每组是 `r`（读=4）、`w`（写=2）、`x`（执行=1）
* **`chmod +x 脚本.sh`**：给脚本加上可执行权限（**同一个文件只需做一次**，之后才能用 `./脚本.sh` 直接运行；不想加权限也可直接用 `bash 脚本.sh` 运行）
* 常见数字写法：`chmod 755`（常用脚本/程序）、`chmod 644`（常用普通文本）

### 2. 为什么 `cd` 必须是 Shell 内建命令？
**子进程改不了父进程的状态。**  
把当前终端（Bash）比作站在客厅的你，外部独立程序是跑腿员（子进程）：让跑腿员去卧室（`/tmp`），他走到后打卡下班，你本人还是站在客厅里没动。所以 `cd` 必须由 Bash **自己亲自执行**（内建命令）。

3 秒验证：
```bash
pwd                  # /home/imp/practice
bash -c 'cd /tmp'    # 生一个子进程去 /tmp 后退出
pwd                  # 还是 /home/imp/practice！
```

### 3. 三条标准流与重定向
* `0`（**stdin**）：标准输入（默认键盘）
* `1`（**stdout**）：正常输出（默认屏幕）
* `2`（**stderr**）：报错信息（默认屏幕，但和 `1` 是分开的两条线）

| 写法 | 作用 |
| --- | --- |
| `> file` | 正常输出**覆盖**写入 `file` |
| `>> file` | 正常输出**追加**到 `file` 末尾 |
| `< file` | 从 `file` 读取输入 |
| `2> err.txt` | 只把**报错信息**写入 `err.txt` |
| `> both.txt 2>&1` | **正常输出和报错**合并写入同一个文件（也可简写为 `&> both.txt`） |

### 4. 管道 `|` 与 `tee`
* **管道 `|`**：把左边命令的 **`stdout`** 直接接给右边命令的 **`stdin`**。**中间结果不会显示在屏幕上**，只有最右边最后一条命令的输出才会打印。（报错 `stderr` 默认**不**进管道。）
* **`tee`**：T 型三通水管——数据流进来，**一份存进文件，另一份原样继续往后传**：
  ```bash
  printf 'a 50 x\nb 150 y\nc 200 z\n' | tee raw.txt | awk '$2 > 100 {print $3, $2, $1}'
  ```

### 5. 引号、退出状态与控制流
* **三种引号**：
  * `'单引号'`：全原样保留，啥都不解析（`echo '$HOME'` → `$HOME`）
  * `"双引号"`：解析 `$变量` 和 `$(命令)`，保留空格（`echo "$HOME"` → `/home/imp`）
  * `$'ANSI 引号'`：解析 `\n`（换行）、`\t` 等转义，不展开 `$变量`（`echo $'$!\n第二行'`）
* **退出状态**：`$?` 保存上一条命令的返回值——**`0` 为成功，非 `0` 为失败**。
  * `A && B`：`A` 成功才执行 `B`
  * `A || B`：`A` 失败才执行 `B`
* **条件判断**：`if [[ -f "$1" ]]; then ... else ... fi`（`-f` 文件存在，`-d` 目录存在；**`[[` 与 `]]` 里面两边必须有空格**）
* **循环与命令替换**：
  * `for i in $(seq 1 5); do echo "$i"; done`
  * `while [[ $count -le 3 ]]; do echo "$count"; ((count++)); done`
  * **`$(命令)`**：先运行括号里的命令，把输出结果原地塞到这个位置（优于老式反引号 `` `...` ``）
* **后台任务**：命令末尾加 `&` 放到后台运行；`$!` 记录刚丢进后台的进程 PID；`kill $PID` 结束它。

### 6. 脚本开头两行 & 位置参数
```bash
#!/bin/bash        # 必须在第 1 行顶格！#!（shebang）告诉内核用 /bin/bash 执行此文件
set -euo pipefail  # 严格模式：-e 遇错即停 | -u 未定义变量报错 | -o pipefail 管道任一环失败算失败
```
* 调试开关：`set -x`（或 `set -xeuo pipefail`），会在执行每行前打印 `+ 实际展开后的命令`。
* **位置参数**（假设运行 `./flaky.sh ls -la /tmp`）：
  * `$0` → `./flaky.sh`
  * `$1` → `ls`，`$2` → `-la`，`$3` → `/tmp`
  * **`"$@"`** → 全部参数原样打包传递（`ls` `-la` `/tmp`），适合接收**一整条带参数的命令**！

---

## 四、搜索、正则与文本处理

### 1. `grep` 与正则表达式（逐符号拆解）
示例：**`grep -oE '\.[a-zA-Z0-9]+$'`**
* `-o`：只抠出匹配到的那一小段（不打印整行）
* `-E`：启用扩展正则（`+` 直接表示“1 次或多次”）
* `\.`：转义成真正的英文句点 `.`（正则里单独 `.` 代表任意字符）
* `[a-zA-Z0-9]`：任意字母或数字
* `+`：前面的字符集合连续出现 **1 次或多次**
* `$`：锚定在**行尾**

### 2. `find`、`-exec` 与 `xargs`
* **`find . -name "*.py" -exec grep -l "TODO" {} \;`**
  * 前半段 `find . -name "*.py"`：**按文件名**找 `.py` 文件
  * 后半段 `-exec grep -l "TODO" {} \;`：在每个找到的**文件内容里面**搜 `TODO`（`-l` 只打印匹配的文件名）
  * `{}` 是当前找到的文件路径占位符；`\;` 是 `-exec` 的结束标志（`\` 防止分号被 Shell 提前拦截）
* **`find . -name "*.sh" -print0 | xargs -0 wc -l`**
  * `find` 的 `-print0` 与 `xargs` 的 `-0` 成对使用，改用空字符 `\0` 分隔文件名，**彻底避免文件名里有空格时出错**
  * `wc -l`：只统计行数

### 3. `grep` / `sed` / `awk` 一句话区分
* **`grep`**：找行（筛选包含模式的行）
* **`sed`**：改字（批量查找替换）
* **`awk`**：切列 + 算账（默认按空格切列，`-F','` 可指定逗号分隔 CSV）

`awk` 万能公式：**`awk '条件 { 动作 }' 文件名`**（`$0` 整行，`$1`/`$2`/`$3` 第 1/2/3 列，`NR` 行号）
> **注意 `>` 的区别**：写在 Shell 命令外面的 `>` 是**重定向**；写在 **`awk '...'` 单引号里面**的 `$2 > 100` 是小学数学的**大于号**！

---

## 五、实战踩过的坑（考前必看！）

1. **赋值 `=` 两边绝不能有空格**：`count =$((count+1))` 会把 `count` 当命令报错并导致 `while` 死循环；必须写 `count=$((count+1))`。
2. **`[[` 和 `]]` 里面必须有空格**：`if [[-f test.txt]]` 会报错，必须写 `if [[ -f test.txt ]]`。
3. **`set -euo pipefail` 不要给 `pipefail` 加 `-`**：写成 `set -euo -pipefail` 会报 `set: -i: invalid option`。
4. **`unbound variable` 报错**：说明 `set -u` 帮你抓住了变量拼错/大小写不一致/未保存文件。
5. **拼写检查**：`~/.bash_history` 不是 `~/.bahs_history`。
6. **Ubuntu 下 `bat` 命令叫 `batcat`**：需要加 `alias bat='batcat'`。
7. **`ls file?.txt` 报错**：目录里没有匹配文件时，Bash 会把字面字符串 `'file?.txt'` 原样传给 `ls`。
8. **`grep -c` 在压缩成 1 行的 HTML 上只返回 `1`**：`grep -c` 数的是“行数”，想数“出现次数”要用 `grep -o '特征' | wc -l`（`curl` 记得加 `-L` 跟随重定向）。
9. **VS Code 终端行首红叉 `⊗`**：代表上一条命令的退出码 `$?` 非 `0`（比如 `ls /nonexistent` 或 `grep` 没匹配到）。

---

## 六、三个练习脚本存档

### 1. `demo.sh`（后台任务 + 循环 + 清理）
```bash
#!/bin/bash
set -euo pipefail

sleep 100 &
BG_PID=$!
echo "后台任务启动，PID = $BG_PID"

RUN=1
while [[ $RUN -le 3 ]]; do
    echo "第 $RUN 次运行通过"
    ((RUN++))
done

kill $BG_PID
echo "已清理后台任务 $BG_PID，全部结束！"
```

### 2. `check.sh`（接收 `$1` 检查文件是否存在）
```bash
#!/bin/bash
set -euo pipefail

if [[ -f "$1" ]]; then
    echo "文件 '$1' 存在！"
else
    echo "找不到文件 '$1'."
fi
```

### 3. `flaky.sh`（接收 `"$@"` 循环执行直至失败）
```bash
#!/bin/bash
set -euo pipefail

LOGFILE="test_runs_$(date +%s).log"
echo "日志保存到：$LOGFILE"

RUN=1
while "$@" > "$LOGFILE" 2>&1; do
    echo "第 $RUN 次通过"
    ((RUN++))
done

echo "在第 $RUN 次失败了！"
tail -n 20 "$LOGFILE"
```

---

## 七、练习题（第 3～18 题）参考命令速查

| 题号 | 考点 | 参考命令 / 要点 |
| --- | --- | --- |
| 3 | Glob 通配符 | `touch file1.txt file2.txt file10.txt a.txt b.txt` 后对比 `ls *.txt`、`ls file?.txt`、`ls {a,b,c}.txt` |
| 4 | 引号与转义 | `echo $'$!\n第二行'`（同时包含字面量 `$`、`!` 与换行） |
| 5 | 标准流重定向 | 分开：`ls /nonexistent /tmp > out.txt 2> err.txt`；合并：`ls /nonexistent /tmp > both.txt 2>&1` |
| 6 | `$?` / `&&` / `\|\|` | `[[ -d /tmp/mydir ]] \|\| mkdir /tmp/mydir` |
| 7 | `cd` 为何内建 | 子进程无法改变父进程（当前 Shell）的工作目录 |
| 8–9 | 参数与 `chmod +x` | 见上方 `check.sh`；先 `./check.sh test.txt` 观察 `Permission denied`，再 `chmod +x check.sh` |
| 10 | `set -x` 调试 | 临时改为 `set -xeuo pipefail`，运行观察 `+` 开头的实际执行命令 |
| 11 | 命令替换备份 | `cp test.txt "test_$(date +%Y-%m-%d).txt"` |
| 12 | 参数化脚本 | 见上方 `flaky.sh`，使用 `"$@"` 而非 `$1` |
| 13 | 扩展名 Top 5 | `find ~ -type f \| grep -oE '\.[a-zA-Z0-9]+$' \| sort \| uniq -c \| sort -rn \| head -n 5` |
| 14 | `xargs` 统计行数 | `find . -name "*.sh" -print0 \| xargs -0 wc -l` |
| 15 | `curl` 抓取统计 | `curl -sL https://missing-semester-cn.github.io/2026/ \| grep -oE 'href="[^"]*"' \| sort -u` |
| 16 | `jq` 解析 JSON | `curl -s https://microsoftedge.github.io/Demos/json-dummy-data/64KB.json \| jq -r '.[] \| select(.version > 6) \| .name'` |
| 17 | `awk` 过滤换列 | `printf 'a 50 x\nb 150 y\nc 200 z\n' \| awk '$2 > 100 {print $3, $2, $1}'` |
| 18 | 最常用命令 Top 10 | `history -a && awk '{print $1}' ~/.bash_history \| sort \| uniq -c \| sort -rn \| head -n 10` |
