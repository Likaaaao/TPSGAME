# Sprint（冲刺）· 动画说明

## 用途
比 Run 更快的冲刺动画。58 个 FBX。**技能 B（位移）可以直接借用这里的起步动作。**

## 阶段一推荐（已确认文件名）

| # | 文件 | 用途 |
|---|---|---|
| 1 | `M_Neutral_Sprint_Loop_F.FBX` | 冲刺循环 |
| 2 | `M_Neutral_Sprint_Loop_F_L_20.FBX` | 左偏 20° |
| 3 | `M_Neutral_Sprint_Loop_F_R_20.FBX` | 右偏 20° |
| 4 | `M_Neutral_Sprint_Reface_Start_F_L_090.FBX` | 起步转向（左 90°） |
| 5 | `M_Neutral_Sprint_Reface_Start_F_R_090.FBX` | 起步转向（右 90°） |

## 和位移技能的关系
你的技能 B 是"冲刺/突进"。两种做法：

- **简单版**：直接播 `Sprint_Loop_F` + CMC 加速，不做专门动画
- **表现版**（阶段二）：用 `Sprint_Reface_Start_*` 做起步，配 Root Motion Source 的预测位移

阶段一用简单版即可，省 4 小时。

## 使用注意
- `Loop_F` 勾 `Loop`。
- 冲刺速度通常 900–1200，注意和动画播放速率匹配（`Anim Rate Scale`）。
