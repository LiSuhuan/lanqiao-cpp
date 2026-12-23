# 研一 → 2029 届大厂 AI Infra 高配版学习与求职路线图（8 个月 · 每天 5~6 小时）

> **定位**：三年制硕士（2029 届毕业），2026 年 12 月起步，执行 **8:2 策略**（80% 主攻 **AI Infra**，20% 精选 [x86OS & TCP/IP](05_底层系统与嵌入式拓展_x86OS与TCPIP.md) 底层核心模块保底）。
> **投入强度**：**每天 5~6 小时（中高强度）**，8 个月打满互联网大厂（字节/阿里/腾讯/小红书）、大模型厂（DeepSeek/MiniMax/Kimi/智谱/阶跃）与 T0/T1/T2 芯片厂（NVIDIA/AMD/Intel/华为昇腾/平头哥/寒武纪/摩尔/地平线）的**全部核心硬技能**。
> **关键里程碑**：**2027 年 9~10 月冲第一段大厂 AI Infra 日常实习** → **2028 年 3~5 月冲 2029 届暑期转正实习（目标 50W–90W+ SSP）**。
> **配套报告**：[26 家头部企业待遇与技术栈](02_26家大厂与芯片厂待遇及技术栈.md) · [大模型 RL / RL Infra 指南](04_大模型强化学习与RL_Infra指南.md) · [C++ 工具链指南](03_C++编译链与大项目指南.md)

---

## 一、总体时间轴（2026.12 → 2028 秋招）

```mermaid
flowchart LR
    P1["阶段 1：地基满配<br/>2026.12 - 2027.02<br/>(2.5 个月)<br/>C++17 + OS/网络精选<br/>Hot100 + Transformer"] --> P2["阶段 2：GPU/算子/DSL<br/>2027.03 - 2027.05<br/>(2.5 个月)<br/>CUDA + PTX + CuTe<br/>Triton/TileLang + ncu"]
    P2 --> P3["阶段 3：编译器+推理+RL<br/>2027.05 - 2027.08<br/>(3 个月)<br/>LLVM/MLIR + nano-vllm<br/>vLLM/SGLang PR + veRL"]
    P3 --> P4["阶段 4：日常实习<br/>2027.09 - 2028.03<br/>冲字节/阿里/腾讯/芯片厂<br/>补齐多机集群与 RDMA"]
    P4 --> P5["阶段 5：暑期转正 & 秋招<br/>2028.03 - 2028.10<br/>2029 届暑期转正<br/>冲 SSP Offer"]
```

### 每天 5~6 小时推荐切分模板
- **1.5 小时**：算法刷题（保持手感，后期降到每天 1~2 道复习 Hot 100 / Hard）
- **3.0 小时**：当前阶段核心技能 + 动手写代码/跑实验
- **0.5~1.0 小时**：看 `AIInfraGuide` / 论文 / 源码 + 复盘写 GitHub README 与定量笔记

---

## 二、分阶段硬核路线（打满 26+ 厂最大公约数）

### 阶段 1：系统地基与算法满配（2026.12 – 2027.02，约 2.5 个月）

**目标**：一次性把 **算法、现代 C++17、Linux 工程化、OS/网络精选、Transformer + PyTorch** 打到面试免担心水平。

1. **算法刷题（本仓库主线）**：
   - 刷完代码随想录全部核心专题 + **力扣 Hot 100**（尤其：LRU 146、快排/归并、链表翻转、滑动窗口、单调栈/队列、DP、图论/并查集）。
   - **目标**：Medium 20 分钟内白板 AC；芯片厂（如摩尔线程）可能考 Hard，每周额外过 1~2 道经典 Hard。
2. **Linux + 现代 C++17 + 工程化**：
   - 在 Windows 开启 **WSL2（Ubuntu）**，VS Code `Remote-WSL` 开发。
   - 掌握 `CMake`、`Ninja`、`GDB`、`perf`、`AddressSanitizer (ASan)`。
   - 现代 C++17：智能指针、右值引用/移动语义、RAII、模板基础、多线程并发（`thread`/`mutex`/`condition_variable`/`atomic`）、内存对齐与 **CPU Cache 友好编程**。
