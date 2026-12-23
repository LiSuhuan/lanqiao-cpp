# 大模型强化学习（PPO / GRPO / DAPO / veRL）学习与 RL Infra 实战指南

> **定位**：面向 **AI Infra 工程师（推理加速 + 训推一体）** 的必学强化学习文档（2026 版）。
> **核心原则**：不死磕 RL 纯理论证明，**重点吃透「算法演进 → 显存账本 → 训推一体系统（`veRL` + `SGLang`/`vLLM`）→ Agentic RL」**，并用单张 3090/4090 跑通最小闭环。

---

## 一、大模型训练三阶段全景

| 阶段 | 目标 | 数据形式 | 核心算力特征 |
|---|---|---|---|
| **Pre-training（预训练）** | 学会语言规律和世界知识 | 万亿级纯文本（Next Token Prediction） | 纯训练（计算密集，Megatron 3D 并行） |
| **SFT（监督微调）** | 学会听懂指令、按格式回答 | 高质量 `(Prompt, Response)` 对 | 纯训练（静态数据流） |
| **RL 后训练（对齐 / 推理）** | 学会人类偏好、长链思考（o1 / DeepSeek-R1）、多步工具调用 | Prompt + **在线生成（Rollout）** + Reward 打分 | **推理（Rollout）+ 训练（Update）强耦合的实时闭环！**（Rollout 常占 **60%–80%** 时间） |

---

## 二、核心算法演进（从 AI Infra 视角看演进与显存）

### 1. REINFORCE（策略梯度起点）
- **思想**：模型自己生成回答 → 拿总分 Reward → 高分提高生成这些 token 的概率，低分降低。
- **痛点**：方差极大，训练非常不稳定。

### 2. PPO（Proximal Policy Optimization，经典 RLHF）
- **核心改进**：
  1. 引入 **Critic（Value 网络）** 预测基线，`Advantage = Reward - Value` 降方差；
  2. **Ratio Clip** 限制每次策略更新幅度，防崩塌；
  3. 加 **KL 散度惩罚**（对比 **Reference 模型**），防 Reward Hacking。
- **系统噩梦（4 个模型同时驻留）**：
  - `Actor`（训练 + 推理 Rollout）+ `Critic`（训练，通常和 Actor 同规模）+ `Reference`（推理算 KL）+ `Reward Model`（推理打分）。

### 3. DPO（Direct Preference Optimization，离线对齐）
- **核心改进**：跳过在线 Rollout 和 Critic/RM，直接用离线偏好对 `(Prompt, Chosen, Rejected)` 优化。
- **系统视角**：只需 `Actor + Reference`（或预先缓存 ref logprobs），工程最简单；但复杂推理（数学/代码）泛化上限不如在线 RL。

### 4. GRPO（Group Relative Policy Optimization，DeepSeek-R1 代表）
- **核心改进**：**直接砍掉 Critic 模型！** 对同一个 Prompt 一次采样一组 `G` 条回答，用**组内 Reward 的均值与标准差**归一化计算 Advantage：
  $$A_i = \frac{r_i - \text{mean}(r_1,\dots,r_G)}{\text{std}(r_1,\dots,r_G)}$$
- **配合可验证奖励（RLVR）**：数学/代码题直接用规则、符号执行或编译器/单测给 0/1 分，连 **Reward Model** 也能省掉！
- **系统视角**：Critic 显存直接省掉近一半，但 **Rollout（一次 `G` 条长 CoT 生成）变成绝对耗时大头**。

### 5. DAPO / GSPO（2025–2026 长推理 RL 稳定性优化）
- **背景**：GRPO 跑长链推理（几千到上万 token）时容易出现熵坍缩、长度失控、样本全对/全错导致梯度为零等问题。
- **DAPO 等代表性技巧**：Clip-Higher（放宽上界防探索消失）、Dynamic Sampling（过滤全 0/全 1 的无效组）、Token-level Loss 归一化、Overlong Reward Shaping。
- **工程意义**：理解这些 Trick 为什么能影响 **长尾序列显存、有效吞吐与 Loss 是否 NaN**。

### 算法 → 模型数量与系统瓶颈对照表

| 算法 | 同时驻留模型 | 在线 Rollout？ | 典型 Infra 瓶颈 |
|---|---|---|---|
| **SFT** | Actor（1 个） | 否 | 标准训练吞吐 |
| **DPO** | Actor + Ref（2 个） | 否 | 类似 SFT，显存略高 |
| **PPO** | Actor + Critic + Ref + RM（**4 个**） | 是 | 显存爆炸、多模型编排、训推切换 |
| **GRPO / DAPO (RLVR)** | Actor + Ref（**2 个**，规则判分） | **是（一次 `G` 条长回答）** | **Rollout 长尾延迟、KV Cache、权重同步、NaN/OOM** |

---

## 三、RL Infra 系统深挖（2026 大厂核心考点）

### 1. 为什么不能用一个框架干完所有事？
- **训练**需要 `FSDP` / `Megatron-LM`（高吞吐、分片存优化器状态）；
- **Rollout 推理**需要 `vLLM` / `SGLang`（PagedAttention、Continuous Batching、RadixAttention、CUDA Graph）。
- 👉 主流方案是字节开源的 **`veRL`（HybridFlow）**：
  - 采用 **Single-Controller（单控制器）** 架构，用 **Ray** 统一调度 `WorkerGroup` / `ResourcePool`；
  - 用核心数据结构 **`DataProto`** 在分布式多进程间传递高维 Tensor 与元数据；
  - **Hybrid Engine（混合引擎）**：同一批 GPU 分时复用——Rollout 阶段切给 vLLM/SGLang，Train 阶段切给 FSDP/Megatron。

