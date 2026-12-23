# 研一 → 2029 届大厂 AI Infra 学习与求职路线图

> **定位**：三年制硕士（2029 届毕业），2026 年 12 月起步。
> **实验室条件**：放养/偏软，有 1~几张 3090/4090 级消费级 GPU。
> **当前起点**：会 C++ 和 Python 基础语法，未系统接触 Linux / PyTorch / CUDA。
> **目标策略**：**主攻「AI Infra：大模型推理加速 + CUDA/Triton 算子优化」**（当前最热、总包上限最高），**以「C++ 基础架构 / 搜广推 Infra」为保底**。

---

## 一、先看清真实市场：字节 / 阿里 / 腾讯 Infra 招聘对比

基于字节（Seed / AML / 火山引擎 / 豆包）、阿里云（PAI / 通义 / 基础架构）、腾讯（TEG 混元 AI Infra / 腾讯云）校招 JD 与行情整理：

| 细分方向 | 核心技术栈 | 一线大厂校招总包参考 | 热度 & 趋势 | 对硬件条件依赖 |
|---|---|---|---|---|
| **AI Infra：推理加速 / 算子优化** ⭐主攻 | `C++`、`CUDA/Triton`、`vLLM/SGLang/TensorRT-LLM`、`KV Cache`、量化（FP8/INT4）、`nsys/ncu` | **50W–90W+**（SSP/专项更高） | **最热、溢价最高**（推理降本是行业头号刚需） | **低**（1~2 张 3090/4090 就能做出顶级项目和 PR） |
| **AI Infra：分布式训练 / 集群通信** | Megatron-LM、DeepSpeed、FSDP、VeRL（RLHF/Agentic RL）、3D/EP 并行、NCCL/RDMA | **50W–85W+** | 极热 | 高（往往需要多机多卡，建议通过**大厂实习**补足） |
| **云原生 / 算力调度 / Agent Infra** | `Go/C++`、K8s 调度器、GPU 拓扑感知、轻量容器/沙箱秒级快照 | **40W–65W+** | 快速上升 | 极低 |
| **传统基础架构 / 搜广推 Infra** 🛡️保底 | `C++/Go`、分布式存储、RDMA、Linux 内核、高性能后端 | **35W–60W+** | 最稳、HC 扎实 | 极低 |

> **为什么这个组合最适合你？**
> 1. 大厂 AI Infra（推理/算子）不拼顶会论文，极度看重 **C++ 工程能力 + GPU 体系结构 + Profiler 实测调优 + 开源 PR**。
> 2. 实验室 1~几张 3090/4090 足够跑完 **「写算子 → `ncu` 分析瓶颈 → 量化/KV Cache → 读改 vLLM/SGLang 源码 → 提 PR」** 的完整闭环。
> 3. **保底逻辑很硬**：底层 OS、体系结构、现代 C++、并发、网络、LeetCode 全部打通后，进可冲顶级 AI Infra，退可稳拿字节/腾讯/阿里 C++ 后端或搜广推 Infra。

---

## 二、总体时间轴（2026.12 → 2028 秋招）

```mermaid
flowchart LR
    P1["阶段 1：地基期<br/>2026.12 - 2027.03<br/>C++17 + Linux + OS<br/>算法 + PyTorch入门"] --> P2["阶段 2：GPU 与算子<br/>2027.04 - 2027.06<br/>CUDA + Triton<br/>FlashAttention + nsys/ncu"]
    P2 --> P3["阶段 3：推理引擎与PR<br/>2027.07 - 2027.09<br/>vLLM / SGLang 源码<br/>做硬核项目 + 开源PR"]
    P3 --> P4["阶段 4：日常实习期<br/>2027.10 - 2028.03<br/>研二冲大厂日常实习<br/>攒真实集群经验"]
    P4 --> P5["阶段 5：暑期转正 & 秋招<br/>2028.03 - 2028.10<br/>2029届暑期实习<br/>冲 SSP Offer"]
```

---