3. **20% 底层内功精选（按 [05_底层系统与嵌入式拓展_x86OS与TCPIP.md](05_底层系统与嵌入式拓展_x86OS与TCPIP.md)）**：
   - 只精学 4 块：**虚拟内存分页**（映射 PagedAttention）、**进程调度与锁**、**内存池/`pktbuf` 零拷贝缓冲**、**TCP 状态机/滑动窗口/重传/Socket**（理解 RDMA 为何 Bypass 内核）。
4. **PyTorch + Transformer + 硬件定量手算入门**：
   - 跳过老旧 RNN/传统 CV，直接跟着 `AIInfraGuide` 前置章节 + Karpathy `nanoGPT` 手写 **Pre-Norm Decoder-only Transformer**（Q/K/V、RoPE、RMSNorm、SwiGLU、KV Cache）。
   - **养成「定量手算」习惯**（字节/地平线高频必考）：
     - 给定 `7B` 配置手算参数量（误差 ≤ 20%，约 ~6.7B）与 KV Cache 显存；
     - 给定模型与显卡参数，手算 **理论吞吐上限**（例如：`3B` 模型跑 `300 token/s` 是算力瓶颈还是显存带宽瓶颈？）。

> **阶段 1 验收标准**：
> - 本仓库 Hot 100 过完一遍；Linux 下 CMake + C++17 写出带线程池与 benchmark 的小工程；
> - 白板默写 Pre-Norm Decoder Block + 维度 `(B, S, D)`；
> - 手写完整 PyTorch 训练循环并用 `torch.cuda.memory_summary()` / `torch.profiler` 看显存与耗时；
> - 看懂 `nvidia-smi topo -m`（`NV12`/`SYS`/`NODE`）与 Ring AllReduce 通信量公式 `≈ 2(N-1)/N × 数据量`。

---

### 阶段 2：GPU 架构 + CUDA / PTX / CuTe + Triton / TileLang（2027.03 – 2027.05，约 2.5 个月）

**目标**：**不仅会写 CUDA，还要能下钻到寄存器/PTX、用上新一代 DSL（CuTe / TileLang / Triton），并会用 Profiler 拿硬数据说话。**

1. **GPU 硬件与核心模型**：
   - SM、Warp（32 线程）、**SIMT vs SIMD**、Thread/Block/Grid、Register、Shared Memory、L1/L2 Cache、HBM/GDDR、**Roofline 模型**。
   - **消除高频误区**：`nvidia-smi` 的 `GPU-Util` ≠ 真实效率，必须看 **`SM Active` / `SM Occupancy` / `Tensor Core Util` / `SOL`**。
2. **CUDA C++ 经典算子逐级优化（手撕面试王牌）**：
   - 按顺序从 Naive 压到极限，**每一步记录带宽利用率 / TFLOPS 和 `ncu` 截图**：
     1. **Reduce 三连**：原子加 → Shared Mem 树形归约 → Warp Shuffle（`__shfl_down_sync`）
     2. **32×32 矩阵转置**：制造 32-way Bank Conflict → `+1` padding 归零（`ncu` 验证）
     3. **Online Softmax & RMSNorm**（能回答「**RMSNorm 能否像 FlashAttention 一样做 tiling / single-pass 归约**」）
     4. **SGEMM / HGEMM**：Global → Shared Tiling → Register Tiling → 向量化 `float4` → 双缓冲/流水线 → Tensor Core（WMMA/MMA）；**能现场推分块维度、共享内存占用与算术强度**
     5. **简化版 FlashAttention V1/V2**（白板推导外/内循环顺序差异与 `O(N²)` → `O(N)` 显存下降）
3. **进阶底层（冲字节 Seed / NVIDIA / 平头哥必备）**：
   - **PTX / SASS 汇编与寄存器剖析**：学会用 `cuobjdump -sass` / `ptxas -v` 看寄存器数量、Spill（溢出到本地内存）、共享内存占用与访存指令（`LDG`/`STS`/`LDS`）。
   - **CuTe（CUTLASS 3.x）入门**：理解 Layout / Swizzle / Tile 抽象，尝试用 CuTe 重写一版 Tiled GEMM。
   - **第三类瓶颈诊断**：除了 Memory-bound / Compute-bound，还要懂 **SFU（`exp`/`softmax`）瓶颈、Latency-bound、Wave Quantization、Warp Stall**。
4. **现代算子 DSL**：
   - **OpenAI Triton**：写 fused Softmax、RMSNorm、Fused SwiGLU、Fused Attention，对比 CUDA 开发效率与性能。
   - **TileLang**（2026/2027 算子新热门）：体验 tile-level 编程并复现 1 个 GEMM 或 Attention kernel。