### 2. 权重同步（Weight Synchronization）——高频面试题
- 每次 Actor 更新参数后，必须把最新权重同步给推理实例（vLLM / SGLang）。
- **低效做法**：落盘或经 CPU 内存中转（严重拖慢每步 Stall 时间）。
- **工业界优化**：利用 GPU 显存间 **P2P / NCCL 通信** + 权重重分片（Resharding），把 FSDP/Megatron 的分片权重直接广播/重组到推理引擎。

### 3. Co-located（共卡混部）vs Disaggregated（分离部署）
- **共卡混部**：同一批 GPU 既跑 Rollout 又跑 Train，卡利用率高，但要处理显存回收（如 off-load/sleep mode）与权重重排；
- **分离部署**：一批卡专跑 Rollout，一批卡专跑 Train（可做异步流水线），减少空泡，但跨机同步权重/数据带宽要求高。

### 4. 为什么越来越多团队在 RL 里选 `SGLang`？
- **RadixAttention** 天然适合多轮对话、树状搜索、同组 `G` 条共享 Prompt 前缀的 Rollout（大幅减少重复 Prefill 计算）。

### 5. Agentic RL 的前沿挑战（2026 热点）
- 模型需要多轮调用工具、代码编译器或浏览器沙箱（**Token-in, Token-out** 循环）：
  - **沙箱（Sandbox）与异步调度**：防止 GPU 傻等外部环境 I/O；
  - **Loss Mask**：必须区分「模型生成的思考/动作 Token」和「环境返回的观测 Token」，确保**梯度只回传给模型生成的 Token**。

---

## 四、2026 高频 RL Infra 面试排查题（先记住思路）

1. **为什么 `veRL` 要用 Ray + `DataProto` 解耦控制流与计算流？**
   - 算法逻辑（PPO/GRPO/DAPO）变化极快，把控制流放在单控制器上，计算后端自由插拔 FSDP/Megatron/vLLM/SGLang，改算法不用重写分布式通信。
2. **跑大规模 GRPO 时突然 Loss NaN 或吞吐暴跌，从哪些 Infra 维度排查？**
   - ① **长尾样本/长度失控**：触发 OOM 或 Attention 异常 → 查截断（Truncation）和 Length Mask；
   - ② **通信瓶颈**：检查 RDMA / NCCL（`NCCL_DEBUG=INFO`）是否超时或丢包；
   - ③ **训推负载失衡**：Rollout 跟不上 Train 导致训练 Worker 饥饿空泡 → 调整 Rollout/Train Batch 配比或启用异步。
3. **SGLang/vLLM 接入 RL 时权重同步太慢怎么办？**
   - 避免 CPU 中转，走 GPU P2P/NCCL 直接同步，关注 Sharding/Resharding 开销与显存 Sleep/Wake 切换。

---

## 五、四步上手路线（单张 3090/4090 可跑通）

1. **第 1 步（1–2 天）：直觉入门**
   - 看下方精选视频，彻底理清 `REINFORCE → PPO → DPO → GRPO → DAPO`。
2. **第 2 步（1 周）：单卡跑通最小 GRPO**
   - 用 HuggingFace **`TRL` (`GRPOTrainer`)** + `Qwen 0.5B/1.5B/3B` + `GSM8K` 数据集，在单张 3090/4090 上跑通一次可验证奖励（RLVR）训练，亲眼看 `Rollout` 耗时占比和显存峰值。
3. **第 3 步（2 周）：读懂 `veRL` 核心架构**
   - 克隆 `verl-project/verl`，顺藤摸瓜读 `verl/trainer/ray_trainer.py` → `DataProto` → `WorkerGroup` → vLLM/SGLang Rollout Adapter 与权重同步。
4. **第 4 步（进阶/实习加分）**：
   - 在简历里能画出 **`veRL` 控制面（Ray 单控制器）vs 数据面（FSDP/Megatron + SGLang/vLLM + NCCL 权重同步）**，并结合实测报告 `Rollout vs Train` 耗时占比与优化点。

---

## 六、精选最新视频、论文与开源资源

### 视频教程（抖音 + B 站）
- **抖音《宾大出逃AI_PhD》**：「Vibe知识大赏｜1小时讲透大模型强化学习所有算法」（周末建立全景直觉）
- **抖音搜索关键词**：`大模型强化学习`、`GRPO原理`、`DAPO算法`、`veRL框架`（碎片时间跟最新演进与论文速递）
- **B 站《王树森》**：强化学习与 PPO 白话讲解 + 公式推导（补 PPO 底层数学最清晰）
- **B 站搜索关键词**：
  - `大白话理清强化学习PPO和GRPO算法流程`
  - `10分钟看懂DAPO算法`
  - `GRPO源码与TRL/veRL实战`

### 必读论文（按顺序）
1. **InstructGPT**（PPO / RLHF 经典三步走）
2. **DPO**（*Direct Preference Optimization*）
3. **DeepSeekMath / DeepSeek-R1**（**GRPO** 与 RLVR）
4. **DAPO**（长链推理 RL 稳定性优化与工程 Tricks）
5. **HybridFlow / veRL**（*HybridFlow: A Flexible and Efficient RLHF Framework* — **AI Infra 必读系统论文**）

### 开源仓库
- **`verl-project/verl`**：字节跳动开源，当前工业界最火的分布式 RL 后训练框架
- **`OpenRLHF/OpenRLHF`**：基于 Ray + vLLM + DeepSpeed 的经典开源实现
- **`huggingface/trl`**：单卡快速上手跑通最小 `GRPOTrainer` / `DPOTrainer` Demo
