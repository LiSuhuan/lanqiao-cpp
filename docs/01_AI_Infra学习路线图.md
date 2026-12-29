# 研一 → 2029 届大厂 AI Infra 执行手册（8 个月 · 每天 5~6 小时）

> **定位**：三年制硕士（2029 届毕业），2026 年 12 月起步，执行 **8:2 策略**（80% 主攻 **AI Infra**，20% 精选 [x86OS & TCP/IP](05_底层系统与嵌入式拓展_x86OS与TCPIP.md) 核心模块保底）。
> **投入强度**：**每天 5~6 小时**，8 个月打满字节/阿里/腾讯/小红书、DeepSeek/MiniMax/Kimi/智谱/阶跃及 NVIDIA/AMD/华为昇腾/平头哥/寒武纪/摩尔/地平线 的核心硬技能。
> **本机硬件**：WSL2 Ubuntu 24.04（已配好 `gcc 13.3 / cmake / ninja / gdb / qemu / nasm`）+ `RTX 3060 Laptop 6GB`（阶段 2 可直接练基础 CUDA）+ 实验室 `3090/4090`。
> **关键里程碑**：**2027.09–10 冲第一段日常实习** → **2028.03–05 冲 2029 届暑期转正（目标 50W–90W+ SSP）**。
> **配套文档**：[26 家大厂与芯片厂待遇及技术栈](02_26家大厂与芯片厂待遇及技术栈.md) · [C++ 编译链与大项目指南](03_C++编译链与大项目指南.md) · [大模型强化学习与 RL Infra 指南](04_大模型强化学习与RL_Infra指南.md) · [底层系统与嵌入式拓展](05_底层系统与嵌入式拓展_x86OS与TCPIP.md) · [英文技术资料与论文阅读指南](06_英文技术资料与论文阅读指南.md) · [高含金量实习项目选型与防烂大街指南](07_AI_Infra高含金量实习项目选型与防烂大街指南.md)