5. **Profiler 工具链**：
   - **`Nsight Systems (nsys)`**：看整条时间线（CPU Launch 开销、GPU 空泡、通信计算重叠）。
   - **`Nsight Compute (ncu)`**：钻单 Kernel（SOL、Bank Conflict、Occupancy、Warp Stall、Roofline）。

> **阶段 2 验收标准**：
> - GitHub 仓库 **`cuda-cute-triton-ops`** 上线：含 Reduce / Transpose / Online Softmax / RMSNorm / GEMM（**1024×1024 达 cuBLAS 50%+**）/ 简化 FlashAttention / Triton & TileLang 版本，附 **`nsys/ncu` 截图与 `ptxas` 寄存器分析报告**。

---

### 阶段 3：AI 编译器（LLVM/MLIR）+ 推理引擎（vLLM/SGLang）+ RL Infra（veRL）（2027.05 – 2027.08，约 3 个月）

**目标**：**同时具备「推理引擎系统 + 编译器基础 + RL Infra」三大高薪筹码，做出 2 个硬核项目 + 开源 PR，直通字节/阿里/腾讯/芯片厂 T0–T1。**

1. **AI 编译器核心基础（补齐芯片厂与 T0/T1 刚需）**：
   - **LLVM 基础**：IR（SSA 形式）、常用 Pass（DCE/LICM/Vectorization）概念、编译流程与前端/中端/后端分工。
   - **MLIR 入门**：Dialect、Operation、Region/Block、Pass、Lowering 概念；跑通 **MLIR Toy Tutorial** 或用 **Triton/Inductor** 看一次算子融合与图编译 IR。
   - **`torch.compile`**：理解 Dynamo / AOTAutograd / Inductor 与 Graph Break 定位。
2. **大模型推理引擎源码与前沿架构**：
   - 先精读轻量级 **`nano-vllm`** 建立四层架构（区分 **控制面 Scheduler/BlockManager vs 数据面 ModelRunner/CUDA Graph/NCCL**），再切入 **`vLLM` / `SGLang`**。
   - 吃透核心机制：PagedAttention（与 vLLM V1 + FlashInfer）、Continuous Batching、**Chunked Prefill + Token Budget**、Prefix Caching / **RadixAttention**、**PD 解耦（Goodput / SLO 感知调度 / KV Connector）**、投机解码（Medusa / **EAGLE / MTP**）。
   - **量化全栈**：W8A8、Weight-only INT4（AWQ/GPTQ）、**FP8 vs INT8 数值分布差异**、**NVFP4/MXFP4**、**KV Cache 非对称量化（KIVI）**；在 3090/4090 上实测对比 TTFT、TPOT、Throughput 与精度。
3. **分布式训练、GPU 代际演进与通信**：
   - **GPU 代际 + FA v1–v4**：Ampere（`cp.async`、FA1/2）→ Hopper（**`TMA`、`WGMMA`、FP8、FA3**）→ Blackwell（**`TMEM`、FP4、FA4**）。
   - **并行策略**：DP/DDP/ZeRO(1/2/3)/FSDP、TP（Megatron 切法）、PP、CP、EP（MoE）；搞清 **ZeRO-3 下 `fwd` 与 `bwd` 通信量相同但耗时不同**（`Y=WX` 反向计算量 ≈ 2×）。
   - **NCCL & RDMA**：Ring vs Tree 算法、拓扑感知、Proxy Thread；RDMA 零拷贝、MR、QP/CQ、RoCE v2 / IB、GPUDirect RDMA。
   - **DeepSeek-V3/R1 必考特性**：MLA、FP8 混合精度、DualPipe、DeepEP。
4. **RL Infra 必学（按 [04_大模型强化学习与RL_Infra指南.md](04_大模型强化学习与RL_Infra指南.md)）**：
   - 理解 `REINFORCE → PPO → DPO → GRPO → DAPO/GSPO` 演进与显存账本；
   - 单卡用 `TRL (GRPOTrainer)` 跑通 `Qwen + GSM8K` 最小闭环，记录 Rollout 占比；
   - 精读 **`veRL`（HybridFlow）**：Ray 单控制器、`DataProto`、Hybrid Engine、**`SGLang/vLLM` 权重同步（GPU P2P/NCCL + Resharding）**、共卡混部 vs 分离部署、Agentic RL（Sandbox + Loss Mask）。
