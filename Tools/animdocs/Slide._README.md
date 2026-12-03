# Slide（滑铲）· 动画说明

## 用途
滑铲动作：进入滑铲、滑铲循环、退出（回到蹲或站立）。40 个 FBX。

## 命名
```
M_<体态>_Slide_<姿势>_<阶段>.FBX
```
- `姿势`：`FootOut`（一脚前伸）/ `KneesOut`（双膝外展）
- `阶段`：`Loop`（滑行中）/ `Out_Idle_Crouch`（起身接蹲）/ `Out_Idle_Stand`（起身接站）

已确认：`M_Neutral_Slide_FootOut_Loop.FBX`、`M_Neutral_Slide_KneesOut_Out_Idle_Stand.FBX` 等；`Relaxed` 体态另有同构一套。

## 阶段一怎么用
**跳过。**

理由：滑铲需要一整套额外逻辑——滑铲触发条件、滑铲中的碰撞体变化、滑铲冷却、网络同步。这是"一个技能"的工作量，而你的阶段一已经有 3 个技能。

## 阶段二可能用到
如果技能 B 从"冲刺"改成"滑铲冲刺"，这套就能用。但要重新评估工时（滑铲的网络同步比冲刺复杂）。
