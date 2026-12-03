# TPSGAME

UE 5.8 第三人称**技能竞技**网络切片：1v1 镜像竞技场，2 个英雄 × 3 个技能，服务器权威伤害 + 客户端预测位移。

> 这是一个**求职作品集项目**，目标是练通「Gameplay 系统设计 + 网络同步」这一块，不是完整游戏。

---

## 状态

| 阶段 | 内容 | 状态 |
|---|---|---|
| 架构设计 | 五层架构、18 个类、六条硬契约 | ✅ 完成（见 `Docs/架构设计.md`） |
| 范围定义 | 5 个验收闸门、146h 预算、7 周排期 | ✅ 完成（见 `Docs/阶段一-范围与任务分解.md`） |
| G1 连接基线 | Listen Server + 2 客户端 + 一个复制变量 | ⬜ 未开始 |
| G2 伤害判定 | 服务器权威伤害、Meta 属性入口 | ⬜ 未开始 |
| G3 技能交互 | 2 英雄 × 3 技能、三条可复现交互 | ⬜ 未开始 |
| G4 网络同步 | 属性复制 + RPC + 预测位移 | ⬜ 未开始 |
| G5 手感量化 | 输入到表现 ≤ 1 帧 + 前后对比数据 | ⬜ 未开始 |

---

## 技术栈

| 项 | 选择 | 备注 |
|---|---|---|
| 引擎 | Unreal Engine **5.8.4** | |
| 语言 | C++（C++20） | 核心逻辑全 C++，配置与表现留蓝图 |
| 技能框架 | **GAS**（Gameplay Ability System） | |
| 输入 | Enhanced Input | 技能输入用 `InputTag` 而非枚举 |
| AI | StateTree | 阶段二启用 |
| UI | UMG | C++ 只留数据接口 |
| 版本控制 | Git | |

### 明确**不用**的东西

- **Iris**（5.8 仍标 Experimental）
- **Mover / Network Prediction**（Experimental / Beta 0.1）——只在阶段二做一次对照实验
- **行为树**（资产只能手工建，且当前工具链不支持生成）

---

## 核心设计决策

| # | 决策 | 理由 |
|---|---|---|
| D1 | ASC 挂 `PlayerState` 而不是 `Character` | 死亡重生不丢 buff；ASC 寿命等于玩家 |
| D2 | 伤害入口用 Meta 属性 `IncomingDamage` | 护盾/减伤/暴击集中在 `PostGameplayEffectExecute` 一处 |
| D3 | 移动用 CMC，不用 Mover | 成熟、可观测、面试标准答案 |
| D4 | 表现全部走 `GameplayCue` | Cue 参与复制，天然「服务器判、客户端演」 |
| D5 | 英雄差异用 `AbilitySet` 数据资产 | 加英雄不改 C++ |

完整记录见 [`Docs/架构设计.md`](Docs/架构设计.md)。

---

## 六条硬契约

代码评审按这六条卡：

1. 扣血只能走 `ApplyDamage` → `GE_Damage` → `IncomingDamage`，禁止直接 `SetHealth`
2. 表现只能走 `GameplayCue`
3. UI 只读
4. `PlayerController` 只转发输入
5. 客户端要读的全局数据放 `GameState`，不放 `GameMode`
6. 资产引用只有一处（`UTPSHeroDefinition`）

---

## 目录结构

```
Source/TPSGAME/
├── Core/           GameMode / GameState / PlayerController / PlayerState
├── Character/      Hero（表现层，不含战斗逻辑）
├── AbilitySystem/  ASC / AttributeSet / GA 基类 / AbilitySet
├── Combat/         伤害入口、命中判定、投射物
├── AI/             阶段二启用
└── UI/             HUD 基类

Content/TPSGame/
├── Maps/           Arena_01
├── Heroes/         Hero_A / Hero_B
├── Abilities/      GA_* / GE_* / GC_*
└── UI/             WBP_*

Docs/
├── 架构设计.md
└── 阶段一-范围与任务分解.md
```

---

## 本地运行

1. 用 **UE 5.8.4** 打开 `TPSGAME.uproject`
2. 首次：右键 `.uproject` → `Generate Visual Studio project files`，然后用 **`Development Editor` + `Win64`** 配置编译
3. 编辑器 **Play** 按钮旁选 **`Play As Listen Server`**，`Number of Players` 设为 **2**
4. 打包前记得关闭 `ModelContextProtocol` / `AllToolsets` 插件（它们标了 `NoRedist`，会导致打包失败）

---

## 已知限制

- 无美术资产：白盒场景 + 官方 Mannequin
- 仅支持 2 人 Listen Server，无专用服务器
- 未实现回溯补偿（Lag Compensation）
- 无匹配 / 选人 / 经济系统

---

## 文档索引

- [架构设计](Docs/架构设计.md) —— 分层、类职责、网络权威表、决策记录
- [阶段一范围与任务分解](Docs/阶段一-范围与任务分解.md) —— 5 个闸门、工时预算、周计划、降级方案
