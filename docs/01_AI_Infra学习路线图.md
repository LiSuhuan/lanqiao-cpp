# 研一 → 2029 届大厂 AI Infra 执行手册（8 个月 · 每天 5~6 小时）

> **定位**：三年制硕士（2029 届毕业），2026 年 12 月起步，执行 **8:2 策略**（80% 主攻 **AI Infra**，20% 精选 [x86OS & TCP/IP](05_底层系统与嵌入式拓展_x86OS与TCPIP.md) 核心模块保底）。
> **投入强度**：**每天 5~6 小时**，8 个月打满字节/阿里/腾讯/小红书、DeepSeek/MiniMax/Kimi/智谱/阶跃及 NVIDIA/AMD/华为昇腾/平头哥/寒武纪/摩尔/地平线 的核心硬技能。
> **本机硬件**：WSL2 Ubuntu 24.04（已配好 `gcc 13.3 / cmake / ninja / gdb / qemu / nasm`）+ `RTX 3060 Laptop 6GB`（阶段 2 可直接练基础 CUDA）+ 实验室 `3090/4090`。
> **关键里程碑**：**2027.09–10 冲第一段日常实习** → **2028.03–05 冲 2029 届暑期转正（目标 50W–90W+ SSP）**。
> **配套文档**：[26 家大厂与芯片厂待遇及技术栈](02_26家大厂与芯片厂待遇及技术栈.md) · [C++ 编译链与大项目指南](03_C++编译链与大项目指南.md) · [大模型强化学习与 RL Infra 指南](04_大模型强化学习与RL_Infra指南.md) · [底层系统与嵌入式拓展](05_底层系统与嵌入式拓展_x86OS与TCPIP.md) · [英文技术资料与论文阅读指南](06_英文技术资料与论文阅读指南.md)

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

---

## 三、阶段 2：GPU 架构 + CUDA / PTX / CuTe + Triton / TileLang（2027.03 – 2027.05，约 75 天）

> **统一产出仓库**：建一个 GitHub 仓库 **`cuda-cute-triton-ops`**，下面每一步写完都往里放代码 + Benchmark 脚本 + `ncu`/`nsys`/`ptxas` 分析截图，**这就是你简历上最硬的项目 1**。