## 三、分阶段详细学习路线

### 阶段 1：系统地基与工具链（2026.12 – 2027.03，约 4 个月）

**目标**：从「只写单文件作业」过渡到「能熟练在 Linux 下用现代 C++ 写工程 + 刷透高频算法 + 看懂 Transformer」。

1. **算法刷题（本仓库主线）**：
   - 按 [README.md](../README.md) 刷完代码随想录核心专题 + **力扣 Hot 100**。
   - **要求**：能用 C++ 在 25 分钟内写出常见 Medium，手撕 LRU（146）、快排、归并、链表翻转、滑动窗口、DP。
2. **Linux + 现代 C++ + 工程化**：
   - 在 Windows 上开启 **WSL2（Ubuntu）**，用 VS Code `Remote-WSL` 切到原生 Linux 环境（参考 [CPP_TOOLCHAIN_GUIDE.md](CPP_TOOLCHAIN_GUIDE.md)）。
   - 掌握 Linux 常用命令、`CMake`、`GDB`、`perf`、`AddressSanitizer (ASan)`。
   - 补齐 **现代 C++（C++17）**：智能指针（`unique_ptr`/`shared_ptr`）、右值引用与移动语义、RAII、多线程并发（`std::thread`/`mutex`/`condition_variable`/原子操作/无锁基础）、内存对齐与 **CPU Cache 友好编程**（缓存行、False Sharing）。
3. **计算机基础（OS + 体系结构 + 网络）**：
   - 重点看：**虚拟内存、页表、进程/线程/调度、锁机制、零拷贝、DMA、PCIe、TCP/UDP 与 Socket 基础**。
   - 推荐：CSAPP（重点章节）、《操作系统导论 OSTEP》。
4. **Python + PyTorch + Transformer 原理（只学必需部分，不死磕旧模型）**：
   - 跳过 RNN / Word2Vec / 传统 CV，直接用 PyTorch 动手写一个 **mini-Transformer（Decoder-only）**：搞清楚 Q/K/V 矩阵维度、RoPE 位置编码、RMSNorm、SwiGLU、**KV Cache 为什么能省计算**、显存占用怎么算（权重 + 激活 + KV Cache）。

> **阶段 1 验收标准（可量化自检）**：
> - 能在 Linux 下用 CMake + C++17 写一个带线程池和基准测试的小项目；
> - **Transformer 白板默写**：不看资料画出 Pre-Norm Decoder Block（RMSNorm → Masked Self-Attention → 残差 → RMSNorm → SwiGLU FFN → 残差），标出每步维度 `(B, S, D)`；
> - **参数量 & 显存手算**：给定 7B 配置（`hidden_dim=4096, num_heads=32, num_layers=32, intermediate=11008, vocab=32000`），手算总参数量（误差 ≤ 20%，参考 ~6.7B）和 KV Cache 显存占用；
> - **PyTorch 独立训练循环**：不借助 `Trainer`，手写完整 `DataLoader → forward → loss → backward → optimizer.step → checkpoint`，并用 `torch.cuda.memory_summary()` / `torch.profiler` 看显存与耗时；
> - **Linux 与拓扑直觉**：熟练使用 SSH、`tmux`、`nvidia-smi`；在多卡机上看懂 `nvidia-smi topo -m` 里的 `NV12` / `SYS` / `NODE`；能画出 AllReduce / AllGather / ReduceScatter 数据流并背出 Ring AllReduce 通信量 `≈ 2(N-1)/N × 数据量`。

---

### 阶段 2：GPU 体系结构 + CUDA / Triton 算子优化（2027.04 – 2027.06，约 3 个月）

**目标**：真正跨入 AI Infra 门槛——**能自己写高性能 GPU Kernel，并会用 Profiler 解释为什么快/慢**。