5. **国产芯片生态认知（可选 1 周，通投芯片厂加分）**：
   - 了解国产主流软件栈的对应关系：**华为昇腾（CANN / Ascend C / HCCL）**、**寒武纪（MLU-Link / CNCL / MagicMind）**、**AMD（ROCm / HIP）**、**摩尔线程（MUSA）**——面试能讲清「CUDA 概念如何映射到国产卡」即可。
6. **开源 PR 冲刺（校招含金量最高！）**：
   - 给 **`vLLM` / `SGLang` / `veRL` / `llama.cpp` / `Triton` / `FlashInfer`** 提交并合并 **1~3 个真实 PR**（Bugfix、小算子优化、单元测试、量化/模型适配或 Benchmark）。

> **阶段 3 验收标准**：
> - 简历具备 **「2 个硬核项目 + 1~3 个开源 PR」**：
>   - 项目 1：`cuda-cute-triton-ops`（含 `ncu/nsys/ptxas` 量化优化报告）；
>   - 项目 2：基于 `vLLM` / `SGLang` / `veRL` 的端到端推理或 RL 性能优化实验（含 TTFT / TPOT / Throughput / 显存实测对比表）。

---

### 阶段 4：冲大厂日常实习（2027.09 – 2028.03，研二）

- **投递梯队（见 [02_26家大厂与芯片厂待遇及技术栈.md](02_26家大厂与芯片厂待遇及技术栈.md)）**：
  - 互联网/大模型：字节（Seed/AML/火山）、阿里（通义/PAI/平头哥）、腾讯（混元/腾讯云）、小红书、DeepSeek、MiniMax、Kimi、智谱、阶跃、百度、美团、快手；
  - 芯片/智驾/机器人：NVIDIA、AMD、Intel、华为昇腾/海思、寒武纪、摩尔线程、沐曦、壁仞、地平线、昆仑芯、后摩智能、大疆。
- **实习核心目标**：把学校里摸不到的 **万卡集群、RDMA/RoCE、线上 PD 分离、真实分布式故障恢复** 全补齐！

---

### 阶段 5：2029 届暑期转正实习 & 秋招（2028.03 – 2028.10）

- **2028 年 3~5 月**：拿 1 段大厂日常实习 + 开源 PR 去冲核心组 **暑期转正实习**（锁定 **50W–90W+ SSP**）。
- **保底策略**：同步投递传统基础架构 / C++ 后端 / 芯片软件栈 T1–T2，保证手里稳稳有高性价比 Offer。

---

## 三、核心教材与资源清单（少而精）

- **主干知识库 + 面试宝典**：**[AIInfraGuide](https://caomaolufei.github.io/AIInfraGuide/)**（搭配本仓库使用）
- **算法与 C++**：[README.md](../README.md) · [03_C++编译链与大项目指南.md](03_C++编译链与大项目指南.md)
- **GPU / CUDA / CuTe / TileLang**：
  - 《Programming Massively Parallel Processors (PMPP)》第 4 版
  - `siboehm/CUDA_MMM` · `NVIDIA/cutlass`（CuTe 教程）· **TileLang 官方文档** · **OpenAI Triton Tutorials**
  - *Online normalizer calculation for softmax* · *FlashAttention 1/2/3/4* · *FlashInfer*
- **AI 编译器**：**MLIR 官方 Toy Tutorial** · LLVM 官方 Kaleidoscope 教程（挑核心看）
- **推理引擎**：`nano-vllm` · `vllm-project/vllm` · `sgl-project/sglang` · `lmsys.org` 博客
- **RL 后训练 & RL Infra**：[04_大模型强化学习与RL_Infra指南.md](04_大模型强化学习与RL_Infra指南.md) · `verl-project/verl` · `OpenRLHF` · `huggingface/trl`
- **分布式与体系结构**：*Megatron-LM* · *DeepSeek-V3 / R1* 技术报告（MLA / FP8 / DualPipe / DeepEP）
- **底层内功（20% 精选）**：[05_底层系统与嵌入式拓展_x86OS与TCPIP.md](05_底层系统与嵌入式拓展_x86OS与TCPIP.md)（虚拟内存分页、调度与锁、内存池/`pktbuf`、TCP/Socket）
