# Run（奔跑）· 动画说明

## 用途
角色常态移动速度下的跑动动画。442 个 FBX。

## 结构
按 `Loop_<方向>` 组织（F/B/FL/FR/BL/BR/LL/RR/LR/RL），另有 `Start` / `Stop` / `Turn` / `Pivot` / `Transition` / `Reface` 等模式，命名规则见总索引。

## 阶段一推荐（已确认文件名）

| # | 文件 | 用途 |
|---|---|---|
| 1 | `M_Neutral_Run_Loop_F.FBX` | 主循环 |
| 2 | `M_Neutral_Run_Loop_F_L_20.FBX` | 左偏 20° |
| 3 | `M_Neutral_Run_Loop_F_R_20.FBX` | 右偏 20° |
| 4 | `M_Neutral_Run_Loop_FL.FBX` | 左前 45° |
| 5 | `M_Neutral_Run_Loop_FR.FBX` | 右前 45° |

起步/停止动画在本目录内搜索 `Run_Start` / `Run_Stop`，按 `_Lfoot` 相位取一组即可。

## 为什么不用其余的
与 Walk 同理：`Box` / `Diamond` / `Hourglass` / `Prism` 是 Motion Matching 训练数据，普通 BlendSpace 用不上。

## 使用注意
- `Loop_F` 勾 `Loop`。
- 跑速要和 `CharacterMovement::MaxWalkSpeed` 对得上，否则脚打滑（第 1 步先用 600，再按视觉微调）。