1. **NVIDIA GPU 硬件与编程模型**：
   - 核心概念：SM、Warp（32 线程）、Thread/Block/Grid、寄存器、Shared Memory、L1/L2 Cache、HBM/GDDR 显存带宽、**Roofline 模型（Compute-bound vs Memory-bound）**。
   - **CUDA C++ 必掌握**：
     - 线程索引与边界处理；
     - 合并访存（Coalesced Memory Access）；
     - Shared Memory 与 **Bank Conflict** 规避；
     - Warp 级原语（`__shfl_down_sync`、`__shfl_xor_sync`）；
     - CUDA Stream、异步拷贝与 `CUDA Graph` 基础。
2. **手写经典算子（面试高频手撕！）**：
   - 按顺序从 Naive 版一步步优化到接近 cuBLAS/PyTorch，每次记录带宽利用率/TFLOPS：
     1. Vector Add → **Reduce（Sum/Max）**
     2. **Elementwise / Softmax（含 Online Softmax！）**
     3. **RMSNorm / LayerNorm**
     4. **SGEMM / HGEMM（矩阵乘法）**：Global → Shared Tiling → Register Tiling → 双缓冲 → Tensor Core（WMMA/MMA）
     5. **手写简化版 FlashAttention（核心必做！）**
3. **Triton 编程（工业界高频）**：
   - 用 OpenAI **Triton** 重写上面 2~3 个算子（Softmax / RMSNorm / Fused SwiGLU / FlashAttention），体会它与 CUDA C++ 的开发效率与性能差异。
4. **Profiler 性能分析工具（大厂 JD 点名必会！）**：
   - **`Nsight Systems (nsys)`**：看整条时间轴，找 CPU Launch 瓶颈、GPU 空泡、通信与计算是否重叠。
   - **`Nsight Compute (ncu)`**：钻进单个 Kernel，看 SM Occupancy、Memory Throughput、Warp Stall 原因、Roofline 落点。

> **阶段 2 验收标准（吸收 AIInfraGuide 量化检验法）**：
> - **硬件参数与带宽直觉**：不查资料说出主流卡量级（如 H100：80GB HBM / ~3.35TB/s 带宽 / 50MB L2 / 228KB SM 共享内存），并能估算 `2GB` 梯度在 NVLink vs PCIe Gen5 下的理论传输耗时差异；
> - **Reduce 三连**：Naive 原子加 → Shared Memory 树形归约 → Warp Shuffle，三个版本跑 `ncu` 对比 throughput 并说清每步省在哪里；
> - **Bank Conflict 验证**：写一个 32×32 矩阵转置，先制造 32-way bank conflict，再加一列 padding 消除，用 `ncu` 的 Shared Memory 面板验证 conflict 归零；
> - **GEMM 分块**：Shared Memory Tiling 版在 1024×1024 上达到 cuBLAS 性能的 **50%+**，再进阶 Register Tiling / 双缓冲 / Tensor Core；
> - **FlashAttention 白板推导**：不看论文画出 tiling 流程，说清 V1（外 KV 内 Q）与 V2（外 Q 内 KV）的循环差异、Online Softmax 如何省掉两次遍历、为什么额外显存从 `O(N²)` 降到 `O(N)`；
> - **Triton + Profiler**：用 Triton 写出 fused Softmax 对比 PyTorch；能用 `nsys` 找出 CPU/通信/launch 空泡，用 `ncu` 的 SOL 面板判断 Memory-bound 还是 Compute-bound。
> - 将上述代码、Benchmark、`nsys/ncu` 报告整理成 GitHub 仓库 `cuda-triton-ops`。

---

### 阶段 3：大模型推理引擎、量化与开源 PR（2027.07 – 2027.09，约 3 个月）

**目标**：从「单算子」升级到「端到端推理系统」，**做出能直接打动字节/阿里/腾讯面试官的简历硬通货**。

