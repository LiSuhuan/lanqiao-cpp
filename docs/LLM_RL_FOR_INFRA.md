# 大模型强化学习（RLHF / GRPO）速记笔记（AI Infra 视角）

> **说明**：这份笔记不是让你像算法岗一样从头推导所有 RL 定理，而是帮你建立**系统与算力视角**——搞懂后训练（Post-training）常用算法 **REINFORCE → PPO → DPO → GRPO** 的核心区别，以及为什么 **RL Infra / Agentic RL**（如 `veRL`）成了 2025–2026 大厂 AI Infra 的高频考点。
>
> **什么时候看**：阶段 3（读推理引擎/分布式训练时）当背景知识精读；阶段 1 抽 1 小时了解全景即可。

---

## 一、大模型训练三阶段全景

| 阶段 | 目标 | 数据形式 | 核心算力特征 |
|---|---|---|---|
| **Pre-training（预训练）** | 学会语言规律和世界知识 | 万亿级纯文本（Next Token Prediction） | 纯训练（计算密集，Megatron 3D 并行） |
| **SFT（监督微调）** | 学会听懂指令、按格式回答 | 高质量 `(Prompt, Response)` 对 | 纯训练（和预训练类似，规模小很多） |
| **RL 后训练（对齐 / 推理）** | 学会人类偏好、长链思考（o1 / DeepSeek-R1）、安全性 | Prompt + **在线生成（Rollout）** + Reward 打分 | **推理（Rollout）+ 训练（Update）强耦合！** |

---

## 二、核心算法演进（从 AI Infra 视角看「需要几个模型」）

### 1. REINFORCE（最朴素的策略梯度）
- **思想**：模型自己生成一段回答 → 拿到一个总分 Reward → 高分提高生成这些 token 的概率，低分降低概率。
- **问题**：奖励信号噪声（方差）很大，训练极不稳定。

### 2. PPO（Proximal Policy Optimization，经典 RLHF）
- **核心改进**：
  1. 引入 **Critic（Value 网络）** 预测「基线得分」，用 `Advantage = Reward - Value` 降方差；
  2. 用 **Ratio Clip** 限制每次更新步子不要迈太大，防止策略崩塌；
  3. 加 **KL 散度惩罚**（对比 **Reference 模型**），防止模型为了刷高分说胡话（Reward Hacking）。
- **AI Infra 的噩梦（4 个模型同时驻留！）**：
  - **Actor**（要训练 + 要推理生成 Rollout）
  - **Critic**（要训练，通常和 Actor 一样大）
  - **Reference**（只做前向推理算 KL）
  - **Reward Model**（只做前向推理打分）
  - 👉 **显存开销爆炸 + 训练引擎和推理引擎来回切权重，GPU 空泡巨大！**

### 3. DPO（Direct Preference Optimization）
- **核心改进**：绕开在线 RL 和 Reward/Critic 模型，直接用离线偏好对 `(Prompt, Chosen, Rejected)` 做类似分类损失的优化。
- **系统视角**：**只需 Actor + Reference（或缓存 ref logprobs）**，没有在线 Rollout 阶段，退化成普通离线微调，**工程最简单**；但在复杂推理（数学/代码）任务上泛化上限通常不如在线 RL。

### 4. GRPO（Group Relative Policy Optimization，DeepSeek-R1 代表）
- **核心改进**：**直接干掉 Critic 模型！** 对同一个 Prompt 一次采样一组（`G` 个）回答，用**组内 Reward 的均值和标准差**归一化得到 Advantage：
  $$A_i = \frac{r_i - \text{mean}(r_1,\dots,r_G)}{\text{std}(r_1,\dots,r_G)}$$
- **配合可验证奖励（RLVR）**：数学/代码题直接用**规则/编译器/单元测试**判对错给 0/1 分，连 **Reward Model** 都能省掉！
- **系统视角**：
  - 省掉 Critic 显存（接近砍半！），但 **Rollout（推理生成 `G` 条长 CoT 回答）变成绝对耗时大头**（往往占总时间 60%~80%）；
  - 极端考验 **长文本推理吞吐 + 变长序列调度（Long-tail）+ 训推权重同步**。

---

## 三、算法 → 模型数量与瓶颈对照表

| 算法 | 需要同时驻留的模型 | 在线 Rollout 推理？ | 典型系统瓶颈 |
|---|---|---|---|
| **SFT** | Actor（1 个） | 否 | 标准训练吞吐 |
| **DPO** | Actor + Ref（2 个） | 否 | 类似 SFT，显存略高 |
| **PPO** | Actor + Critic + Ref + RM（**4 个**） | 是 | 显存爆炸、多模型编排、训推切换 |
| **GRPO (RLVR)** | Actor + Ref（**2 个**，规则判分） | **是（一次 G 条长回答）** | **Rollout 推理长尾延迟、KV Cache、权重同步** |

---

## 四、RL Infra 面试必知的关键设计（如 `veRL`）

1. **为什么不能直接用同一个框架做 Rollout 和 Train？**
   - 训练需要 **Megatron / FSDP**（重吞吐、存优化器状态）；
   - Rollout 推理需要 **vLLM / SGLang**（PagedAttention、Continuous Batching、CUDA Graph）。
   - 👉 现代 RL 框架（如字节开源的 **`veRL`**）采用 **Hybrid Engine（混合引擎）** 架构：同一批 GPU 分时复用——Rollout 阶段切给 vLLM/SGLang，Train 阶段切给 FSDP/Megatron，中间通过高效的 **权重重分片（Resharding）与同步** 衔接。
2. **Co-located（共部署）vs Disaggregated（分离部署）**：
   - 共部署：同一组卡既算推理又算训练，卡利用率高但要解决权重重排与显存回收；
   - 分离部署：一部分卡专跑 Rollout，一部分卡专跑训练（可做异步流水线），减少空泡但需跨机传数据/权重。
3. **Agentic RL 的新挑战（2026 热点）**：
   - 多轮工具调用、环境沙箱（代码执行/浏览器）与模型推理交错，导致 GPU 等待外部环境 I/O——这正是 **Agent Infra + RL Infra** 结合点。

---

## 五、精选学习资源（少而精）

- **直觉入门**：
  - 抖音《宾大出逃AI_PhD》：「1小时讲透大模型强化学习所有算法」（周末 1 小时建立直觉，无需背公式）
  - Lilian Weng 博客：*Policy Gradient Algorithms* / *Reward Hacking*
- **经典论文（挑重点看，重点看系统与显存开销）**：
  - **InstructGPT**（PPO / RLHF 经典三步走）
  - **DPO**（*Direct Preference Optimization*）
  - **DeepSeekMath & DeepSeek-R1**（**GRPO** 与 RLVR 必读！）
  - **HybridFlow / veRL**（*HybridFlow: A Flexible and Efficient RLHF Framework* — **AI Infra 必读系统论文**）
- **开源代码与实践**：
  - **`volcengine/verl`**（字节开源的 RLHF/GRPO 系统框架，工业界事实标准之一）
  - **`OpenRLHF/OpenRLHF`**（基于 Ray + vLLM + DeepSpeed 的经典实现）
  - **`huggingface/trl`**（轻量上手跑通最小 GRPO/DPO demo）
