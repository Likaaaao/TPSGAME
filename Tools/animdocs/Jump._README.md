# Jump（跳跃）· 动画说明

## 用途
起跳、空中、落地的全部动画。145 个 FBX，覆盖不同方向、不同起跳速度、不同落地冲击。

## 命名模式
```
Jump_<方向>_<阶段>_<语境>_<强度>[_<起步脚>]
```

已确认的落地类文件（B = 向后跳）：

| 文件 | 含义 |
|---|---|
| `M_Neutral_Jump_B_Land_Run_Heavy.FBX` | 向后跳、从跑动落地、重落地 |
| `M_Neutral_Jump_B_Land_Run_Light.FBX` | 向后跳、从跑动落地、轻落地 |
| `M_Neutral_Jump_B_Land_Stand_Heavy_Lfoot.FBX` | 向后跳、站立落地、重、左脚相位 |
| `M_Neutral_Jump_B_Land_Stand_Light_Lfoot.FBX` | 向后跳、站立落地、轻、左脚相位 |
| `M_Neutral_Jump_B_Land_Walk_Heavy.FBX` | 向后跳、从行走落地、重 |

前向（`F`）的同构文件在同一目录，搜索 `Jump_F_Start` / `Jump_F_Apex` / `Jump_F_Land` 即可。

## 阶段一推荐（已确认真实文件名）

| 阶段 | 文件 | 说明 |
|---|---|---|
| 起跳（站立） | `M_Neutral_Jump_F_Start_Stand_Lfoot.FBX` | 站着起跳 |
| 起跳（助跑） | `M_Neutral_Jump_F_Start_Run_Lfoot.FBX` | 跑动中起跳 |
| 落地（站立） | `M_Neutral_Jump_F_Land_Stand_Light_Lfoot.FBX` | 站着落地，轻 |
| 落地（跑动） | `M_Neutral_Jump_F_Land_Run_Light_Lfoot.FBX` | 跑动落地，轻 |

## 重要：这套动画没有"空中循环"

**注意：F 方向没有 `Apex` 也没有 `Loop` 文件。** 空中阶段只有 `Off_*`（离地瞬间）：

| 文件 | 含义 |
|---|---|
| `M_Neutral_Jump_F_Off_Run_Lfoot.FBX` | 跑动中离地 |
| `M_Neutral_Jump_F_Off_Walk_Lfoot.FBX` | 行走中离地 |

所以 3 段式跳跃要这样拼：

```
按空格 → 播 Jump_F_Start_Stand（约 0.3s）
       → 空中保持跳跃姿态（用 AnimBP 的 InAir 状态，身体保持一个 Pose，不做循环）
       → Landed 事件 → 播 Jump_F_Land_Stand_Light
```

**空中没有循环动画是正常的**——真实跳跃的滞空时间不到 1 秒，靠姿态插值就够，不需要循环。

## 为什么不用其余的
- `Heavy` 是重落地（高空坠落），阶段一没有高低差场景。
- `Sprint` 落地对应冲刺跳跃，你的冲刺是技能，不走普通跳跃。
- `Stumble`（踉跄落地）、`Roll`（翻滚落地）需要额外逻辑。
- `B` / `BL` / `BR` 是向后跳，没有对应的输入逻辑。

## 使用注意
1. `Apex`/`Loop` 类要勾 `Loop`。
2. 落地动画必须在 `Landed` 事件里播，且和 `CharacterMovement::JumpZVelocity` 匹配，否则会"脚下没着地就开始播落地"。
3. 全部根运动，导入时勾 `Force Root Lock`。