1. **精读主流推理引擎源码（强烈建议先看 `nano-vllm`，再切 `vLLM` / `SGLang`！）**：
   - 先读轻量级的 **`nano-vllm`** 建立四层架构全景（配置入口 → 模型骨架与核心算子 → KV Cache / BlockManager → Scheduler & CUDA Graph），再去啃庞大的 `vLLM` / `SGLang` 源码，阻力小很多；
   - **PagedAttention** 与 KV Cache 块表管理（类比 OS 虚拟内存分页），以及 vLLM V1 通过 FlashAttention / FlashInfer 读取分页 KV 的新架构；
   - **Continuous Batching**（迭代级调度）与 **Chunked Prefill + 统一 Token Budget 调度**；
   - **Prefix Caching**（RadixAttention）；
   - **Prefill/Decode 解耦架构（PD 分离）**：为什么 Prefill 计算密集、Decode 访存密集，KV Cache 传输与 Connector，**Goodput 与 SLO 感知调度**；
   - **投机解码（Speculative Decoding）**：Draft 模型、Medusa、**EAGLE** 与 **MTP** 及其收益边界。
2. **模型量化与轻量推理（消费级显卡绝佳实战）**：
   - 理解 **W8A8、Weight-only INT4（AWQ/GPTQ）、KV Cache 量化、FP8 与 NVFP4/MXFP4** 的原理、精度-速度权衡及选型。
   - 了解 `llama.cpp` / `TensorRT-LLM` 中的量化推理实现。
3. **开源社区贡献（校招含金量最高的加分项！）**：
   - 给 **vLLM / SGLang / llama.cpp / Triton / FlashInfer / PyTorch** 提交哪怕 1~3 个真正的 PR（可以是 Bugfix、小算子优化、文档外的新特性支持、某模型适配、单元测试或性能 benchmark）。
   - **大厂 AI Infra 面试官极其认这个**，远比课程大作业管用。
4. **顺手补分布式训练概念（应对面试八股与训练组岗位）**：
   - 不用自己有万卡集群，但要把原理讲透：**DP / DDP / ZeRO (1/2/3) / FSDP、TP（Megatron 切法）、PP、CP（序列并行）、EP（MoE 专家并行）**，以及 NCCL 集合通信（AllReduce、AllGather、ReduceScatter、AllToAll）。
   - *有 2 张 3090/4090 的话，可以实测跑通一次 PyTorch DDP/FSDP 与简单 NCCL 通信测试。*

> **阶段 3 验收标准**：
> - 简历上能摆出 **2 个硬核项目**（例如：① 自研 CUDA/Triton 高性能算子库 + `ncu` 剖析；② 基于 vLLM/SGLang 的推理优化实验，如 Prefix Cache / 量化 / 自定义算子接入，给出 TTFT、TPOT、Throughput 实测数据）+ **开源 PR 链接**。

---

### 阶段 4：冲大厂日常实习（2027.10 – 2028.03，研二）

- **投递目标**：字节（Seed/AML/火山/商业化 Infra）、腾讯（混元/腾讯云）、阿里（PAI/通义/平头哥）、快手、百度、美团、头部大模型创业公司（MiniMax、月之暗面、智谱、阶跃等）。
- **为什么这段日常实习价值千金**：你在学校摸不到万卡集群、RDMA、真正的线上流量和 PD 分离系统，**去大厂实习 3~6 个月就能把这些全补齐**，同时直接决定你暑期实习能不能进核心组。
- **简历写法原则**：每个项目必须有 **问题定位 → 优化手段 → 量化指标**（如：`TTFT 降低 32%`、`吞吐提升 1.8x`、`HBM 带宽利用率从 41% 提至 83%`）。

---

### 阶段 5：2029 届暑期转正实习 & 秋招（2028.03 – 2028.10）

- **2028 年 3~5 月**：重点投递**暑期实习（带转正名额）**，这是拿大厂 AI Infra 核心组 **SSP（50W–90W+）** 最稳的通道。
- **保底策略**：同步投递传统基础架构（分布式存储、搜广推高性能后端、数据库内核、云原生调度），保证秋招心态稳、手里先有保底 Offer。

---

## 四、给你的 4 条避坑忠告