| 步骤 | 预计周期 | 具体资料 / 直达链接 | 要敲的代码 / 项目 | 验收标准（怎么算学完） |
|---|---|---|---|---|
| **2.1 GPU 硬件与 CUDA 基础** | 第 1–2 周（12 天） | • [AIInfraGuide · CUDA 第 1–2 章](https://caomaolufei.github.io/AIInfraGuide/)（编程模型、内存模型、Warp、Occupancy、同步/原子操作）<br>• 书籍：《Programming Massively Parallel Processors (PMPP)》第 4 版 **Ch 1–6**（原版直读为主，卡壳用中译本/双语 PDF 兜底）<br>• `[仅速查]` [NVIDIA CUDA Programming Guide](https://docs.nvidia.com/cuda/cuda-c-programming-guide/) | 在 `RTX 3060`（WSL2）或实验室卡上装好 CUDA Toolkit，写 **Vector Add** + **32×32 矩阵转置（先制造 32-way Bank Conflict，再 `+1` padding 归零）** | 讲清 `thread/warp/block/grid/SM`、**SIMT vs SIMD**、HBM/L2/Shared/Register 层级、`GPU-Util` ≠ `SM Active`；`ncu` 验证转置 Bank Conflict 降为 0 |
| **2.2 经典访存算子：Reduce / Softmax / RMSNorm** | 第 3–4 周（14 天） | • [AIInfraGuide · CUDA 第 3、5 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 论文：*Online normalizer calculation for softmax*（NVIDIA，原版直读）<br>• 博客：OneFlow *如何实现高效的 Softmax CUDA kernel*（中文补充） | ① **Reduce 三连**：原子加 → Shared 树形归约 → Warp Shuffle（`__shfl_down_sync`）；<br>② **Naive Softmax → Online Softmax**；<br>③ **RMSNorm**（思考能否像 FA 一样做 single-pass / tiling） | 3 版 Reduce 跑 `ncu` 对比带宽利用率，说清每步省掉什么开销；手算并达到显卡理论显存带宽的 **80%+** |
| **2.3 算子之王：GEMM 逐级优化** | 第 5–6 周（16 天） | • [AIInfraGuide · CUDA 第 4 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 必跟项目：[siboehm/SGEMM_CUDA](https://github.com/siboehm/SGEMM_CUDA) & 博客 [How to Optimize a CUDA Matmul Kernel](https://siboehm.com/articles/22/CUDA-MMM)（Kernel 1–10，原版直读为主，卡壳查中文拆解）<br>• 进阶参考：`[仅速查]` [NVIDIA/cutlass](https://github.com/NVIDIA/cutlass)（仅看文档与结构） | 从 Naive SGEMM 一路优化到：**Shared Tiling → 1D/2D Register Tiling → `float4` 向量化 → 双缓冲 → Tensor Core (WMMA)** | `1024×1024`（及 `4096×4096`）达到 **cuBLAS 50%+**（能冲到 70–80% 更佳）；**能不背答案现场推分块维度、共享内存大小和算术强度** |
| **2.4 FlashAttention V1/V2 + PTX/汇编剖析** | 第 7–8 周（14 天） | • [AIInfraGuide · CUDA 第 6 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 论文：*FlashAttention V1* / *V2* / *V3*（`arXiv HTML` 原版直读 V1/V2 伪代码与 V3 流水线，卡壳再看中文精读）<br>• `[仅速查]` [Nsight Compute Guide](https://docs.nvidia.com/nsight-compute/)、[Nsight Systems Guide](https://docs.nvidia.com/nsight-systems/)（按指标名查） | ① 用 CUDA 写出**简化版 Forward FlashAttention**（FP16/FP32，小 `head_dim=64`）；<br>② 用 `ptxas -v` / `cuobjdump -sass` 分析自己 GEMM/FA 的寄存器数、Spill 与访存指令 | ① 白板推导 FA V1（外 KV 内 Q）vs V2（外 Q 内 KV）与 `O(N²)→O(N)` 显存下降；<br>② 说清 **第三类瓶颈**（SFU `exp`/Latency-bound/Wave Quantization/Warp Stall）；<br>③ 用 `nsys`+`ncu` 写出一篇优化复盘 |
| **2.5 新一代 DSL：Triton + CuTe + TileLang** | 第 9–10 周（14 天） | • [OpenAI Triton 官方教程](https://triton-lang.org/main/getting-started/tutorials/index.html)（前 4 篇原版直读；中文兜底：[Triton 中文站](https://triton.hyper.ai/)）<br>• [CuTe 官方文档（CUTLASS 3.x）](https://github.com/NVIDIA/cutlass/tree/main/media/docs/cpp/cute)（原版直读为主，Layout/Swizzle 卡壳查知乎精读兜底）<br>• **TileLang**：GitHub 搜索 `tile-ai/tilelang` 看官方 README 与 GEMM/FA 示例 | ① Triton 重写 Fused Softmax / RMSNorm / Fused Attention；<br>② CuTe 重写 1 版 Tiled GEMM（理解 Layout/Swizzle）；<br>③ TileLang 复现 1 个 GEMM 或 Attention 示例 | 能在面试中清晰对比 **CUDA C++ / CuTe / Triton / TileLang** 的编程抽象、适用场景与性能差异 |

---

## 四、阶段 3：AI 编译器 + 推理引擎 + 分布式 + RL Infra（2027.05 – 2027.08，约 90 天）

> **统一产出**：① **项目 2**（基于 `vLLM`/`SGLang`/`veRL` 的端到端性能优化实验报告）；② **1~3 个真实合并的开源 PR**。

| 步骤 | 预计周期 | 具体资料 / 直达链接 | 要敲的代码 / 项目 | 验收标准（怎么算学完） |
|---|---|---|---|---|
| **3.1 AI 编译器基础（LLVM / MLIR / `torch.compile`）** | 第 1–2 周（14 天） | • [LLVM Kaleidoscope 教程](https://llvm.org/docs/tutorial/)（Ch 1–4 原版直读建立 IR/SSA/Pass 概念；中文兜底：[中文参考](https://github.com/Hanseltu/kaleidoscope-tutorial)）<br>• [MLIR 官方 Toy Tutorial](https://mlir.llvm.org/docs/Tutorials/Toy/)（原版跑通 Ch 1–5；中文兜底：[中文参考](https://github.com/hunterzju/llvm-tutorial)）<br>• [PyTorch `torch.compile` 官方指南](https://pytorch.org/tutorials/intermediate/torch_compile_tutorial.html)（原版直读） | 在 WSL2 编译跑通 MLIR Toy Tutorial（或写 1 个最小 Dialect/Pass Demo）；用 `torch.compile` 对阶段 1 的 mini-Llama 测速并抓一次 **Graph Break** | 讲清前端→中端 IR/Pass→后端分工、SSA 形式、MLIR Dialect/Lowering、以及 Dynamo/AOTAutograd/Inductor 职责 |
| **3.2 推理引擎源码：`nano-vllm` → `vLLM` / `SGLang`** | 第 3–5 周（21 天） | • [AIInfraGuide · 推理优化 第 1–3、6–7 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 源码：[vllm-project/vllm](https://github.com/vllm-project/vllm) & [sgl-project/sglang](https://github.com/sgl-project/sglang)<br>• [LMSYS Blog](https://lmsys.org/blog/)（原版直读 RadixAttention、PD 分离、SGLang 调度） | ① 按 `AIInfraGuide` 逐文件读透 **`nano-vllm`**；<br>② 在 3090/4090 上部署 `vLLM` / `SGLang` 跑 `Qwen2.5-7B`，压测并画出 **TTFT / TPOT / Throughput** 曲线，验证 Prefix Cache 与 Chunked Prefill 收益 | 能画出 **控制面（Scheduler / BlockManager）vs 数据面（ModelRunner / CUDA Graph / NCCL）** 架构图；说清 PagedAttention、Continuous Batching、RadixAttention、PD 解耦与 Goodput/SLO |
| **3.3 量化全栈与投机解码** | 第 6 周（7 天） | • [AIInfraGuide · 推理优化 第 4–5 章](https://caomaolufei.github.io/AIInfraGuide/)<br>• 论文（`arXiv HTML` 原版三遍法，兜底见 [06 指南](06_英文技术资料与论文阅读指南.md)）：*AWQ*、*KIVI*（KV Cache 非对称量化）、*EAGLE* / *Medusa* | 在 3090/4090 上用 `vLLM` 实测对比 `FP16 vs INT4(AWQ) vs FP8 vs KV Cache 量化` 的显存、吞吐与精度变化 | 讲清 **FP8 (E4M3/E5M2) vs INT8 数值分布差异**、Outlier 问题、KIVI 量化方式（Key 按 channel / Value 按 token）、NVFP4/MXFP4 与投机解码收益边界 |
| **3.4 分布式训练、GPU 代际与 NCCL/RDMA** | 第 7–8 周（12 天） | • [AIInfraGuide · 分布式训练](https://caomaolufei.github.io/AIInfraGuide/)（重点看显存账本、DDP/FSDP/ZeRO、TP/PP/CP/EP、MoE）<br>• 论文（`arXiv HTML` 原版三遍法）：*Megatron-LM*、*DeepSeek-V3 / R1* 技术报告（重点看 **MLA / FP8 / DualPipe / DeepEP**）<br>• `[仅速查]` NVIDIA Hopper / Blackwell 架构白皮书（原版跳读 **TMA / WGMMA / TMEM / FP4**） | 在双卡 3090/4090（若有）上跑通一次 **PyTorch DDP/FSDP** 对比，用 `NCCL_DEBUG=INFO` 看通信拓扑与耗时 | 说清 **ZeRO-3 下 `fwd`/`bwd` 耗时差**（`Y=WX` 反向计算 ≈ 2×）、**Ampere→Hopper→Blackwell + FA v1–v4** 演进、NCCL Ring/Tree 与 **RDMA 零拷贝/QP/MR/GPUDirect** |
| **3.5 RL Infra 实战（`TRL` + `veRL`）** | 第 9–10 周（14 天） | • [大模型强化学习与 RL Infra 指南](04_大模型强化学习与RL_Infra指南.md)（全文精读）<br>• 论文（`arXiv HTML` 原版三遍法）：*DeepSeekMath/R1*（GRPO）、*DAPO*、*HybridFlow (veRL)*<br>• 仓库：[huggingface/trl](https://github.com/huggingface/trl)、[verl-project/verl](https://github.com/verl-project/verl) | ① 单卡用 `TRL (GRPOTrainer)` 跑通 `Qwen 0.5B/1.5B + GSM8K`，记录 Rollout vs Train 耗时占比；<br>② 读 `veRL` 的 `ray_trainer.py`、`DataProto`、`WorkerGroup` 及 `SGLang/vLLM` 权重同步路径 | 讲清 `PPO（4模型）→ DPO → GRPO（砍 Critic）→ DAPO` 演进、`veRL` 单控制器 + Hybrid Engine、GPU P2P/NCCL 权重同步、共卡 vs 分离、Agentic RL Sandbox & Loss Mask |
| **3.6 国产卡生态认知 + 开源 PR 冲刺** | 第 11–13 周（22 天） | • [26 家大厂与芯片厂待遇及技术栈](02_26家大厂与芯片厂待遇及技术栈.md)<br>• 官方文档概览：华为昇腾 `CANN / Ascend C / HCCL`、寒武纪 `CNCL / MLU-Link`、AMD `ROCm / HIP`（`[仅速查]`）<br>• 英文 Issue/PR 沟通模板见 [06 指南](06_英文技术资料与论文阅读指南.md) 第 5 节 | 给 **`vLLM` / `SGLang` / `veRL` / `llama.cpp` / `Triton` / `FlashInfer`** 筛选 `good first issue`，提交并争取合并 **1~3 个真实 PR**（Bugfix / 测试 / 小算子 / 文档外的模型适配 / Benchmark） | 简历定稿：**2 个硬核项目 + 1~3 个 PR 链接**，每个要点全部有量化指标（带宽利用率 / TTFT / TPOT / Throughput） |

---

## 五、阶段 4 & 5：冲日常实习 → 暑期转正 → 2029 届秋招

- **2027.09 – 2028.03（研二日常实习）**：拿着 2 个项目 + PR 通投 [02_26家大厂与芯片厂待遇及技术栈.md](02_26家大厂与芯片厂待遇及技术栈.md) 里的互联网/大模型/芯片厂 T0–T2，目标补齐学校里摸不到的 **多机多卡集群、RDMA/RoCE、线上 PD 分离与故障恢复**。
- **2028.03 – 2028.10（暑期转正 & 秋招）**：主攻带转正名额的暑期实习冲 **50W–90W+ SSP**，同步投递传统基础架构 / C++ 后端 / 芯片软件栈保底。