**零基础入口**。刚开始学 PyTorch 和 Transformer，可以先按 [第一个月的 PyTorch 与字符预测](#补充--第一个月的-pytorch-与字符预测) 起步，同时按 [每周算法练习](#补充--每周算法练习) 做第一周题目。

---

## 一、总体时间轴与每日切分

```mermaid
flowchart LR
    P1["阶段 1：地基满配<br/>2026.12 - 2027.02<br/>(2.5 个月 / ~75 天)"] --> P2["阶段 2：GPU/算子/DSL<br/>2027.03 - 2027.05<br/>(2.5 个月 / ~75 天)"]
    P2 --> P3["阶段 3：编译器+推理+RL<br/>2027.05 - 2027.08<br/>(3 个月 / ~90 天)"]
    P3 --> P4["阶段 4：日常实习<br/>2027.09 - 2028.03"]
    P4 --> P5["阶段 5：暑期转正 & 秋招<br/>2028.03 - 2028.10"]
```

**每天 5~6 小时固定切分**：
- **1.5h**：算法刷题（本仓库 `01_array` ~ `11_graph` → 力扣 Hot 100 → 每周 1~2 道 Hard）
- **3.0h**：按下面表格推进**当前步骤的动手代码 / 实验 / 源码**
- **0.5~1.0h**：阅读对应章节 / 论文 / 整理定量笔记到 GitHub

---

## 二、阶段 1：系统地基与算法满配（2026.12 – 2027.02，约 75 天）

| 步骤 | 预计周期 | 具体资料 / 直达链接（看到哪几章） | 要敲的代码 / 项目 | 验收标准（怎么算学完） |
|---|---|---|---|---|
| **1.1 算法与数据结构** | 全程贯穿（每天 1.5h） | • [代码随想录](https://programmercarl.com/)（数组→链表→哈希→字符串→栈队列→二叉树→回溯→贪心→DP→图论）<br>• [力扣 Hot 100](https://leetcode.cn/studyplan/top-100-liked/)<br>• [卡码网](https://kamacoder.com/)（图论与 ACM 输入输出） | 本仓库 `01_array/` ~ `11_graph/`（`01~05` 已预置骨架与 CPH） | Hot 100 独立过一遍；Medium 20 分钟 AC；能白板手撕 LRU(146)、快排、归并、链表翻转、滑动窗口、常见 DP |
| **1.2 Linux 与命令行基本功** | 第 1 周（5 天） | • [MIT Missing Semester](https://missing-semester-cn.github.io/)：**看 2026 版 4 节**——`1/12` 课程概览 + Shell 入门、`1/13` 命令行环境、`1/15` Debugging and Profiling、`1/16` Version Control and Git（英文原讲义直读为主，卡壳对照 2020 中文版）；再瞄一眼 **2020 版** `1/15` 编辑器 (Vim)（只学 `i / Esc / :wq / :q! / 搜索` 5 个动作）<br>• [AIInfraGuide 前置 · 第 1 章](https://caomaolufei.github.io/AIInfraGuide/) | VS Code `Remote-WSL` 连入已配好的 Ubuntu 24.04，熟悉 `ssh / tmux / htop / nvidia-smi / grep / perf` | 脱离鼠标完成建目录、编译、`tmux` 后台跑任务、`git push` |
| **1.3 现代 C++17 与内存池** | 第 2–4 周（18 天） | • [C++ 编译链与大项目指南](03_C++编译链与大项目指南.md)（全文精读）<br>• [learncpp.com](https://www.learncpp.com/)：智能指针、右值引用/移动语义、Lambda、模板、`std::thread/mutex/condition_variable/atomic` + `[仅速查]` [cppreference](https://en.cppreference.com/)（中文兜底：[《现代 C++ 教程》](https://changkun.de/modern-cpp/) 第 2/3/5/7 章、[cppreference 中文](https://zh.cppreference.com/)）<br>• [Modern CMake 入门](https://cliutils.gitlab.io/modern-cmake/)（前 3 章；中文兜底：[中文版](https://modern-cmake-cn.github.io/Modern-CMake-zh_CN/)）<br>• **代码随想录知识星球**：**`内存池 (C++)`**（★） | 用 **CMake + C++17** 跑通星球 **`内存池 (C++)`**（并顺手加上线程池与 False Sharing 基准测试，开 **ASan** 与 `gdb` 调试） | 项目零内存泄漏/零越界；能口述 `unique_ptr` vs `shared_ptr`、移动语义、缓存行伪共享、内存池与 **KV Cache 块管理** 的共通思想 |
| **1.4 20% 底层内功（OS + 网络库保底）** | 第 5–6 周（14 天） | • [底层系统与嵌入式拓展](05_底层系统与嵌入式拓展_x86OS与TCPIP.md)（只看标 ⭐ 的 4 块：虚拟内存分页、调度与锁、内存池/`pktbuf`、TCP/Socket）<br>• **代码随想录知识星球**：**`网络库 (C++)`（第二版优化，★★★）**<br>• 辅助：《[OSTEP](https://pages.cs.wisc.edu/~remzi/OSTEP/)》虚拟内存/分页/锁章节（中文兜底：[开源中文版](https://github.com/remzi-arpacidusseau/ostep-translations/tree/master/chinese)） | 重点吃透 **`网络库 (C++)`** 的 **Reactor 模型、One Loop Per Thread、epoll、Buffer、跨线程回调**（其余星球项目如分布式存储/DB/RPC/HTTP/Java/Agent 全部跳过，不分散 AI Infra 主线精力） | 能画出虚拟地址→页表→物理页映射；说清 Reactor/epoll 与内核 TCP 协议栈拷贝开销（为 PagedAttention 与 **RDMA Bypass** 铺路）；**退可稳拿传统 C++ 后端保底** |
| **1.5 PyTorch + Transformer + 定量手算** | 第 7–10 周（25 天） | • [AIInfraGuide · 前置知识 第 2–6 章](https://caomaolufei.github.io/AIInfraGuide/)（数学直觉、Transformer 全系列、PyTorch 快速入门、GPU 硬件概论、集合通信基础）<br>• 视频：Karpathy [Let's build GPT from scratch](https://www.youtube.com/watch?v=kCc8FmEb1nY)（原版直看为主，B 站有中字兜底）<br>• [PyTorch 60 Minute Blitz](https://pytorch.org/tutorials/beginner/deep_learning_60min_blitz.html)（中文兜底：[PyTorch 中文文档](https://pytorch.apachecn.org/)） | 在 WSL2 / 实验室卡上手写 **mini-Llama（Pre-Norm Decoder-only）**：RMSNorm + RoPE + Causal Self-Attention + SwiGLU FFN + **KV Cache**；跑一次完整训练循环 + `torch.cuda.memory_summary()` / `torch.profiler` | ① 白板默写 Block 结构与 `(B, S, D)` 维度；<br>② **定量手算**：7B 参数量（误差 ≤ 20%）、KV Cache 显存、以及「3B 模型跑 300 token/s 瓶颈是算力还是带宽」；<br>③ 看懂 `nvidia-smi topo -m` 与 Ring AllReduce 公式 `2(N-1)/N × 数据量` |

### 补充 · 第一个月的 PyTorch 与字符预测

| 周次 | 资料与阅读范围 | 动手与验收 |
|---|---|---|
| **第 1 周 · Linux 与 Python** | [MIT Missing Semester 2026](https://missing.csail.mit.edu/) 先看 1 月 12 日 Shell 和 1 月 13 日命令行环境。练习遇到问题时再看 1 月 15 日调试与性能分析、1 月 16 日 Git。可配合 [仓库里的 Shell 笔记](missing-semester/01_Shell工具与脚本.md)。 | 在 WSL 进入项目目录、建虚拟环境、运行脚本并保存日志。用 Python 实现字符 ↔ ID 字典，确认编码再解码能还原原文。 |
| **第 2 周 · PyTorch 最小训练循环** | [PyTorch Learn the Basics](https://docs.pytorch.org/tutorials/beginner/basics/intro.html) 按 **Tensors → Build the Neural Network → Autograd → Optimization** 学。只练张量、最小模型、前向、损失和更新。安装用 [官方选择器](https://pytorch.org/get-started/locally/)，这个月 CPU 足够。 | 打印并解释张量的形状和 dtype。手写一个简单分类训练步，理解梯度清零、反向传播和参数更新。 |
| **第 3 周 · 文本如何产生标签** | 《动手学深度学习》[从文本到词元](https://zh.d2l.ai/chapter_recurrent-neural-networks/text-sequence.html) 和 [语言模型](https://zh.d2l.ai/chapter_recurrent-neural-networks/language-model.html)，只读词表、下一词元预测和序列窗口。 | 对字符 ID 序列取窗口，把目标错开一位，例如输入 `[3, 8, 2, 5]`，目标 `[8, 2, 5, 1]`。先分训练和验证文本，再分别取窗口。 |
| **第 4 周 · Bigram** | [Karpathy 的 makemore 第一讲](https://www.youtube.com/watch?v=PaCmpygFfXo) 看相邻字符计数、采样、交叉熵和简单神经网络。 | 从计数版或 `nn.Embedding(V,V)` 版二选一，把模型跑起来。用神经网络版时，能解释输入和目标 `[B,T]`、logits `[B,T,V]`、标量 loss，确认模型能在一个固定小 batch 上学到东西。 |

第一个月的终点是一份能重跑、能逐步解释的字符预测脚本。第 4 周仍在熟悉 Python、张量或训练循环，就再用一周把这份脚本做完整。

### 补充 · Transformer 逐课路线

这里采纳工作区课程的 **01–16 → 23–24 → 25** 顺序，并给 PyTorch 补了前置。下表已经把任务和公开资料写入仓库，独立打开本文也能执行。第 17–22 课可放在小 GPT 之后，其中 GQA 可以先练读配置和算显存。第 1.5 节的 mini-Llama 可接在基础模型之后，按 RMSNorm → SwiGLU → RoPE → GQA 每次替换一个模块并验证。

| 顺序 | 对应课号 | 怎么读 | 动手与验收 |
|---|---|---|---|
| **字符预测与输入表示** | 01–04 | 完成上面的第一个月。然后看 [Let's Build GPT](https://www.youtube.com/watch?v=kCc8FmEb1nY) 开头到 bigram 的部分，从字符 ID、词表和 batch 读起。 | 在已有脚本上对照 `Embedding(V,V)` 与 `Embedding(V,D) + Linear(D,V)`。说清 ID、embedding 和 logits 的形状。 |
| **单头 → 多头因果注意力** | 05–09 | [D2L 查询、键和值](https://zh.d2l.ai/chapter_attention/queries-keys-values.html) 建直觉，再读 [缩放点积与 mask](https://d2l.ai/chapter_attention/attention-scoring.html) 和 [多头注意力](https://zh.d2l.ai/chapter_attention/multihead-attention.html)。卡在代码时，看 GPT 视频中历史平均到多头注意力的段落。 | 先手算加权和，再自己写 Q/K/V、点积、causal mask、softmax 和分头合头。固定输入和随机种子，FP32 下与 [PyTorch SDPA](https://docs.pytorch.org/docs/stable/generated/torch.nn.functional.scaled_dot_product_attention.html) 比较。改变未来 token，确认较早位置输出保持一致。 |
| **组装、训练、生成小 GPT** | 10–16 | [D2L Transformer](https://zh.d2l.ai/chapter_attention-mechanisms/transformer.html) 先读 FFN、残差和 LayerNorm；[nanoGPT 的 model.py](https://github.com/karpathy/nanoGPT/blob/master/model.py) 按 `Block → GPT.forward → generate` 看。原论文 [Attention Is All You Need](https://arxiv.org/abs/1706.03762) 可在代码跑通后回读图 1 和 §3。 | 用字符词表、位置 embedding 和两层 Pre-LN decoder block 跑训练。先在一个小 batch 上验证能拟合，再用固定训练/验证划分对照 bigram。保存、加载 checkpoint 后在 eval 模式比较同一输入的 logits，实现 greedy 生成。 |
| **给小 GPT 加 KV Cache** | 23–24 | [Hugging Face 缓存原理](https://huggingface.co/docs/transformers/main/en/cache_explanation) 先读 K/V 的保存与追加，然后读自回归生成过程。可以复用原始小 GPT 的 MHA 和位置 embedding。 | 单层先做 prompt prefill 和单步 decode，再接全模型。固定权重、token、位置和 dtype，逐步比较缓存路径与全前缀重算的最后位置 logits。再验证多步生成、新请求清空缓存和缓存占用。 |
| **读懂现代模型配置** | 17–22 按需选 | [LLaMA §2.2](https://arxiv.org/abs/2302.13971) 看 RMSNorm 和 SwiGLU，[RoFormer §3.2](https://arxiv.org/abs/2104.09864) 看 RoPE 的二维旋转，[GQA 论文](https://arxiv.org/abs/2305.13245) 看图 2 和方法。需要 tokenization 时再读 [HF BPE 指南](https://huggingface.co/learn/llm-course/chapter6/5)。 | 先从模型配置里找出层数、隐藏维度、Q 头数、KV 头数和 head dim。想深入实现时，一次替换一个模块，保留原模型作对照。 |
| **性能分析** | 25 | 接到阶段 2。先测自己的小 GPT，环境准备好以后再测推理服务。 | 预热后分别记录 prefill 和 decode，记录形状、dtype、显存和测量范围。 |

在相同长度、无滑动窗口、稠密 KV 的简化情况下，**KV 数据字节数 ≈ 2 × 层数 × batch × 缓存长度 × KV 头数 × head dim × 元素字节数**。GQA 场景用 KV 头数。实际峰值还受权重、工作区、分配器、按块取整和服务预留影响。第一次先算自己小模型的缓存，再对照一个真实模型配置。

### 补充 · 每周算法练习

从你开始执行路线的那周算起。第一轮 14 周，和 PyTorch、Transformer、CUDA 主线并行。起步可每周投入 **4–6 小时**，刷题需要更多练习时可采用原版每天 1.5 小时的安排。每周可以安排三次 60–75 分钟的新题练习，加一次 60–75 分钟的复盘。基础较弱时先做核心栏的前两题，下一周先复做一道。前五周优先用仓库的 C++ 骨架和 CPH 样例，专题讲解查 [代码随想录](https://programmercarl.com/)，后续题按题号在力扣找，或从 [Hot 100](https://leetcode.cn/studyplan/top-100-liked/) 按专题进入。

| 周 | 专题 | 核心题，按顺序做 | 有余力再做 | 复盘任务 |
|---|---|---|---|---|
| **1** | [数组与二分](../01_array/) | **704** 二分查找、**35** 搜索插入位置 | **27** 移除元素 | 用空数组、单元素和目标落在两端的样例，解释区间定义和返回下标。 |
| **2** | [链表](../02_linked_list/) | **203** 移除链表元素、**206** 反转链表、**19** 删除链表的倒数第 N 个结点 | **142** 环形链表 II | 隔两天重写 206，口述更新指针的顺序。 |
| **3** | [哈希表](../03_hash_table/) | **1** 两数之和、**242** 有效的字母异位词、**49** 字母异位词分组 | **349** 两个数组的交集 | 对比频次数组、集合和哈希表各适用的输入。 |
| **4** | [字符串](../04_string/)、双指针与滑动窗口 | **344** 反转字符串、**209** 长度最小的子数组 | **3** 无重复字符的最长子串 | 写出窗口何时扩大、何时收缩，说明 209 利用的正数条件。 |
| **5** | [栈与队列](../05_stack_queue/) | **20** 有效的括号、**150** 逆波兰表达式求值、**232** 用栈实现队列 | **1047** 删除字符串中的所有相邻重复项 | 手推一次出栈顺序，解释 232 搬运元素的摊还复杂度。 |
| **6** | 二叉树遍历 | **104** 二叉树的最大深度、**226** 翻转二叉树、**102** 二叉树的层序遍历 | **94** 二叉树的中序遍历 | 对同一棵树分别画递归调用和 BFS 队列。 |
| **7** | 二叉搜索树与树递归 | **98** 验证二叉搜索树、**236** 二叉树的最近公共祖先 | **543** 二叉树的直径 | 说明递归函数的返回值、终止条件和父节点怎样用子树结果。 |
| **8** | 回溯 | **78** 子集、**46** 全排列、**39** 组合总和 | **77** 组合 | 画搜索树，说明何时记录答案、怎样撤销状态和避免重复选取。 |
| **9** | 排序、区间与贪心 | **121** 买卖股票的最佳时机、**56** 合并区间、**55** 跳跃游戏 | **45** 跳跃游戏 II | 手推排序后的区间扫描，解释 55 为什么只要维护最远可达位置。 |
| **10** | 一维动态规划 | **70** 爬楼梯、**198** 打家劫舍、**322** 零钱兑换 | **746** 使用最小花费爬楼梯 | 先写状态定义、初值和转移，再写代码。 |
| **11** | 背包与子序列 | **416** 分割等和子集、**300** 最长递增子序列 | **1143** 最长公共子序列 | 用一个例子说明 416 的容量循环为什么倒序。 |
| **12** | 图遍历与拓扑排序 | **200** 岛屿数量、**994** 腐烂的橘子、**207** 课程表 | **695** 岛屿的最大面积 | 复做一道网格题，标清入队时机、访问标记和距离定义。 |
| **13** | 堆与单调栈 | **347** 前 K 个高频元素、**739** 每日温度 | **215** 数组中的第 K 个最大元素、**239** 滑动窗口最大值 | 解释堆顶保留什么，或者为什么单调栈存下标。 |
| **14** | 面试综合复盘 | **146** LRU 缓存、手写快排 | **148** 排序链表 | 从二分、树、DP 或图中各选薄弱题型，做一次 45 分钟两题限时练习。 |

每周记录题号、完成方式和易错点。把题目标成独立完成、看提示后完成或待重做，再写一句边界条件或复杂度。周末关掉题解重写一道卡过的题。隔一周用 [卡码网](https://kamacoder.com/) 或本仓库选一道写 ACM 输入输出。第一轮结束后，每周保留 **2 道高频旧题 + 1 道薄弱题**。进入投递前 4 周，用每周一次 45–60 分钟的限时模拟替换一组练习，项目时间紧时优先复做易错题。

---

## 三、阶段 2：GPU 架构 + CUDA / PTX / CuTe + Triton / TileLang（2027.03 – 2027.05，约 75 天）

> **本阶段核心产出（拒绝烂大街模板）**：① 建个人算子工程仓 **`cuda-cute-triton-ops`**（用 [xlite-dev/LeetCUDA](https://github.com/xlite-dev/LeetCUDA) 作参照基准，沉淀到 Tensor Core MMA + FP8/W4A16，**直接为阶段 3 `mini-sglang-opt` 供弹**）；② **2027.04 中旬起注册 [GPU MODE Popcorn](https://github.com/gpu-mode/reference-kernels)**（`popcorn-cli` 每日免费 100 次远程 A100/H100/B200/MI355X 评测），开始冲击公开算子榜单；③ **2027.03–04 顺手给目标社区提 1~2 个热身 PR，为 2027 开源之夏（OSPP）铺路**。

| 步骤 | 预计周期 | 具体资料 / 直达链接 | 要敲的代码 / 项目 | 验收标准（怎么算学完） |
|---|---|---|---|---|
| **2.1 GPU 硬件与 CUDA 基础** | 第 1–2 周（12 天） | • [AIInfraGuide · CUDA 第 1–2 章](https://caomaolufei.github.io/AIInfraGuide/)（编程模型、内存模型、Warp、Occupancy、同步/原子操作）<br>• 书籍：《Programming Massively Parallel Processors (PMPP)》第 4 版 **Ch 1–6**（原版直读为主，卡壳用中译本/双语 PDF 兜底）<br>• `[仅速查]` [NVIDIA CUDA Programming Guide](https://docs.nvidia.com/cuda/cuda-c-programming-guide/) | 在 `RTX 3060`（WSL2）或实验室卡上装好 CUDA Toolkit，写 **Vector Add** + **32×32 矩阵转置（先制造 32-way Bank Conflict，再 `+1` padding 归零）** | 讲清 `thread/warp/block/grid/SM`、**SIMT vs SIMD**、HBM/L2/Shared/Register 层级、`GPU-Util` ≠ `SM Active`；`ncu` 验证转置 Bank Conflict 降为 0 |
| **2.2 经典访存算子：Reduce / Softmax / RMSNorm** | 第 3–4 周（14 天） | • [AIInfraGuide · CUDA 第 3、5 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 论文：*Online normalizer calculation for softmax*（NVIDIA，原版直读）<br>• 博客：OneFlow *如何实现高效的 Softmax CUDA kernel*（中文补充） | ① **Reduce 三连**：原子加 → Shared 树形归约 → Warp Shuffle（`__shfl_down_sync`）；<br>② **Naive Softmax → Online Softmax**；<br>③ **RMSNorm**（思考能否像 FA 一样做 single-pass / tiling） | 3 版 Reduce 跑 `ncu` 对比带宽利用率，说清每步省掉什么开销；手算并达到显卡理论显存带宽的 **80%+** |
| **2.3 算子之王：GEMM 逐级优化** | 第 5–6 周（16 天） | • [AIInfraGuide · CUDA 第 4 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 必跟项目：[siboehm/SGEMM_CUDA](https://github.com/siboehm/SGEMM_CUDA) & 博客 [How to Optimize a CUDA Matmul Kernel](https://siboehm.com/articles/22/CUDA-MMM)（Kernel 1–10，原版直读为主，卡壳查中文拆解）<br>• 算子武器库：[xlite-dev/LeetCUDA](https://github.com/xlite-dev/LeetCUDA)（HGEMM MMA/Swizzle 参照基准）；`[仅速查]` [NVIDIA/cutlass](https://github.com/NVIDIA/cutlass) | 从 Naive SGEMM 一路优化到：**Shared Tiling → 1D/2D Register Tiling → `float4` 向量化 → 双缓冲 → Tensor Core (WMMA/MMA)**；顺手在 **GPU MODE `pmpp_v3`** 提交 Matmul 热身打榜 | `1024×1024`（及 `4096×4096`）达到 **cuBLAS 50%+**（HGEMM MMA 冲 80%+ 更佳）；**能不背答案现场推分块维度、共享内存大小和算术强度** |
| **2.4 FlashAttention V1/V2 + PTX/汇编剖析** | 第 7–8 周（14 天） | • [AIInfraGuide · CUDA 第 6 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 论文：*FlashAttention V1* / *V2* / *V3*（`arXiv HTML` 原版直读 V1/V2 伪代码与 V3 流水线，卡壳再看中文精读）<br>• `[仅速查]` [Nsight Compute Guide](https://docs.nvidia.com/nsight-compute/)、[Nsight Systems Guide](https://docs.nvidia.com/nsight-systems/)（按指标名查） | ① 用 CUDA 写出**简化版 Forward FlashAttention**（FP16/FP32，小 `head_dim=64`，对照 `LeetCUDA` `flash-attn`）；<br>② 用 `ptxas -v` / `cuobjdump -sass` 分析自己 GEMM/FA 的寄存器数、Spill 与访存指令 | ① 白板推导 FA V1（外 KV 内 Q）vs V2（外 Q 内 KV）与 `O(N²)→O(N)` 显存下降；<br>② 说清 **第三类瓶颈**（SFU `exp`/Latency-bound/Wave Quantization/Warp Stall）；<br>③ 用 `nsys`+`ncu` 写出一篇优化复盘 |
| **2.5 新一代 DSL + CS336 Triton 验收 + GPU MODE 开打** | 第 9–10 周（14 天） | • [OpenAI Triton 官方教程](https://triton-lang.org/main/getting-started/tutorials/index.html)（前 4 篇原版直读；中文兜底：[Triton 中文站](https://triton.hyper.ai/)）<br>• [Stanford CS336 Assignment 2](https://github.com/stanford-cs336/assignment2-systems)（Triton FlashAttention-2 前向+反向 `pytest`）<br>• [CuTe 官方文档](https://github.com/NVIDIA/cutlass/tree/main/media/docs/cpp/cute) · `tile-ai/tilelang` · [gpu-mode/reference-kernels](https://github.com/gpu-mode/reference-kernels) | ① 跑绿 **CS336 Triton FlashAttention-2（前向+反向）** 单测；<br>② CuTe 重写 1 版 Tiled GEMM（理解 Layout/Swizzle）+ TileLang 复现 1 个示例；<br>③ 在 **GPU MODE** 选定 1~2 个前沿榜（如 `nvfp4_gemm` / `mixed-mla` / `moe-mxfp4` / `gated_deltanet`）迭代冲榜 | ① CS336 `test_attention.py` 全绿；② 清晰对比 **CUDA C++ / CuTe / Triton / TileLang**；③ 拿到可公开验证的 **GPU MODE 排行榜提交记录与 `ncu` 调优笔记** |

### 补充 · CUDA 环境与性能测量练习

先在 WSL2 检查 `nvidia-smi` 和 PyTorch CUDA 是否可用。进入 CUDA C++ 时再按 [NVIDIA CUDA on WSL 指南](https://docs.nvidia.com/cuda/wsl-user-guide/) 安装所需工具，并跑一次最小 kernel。用 [Nsight Compute 环境要求](https://docs.nvidia.com/nsight-compute/ReleaseNotes/topics/system-requirements.html) 确认 WSL 驱动和性能计数器支持，遇到限制时可在实验室原生 Linux 做 profiling。不同 GPU 的性能数据分别记录。

微基准报告至少包含 **正确性对照 → 预热与计时范围 → 多个典型形状 → 一条 profiler 证据**。GPU kernel 用 CUDA events 或正确处理同步后计时。报告实际测值和实验条件，峰值带宽和 cuBLAS 比例用于解释结果。保留结果变差或收益很小的形状。做一次粗略 [Roofline](https://jax-ml.github.io/scaling-book/roofline/) 估算，把计算量÷算力、搬运字节÷带宽与实测耗时对照。例如，密集 3B 模型若在 batch 1、FP16 下每个 decode step 从显存读取一遍全部权重，300 token/s 仅权重读取就约需 1.8 TB/s。上下文、量化和 batch 会改变估算，结合 profiler 判断实际瓶颈。

把第 25 课接到阶段 2。先测自己的小 GPT，再选 [Mini-SGLang](https://github.com/sgl-project/mini-sglang) 或 [vLLM](https://docs.vllm.ai/en/stable/getting_started/installation/gpu/) 跑一次小模型服务。先跑单请求，再固定输入和输出长度扫少量并发。记下首 token 延迟、输出 token 耗时、吞吐和峰值显存。用 [Nsight Systems](https://docs.nvidia.com/nsight-systems/) 观察 CPU/GPU 时间线，再用 [Nsight Compute](https://docs.nvidia.com/nsight-compute/) 查一个热点内核。

---

## 四、阶段 3：AI 编译器 + 推理引擎 + 分布式 + RL Infra（2027.05 – 2027.08，约 90 天）

> **本阶段王炸双产出（已选定 [07 指南](07_AI_Infra高含金量实习项目选型与防烂大街指南.md) 方案 A，预算优先砸 ¥300–¥1000 按小时租多卡 4090/A800/H800 跑真机实验）**：
> 1. **简历项目 1（核心系统 + 算子压舱石）**：**`mini-sglang-opt`**——基于 [sgl-project/mini-sglang](https://github.com/sgl-project/mini-sglang) 深度工业二开，打穿官方源码实测空白：**① FP8 (E4M3) / W4A16 量化 Linear + FP8 KV Cache 写入 CUDA Kernel（改造 `store.cu`）；② HiCache（GPU ↔ CPU Pinned Memory 双流异步分层 KV 卸载）；③ 可选加 SLO-Aware 调度或 MLA**，在真实 WildChat / Qwen Trace 上跑出完整 `nsys`/`ncu` 定量闭环。
> 2. **简历项目 2（零撞车公开门票）**：**GPU MODE 全球算子打榜战绩** + **2027 开源之夏（OSPP，4–6 月申请、7–9 月结项）/ 1~3 个头部真实合并 PR**。

| 步骤 | 预计周期 | 具体资料 / 直达链接 | 要敲的代码 / 项目 | 验收标准（怎么算学完） |
|---|---|---|---|---|
| **3.1 AI 编译器基础（LLVM / MLIR / `torch.compile`）** | 第 1–2 周（14 天） | • [LLVM Kaleidoscope 教程](https://llvm.org/docs/tutorial/)（Ch 1–4 原版直读建立 IR/SSA/Pass 概念；中文兜底：[中文参考](https://github.com/Hanseltu/kaleidoscope-tutorial)）<br>• [MLIR 官方 Toy Tutorial](https://mlir.llvm.org/docs/Tutorials/Toy/)（原版跑通 Ch 1–5；中文兜底：[中文参考](https://github.com/hunterzju/llvm-tutorial)）<br>• [PyTorch `torch.compile` 官方指南](https://pytorch.org/tutorials/intermediate/torch_compile_tutorial.html)（原版直读） | 在 WSL2 编译跑通 MLIR Toy Tutorial（或写 1 个最小 Dialect/Pass Demo）；用 `torch.compile` 对阶段 1 的 mini-Llama 测速并抓一次 **Graph Break** | 讲清前端→中端 IR/Pass→后端分工、SSA 形式、MLIR Dialect/Lowering、以及 Dynamo/AOTAutograd/Inductor 职责 |
| **3.2 推理引擎深度二开（上）：`mini-sglang` 架构与 HiCache 异构 KV 卸载** | 第 3–5 周（21 天） | • **3 天启蒙对照**：`nano-vllm` + [jmaczan/tiny-vllm](https://github.com/jmaczan/tiny-vllm)（C++17/CUDA PagedAttention 极简版，**不写进主项目**）<br>• **主战场底座**：[sgl-project/mini-sglang](https://github.com/sgl-project/mini-sglang)（精读 `scheduler.py` / `radix_cache.py` / `graph.py` / `store.cu` / `qwen3_moe.py`）<br>• 架构参照：[LMCache](https://github.com/LMCache/LMCache) · [Mooncake](https://github.com/kvcache-ai/Mooncake) · [LMSYS Blog](https://lmsys.org/blog/) · [AIInfraGuide 推理篇](https://caomaolufei.github.io/AIInfraGuide/) | ① 在 3090/4090 跑通 `mini-sglang`（`Qwen3-8B` / `Qwen3-MoE`）；<br>② **核心二开 1（填补 `kvcache/base.py:64` & `prefill.py:43` 官方 TODO）**：实现 **HiCache（GPU ↔ CPU Pinned Memory 异步分层 KV 卸载与预取）**，在仓库自带 WildChat / Qwen Trace 上压测对比 **TTFT / TPOT / Cache 命中率** | ① 能画出 ZMQ 多进程控制面 + RadixTree + Overlap Scheduling + CUDA Graph 数据流；<br>② 实测证明多轮长上下文下 HiCache 双流异步卸载显著降低 TTFT 与重算开销；<br>③ 用 `nsys` 验证 Copy Stream 与 Compute Stream 真正重叠 |
| **3.3 推理引擎深度二开（下）：量化全栈算子接入 `mini-sglang` 与投机解码** | 第 6–7 周（12 天） | • [AIInfraGuide · 推理优化 第 4–5 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 论文（`arXiv HTML` 原版三遍法，兜底见 [06 指南](06_英文技术资料与论文阅读指南.md)）：*AWQ*、*KIVI*、*EAGLE* / *Medusa* | **核心二开 2（填补全仓 `quant=0` 空白）**：<br>① 改造 `mini-sglang` 的 `layers/linear.py` 接入自定义 **FP8 (E4M3) 或 W4A16 量化 GEMV/GEMM Kernel**（4090 原生支持 FP8）；<br>② 改造 `kernel/csrc/jit/store.cu` 实现 **FP8 KV Cache 实时量化写入**；<br>③ 实测 FP16 vs W4A16/FP8 + FP8-KV 的显存、最大并发、TPOT 与 PPL 精度，并抓 `ncu` 报告 | 讲清 **FP8 (E4M3/E5M2) vs INT8/INT4 数值分布与反量化开销**、Outlier 问题、KIVI 非对称量化与投机解码边界；拿出真实自研内核端到端加速曲线（**可直接反手给 `mini-sglang` 提 PR**） |
| **3.4 分布式训练（CS336 FSDP 验收）、GPU 代际与 NCCL/RDMA** | 第 8–9 周（10 天） | • [Stanford CS336 Assignment 2](https://github.com/stanford-cs336/assignment2-systems)（`test_ddp.py` / `test_fsdp.py` / `test_sharded_optimizer.py`）<br>• [AIInfraGuide · 分布式训练](https://caomaolufei.github.io/AIInfraGuide/) · 开源书 [bojieli/ai-infra-book](https://github.com/bojieli/ai-infra-book)<br>• 论文（`arXiv HTML` 原版三遍法）：*Megatron-LM*、*DeepSeek-V3/R1*（**MLA / FP8 / DualPipe / DeepEP**）；`[仅速查]` Hopper / Blackwell 白皮书 | 弹性租双卡/四卡 4090 或 A800 云机（按小时仅几十元）：<br>① 跑绿 **CS336 Async DDP + Full FSDP + ZeRO-1** `pytest` 验收；<br>② 实测 `mini-sglang --tp 2` 多卡 TP 与 `NCCL_DEBUG=INFO` 通信剖析 | 说清 **ZeRO-3 / FSDP `fwd` vs `bwd` 通信与计算耗时差**、**Ampere→Hopper→Blackwell + FA v1–v4** 演进、NCCL Ring/Tree 与 **RDMA 零拷贝/QP/MR/GPUDirect** |
| **3.5 RL Infra 实战（`TRL` + `veRL`）** | 第 10 周（10 天） | • [大模型强化学习与 RL Infra 指南](04_大模型强化学习与RL_Infra指南.md)（全文精读）<br>• 论文（`arXiv HTML` 原版三遍法）：*DeepSeekMath/R1*（GRPO）、*DAPO*、*HybridFlow (veRL)*<br>• 仓库：[huggingface/trl](https://github.com/huggingface/trl)、[verl-project/verl](https://github.com/verl-project/verl) | ① 单卡用 `TRL (GRPOTrainer)` 跑通 `Qwen 0.5B/1.5B + GSM8K`，记录 Rollout vs Train 耗时占比；<br>② 读透 `veRL` 的 `ray_trainer.py`、`DataProto`、`WorkerGroup` 及 `SGLang/vLLM` 权重同步路径 | 讲清 `PPO（4模型）→ DPO → GRPO（砍 Critic）→ DAPO` 演进、`veRL` 单控制器 + Hybrid Engine、GPU P2P/NCCL 权重同步、共卡 vs 分离、Agentic RL Sandbox & Loss Mask |
| **3.6 国产卡生态 + OSPP 2027 / 开源 PR / GPU MODE 收官冲刺** | 第 11–13 周（23 天） | • [26 家大厂与芯片厂待遇及技术栈](02_26家大厂与芯片厂待遇及技术栈.md)<br>• 官方文档概览：华为昇腾 `CANN / Ascend C / HCCL`、寒武纪 `CNCL / MLU-Link`、AMD `ROCm / HIP`（`[仅速查]`）<br>• 英文 Issue/PR 沟通模板见 [06 指南](06_英文技术资料与论文阅读指南.md) 第 5 节 | ① 推进 **开源之夏（OSPP 2027）** 课题结项或向 **`sgl-project/mini-sglang` / `vLLM` / `SGLang` / `LMCache` / `Mooncake` / `FlashInfer` / `FlashRT` / `TileLang` / `veRL` / `InfiniLM`** 合并 **1~3 个真实 PR**（优先把 `mini-sglang-opt` 干净特性上游回馈）；<br>② 整理 **GPU MODE** 冲榜复盘与 `mini-sglang-opt` 英文 README + 架构图 + 压测图 | 简历定稿：**`mini-sglang-opt` 深度工业二开（HiCache + FP8/W4A16 量化 + `nsys`/`ncu`）+ 1~3 个头部合并 PR / OSPP + GPU MODE 公开榜单战绩**，彻底告别同质化简历 |

### 补充 · 分层 KV Cache 实作与压测

- **实作顺序**。阅读 [SGLang HiCache 设计](https://docs.sglang.io/docs/advanced_features/hicache_design)，理解 GPU、CPU 层的块索引、生命周期和预取。固定 Mini-SGLang 上游 commit，先用单卡小模型复现原版，再做容量有上限的 CPU 缓存。先验证同步下刷、命中恢复和 miss 后重算；接异步传输时，用事件明确拷贝完成与释放 GPU 页之间的顺序。
- **验证与测量**。固定模型、精度、后端、输入输出长度与请求到达方式，分别测高前缀复用、低复用、频繁淘汰三组负载。对照原版、同步缓存和异步版本，记录 p50/p95 TTFT、TPOT、吞吐、命中率、重算量和 CPU/GPU 内存占用。用时间线解释何时从 CPU 恢复划算、何时拷贝变成瓶颈。
- **开始前查版本**。阶段 2 的 CS336 测试名、阶段 3 的源码行号、GPU MODE 的配额、OSPP 的日期和云卡价格都可能变动。实验前核对课程 handout、上游 commit 与当期公告。

---

## 五、阶段 4 & 5：冲日常实习 → 暑期转正 → 2029 届秋招

- **2027.09 – 2028.03（研二日常实习）**：拿着 2 个项目 + PR 通投 [02_26家大厂与芯片厂待遇及技术栈.md](02_26家大厂与芯片厂待遇及技术栈.md) 里的互联网/大模型/芯片厂 T0–T2，目标补齐学校里摸不到的 **多机多卡集群、RDMA/RoCE、线上 PD 分离与故障恢复**。
- **2028.03 – 2028.10（暑期转正 & 秋招）**：主攻带转正名额的暑期实习冲 **50W–90W+ SSP**，同步投递传统基础架构 / C++ 后端 / 芯片软件栈保底。