1. **不要等到「学完所有前置课」才碰 CUDA / vLLM**：只要 C++ 基础和 PyTorch 基础过关，尽早跑起第一个 CUDA kernel 和第一个 `vLLM` 服务，遇到不懂的 OS / 体系结构概念再回头查，效率高 3 倍。
2. **不要把时间全花在纯背八股文上**：AI Infra 面试官最爱追问「**你用 `ncu` 看到了什么指标？怎么判断是 Memory-bound？改完后提升了多少？**」，只背概念 5 分钟就露馅。
3. **不要只关注单一框架 API**：`vLLM`/`SGLang` 迭代很快，今天学的 API 明年可能就变了；但 **GPU 体系结构、Roofline 模型、内存层次、KV Cache 分页思想、并行切分与通信计算重叠** 5 年内都不会过时。
4. **善用实验室的 3090/4090**：消费级卡显存小（24GB）、带宽有限，反而特别适合做 **KV Cache 压缩、量化、算子融合、长上下文显存优化** 这类「把小卡榨出极限」的课题——甚至可以顺便把你的**硕士毕业论文**也做成 AI 系统优化方向（一鱼两吃）！

---

## 五、精选优质资源清单（少而精）

- **算法**：本仓库 [README.md](../README.md)（代码随想录 + 力扣 Hot 100）
- **C++ / 工具链**：本仓库 [CPP_TOOLCHAIN_GUIDE.md](CPP_TOOLCHAIN_GUIDE.md)
- **AI Infra 系统中文知识库（强力推荐搭配使用）**：
  - **[AIInfraGuide](https://caomaolufei.github.io/AIInfraGuide/)**：体系极全（前置 → CUDA → 分布式训练 → 推理优化 → `nano-vllm` 源码拆解 → 大厂面试宝典），且每层都有可量化的检验标准；建议把它当**主干教材与面试题库**，并用本仓库补足它偏弱的 **现代 C++17 / OS / 网络 / 算法刷题 / 开源 PR 实战**。
- **GPU & CUDA**：
  - **《Programming Massively Parallel Processors (PMPP)》**（第 4 版，GPU 编程圣经）
  - 开源项目：`siboehm/CUDA_MMM`（SGEMM 逐级优化教程）、`NVIDIA/cutlass`（进阶）
  - 经典论文与博客：Simon Boehm *How to Optimize a CUDA Matmul Kernel*、*Online normalizer calculation for softmax*、*FlashAttention 1/2/3* 论文、*FlashInfer*
- **Triton**：OpenAI Triton 官方 Tutorials（从 Vector Add、Fused Softmax、Matmul 到 Fused Attention）
- **推理引擎**：**`nano-vllm`**（入门拆解）、`vllm-project/vllm`、`sgl-project/sglang` 源码与 `lmsys.org` 技术博客
- **分布式与前沿架构**：*Megatron-LM* 论文与源码、*DeepSeek-V3 / R1* 技术报告（尤其是 FP8、MLA、DualPipe、DeepEP——2025/2026 面试必考！）
- **RL 后训练与 RL Infra（阶段 3 选读）**：本仓库 [docs/LLM_RL_FOR_INFRA.md](LLM_RL_FOR_INFRA.md)（REINFORCE → PPO → DPO → GRPO 系统视角与 `veRL` 资源）

---

## 六、NVIDIA AI Infra 真题查漏补缺（2026 面试实战对照）

> 以下考点来自真实的 **NVIDIA AI Infra 一面 + 五轮车轮面**。**不要现在（阶段 1）就焦虑去啃 Hopper/Blackwell 细节**，按下面的「学习时机」自然消化即可：

### 放到阶段 2（学 CUDA & Profiler 时顺手吃透）

1. **`GPU Util` 很高 ≠ 真实效率高**（高频陷阱）：
   - `nvidia-smi` 的 `GPU-Util` 只表示采样周期内**是否有任意 kernel 在运行**（就算只占了 1 个 SM 也会显示 100%）。
   - 真正衡量效率要看 `ncu` / `nsys` 里的 **`SM Active`、`SM Occupancy`、`Tensor Core Utilization`、`Memory Throughput (SOL)`**。
2. **SIMT vs SIMD 区别**：
   - SIMD（CPU AVX/NEON）：单指令同时操作打包向量，所有通道强绑定；
   - SIMT（GPU Warp）：32 个线程逻辑上各自有寄存器/分支路径，硬件按 Warp 调度；遇到分支分歧（Warp Divergence）需串行执行再掩码合并。
3. **除了 Memory-bound / Compute-bound 之外的第三类瓶颈**（FlashAttention 深度追问）：
   - **SFU（特殊函数单元）瓶颈**：`exp` / `log` / `rcp`（Softmax 里的指数运算）比 Tensor Core 矩阵乘慢得多；
   - **Latency-bound**：数据依赖、同步屏障（`__syncthreads()`）、小任务 launch 开销；
   - **Wave Quantization**：Grid 的 Block 数不能整除 SM 波次导致最后一波空转；
   - **Warp Stall**（长计分板等待、内存节流等）。
4. **手写算子进阶追问（现场推导，不死记）**：
   - **GEMM**：除了写代码，还要能**现场推分块维度、Shared Memory 占用、算术强度（Arithmetic Intensity）与复杂度**；
   - **RMSNorm**：写完后要能回答「**能不能像 FlashAttention 一样做 tiling / single-pass 归约**」。

### 放到阶段 3（读推理引擎、看论文 & 面试前冲刺）

5. **GPU 硬件代际演进 + FlashAttention v1–v4 联动**：
   - **Ampere (A100)**：`cp.async` 异步拷贝、TF32 / BF16、FA1/FA2；
   - **Hopper (H100)**：**`TMA`（Tensor Memory Accelerator）** 硬件异步多维张量搬运、**`WGMMA`** Warp-Group 指令、FP8、**FA3**（异步流水线 + Warp Specialization）；
   - **Blackwell (B200)**：**`TMEM`（Tensor Memory，片上专用张量内存）**、FP4 / MXFP4、新一代 `tcgen05` 与 **FA4** 演进。
6. **FP8 vs INT8 & 量化分工（权重 / 激活 / KV Cache）**：
   - **FP8**（如 E4M3/E5M2）带指数位，动态范围大、适合处理激活值里的 Outlier；**INT8** 均匀分布，对离群值敏感；
   - 熟悉不同对象的常见量化策略：Weight-only INT4（AWQ/GPTQ）、W8A8、**KV Cache 非对称量化（如 KIVI：Key 按 channel、Value 按 token 量化）**。
7. **ZeRO-3 下为什么 `fwd` 和 `bwd` 耗时不同**：
   - 假设线性层 `Y = WX`，前向和反向的通信量（AllGather 参数 / ReduceScatter 梯度）量级相同，但**反向要同时计算 `dX` 和 `dW` 两次矩阵乘，计算量约为前向的 2 倍**（还会叠加通信-计算重叠差异）。
8. **NCCL & RDMA 深入原理（别只背名词）**：
   - **NCCL**：Ring vs Tree 算法选择、NVLink/PCIe 拓扑感知、Proxy Thread 驱动通信；
   - **RDMA**：不只是 Kernel Bypass，还包括 **零拷贝、注册内存（MR）、队列对（QP/CQ）、InfiniBand vs RoCE v2、GPUDirect RDMA（显存直通网卡）**。
9. **系统架构设计题（控制面 vs 数据面）& 体系结构权衡**：
   - 读 `nano-vllm` / `vLLM` 时主动画图区分：**控制面（Scheduler、BlockManager、请求排队/抢占）** vs **数据面（ModelRunner、CUDA Graph、KV Cache 传输、NCCL）**；
   - 体系结构直觉题（如「固定片上面积设计芯片」）：能从 **算力单元（ALU/Tensor Core） vs 片上 SRAM/Cache 面积、访存带宽与功耗平衡** 出发分析。

