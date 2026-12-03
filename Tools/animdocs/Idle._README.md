# Idle（待机）· 动画说明

## 用途
角色静止时的动画：站立待机循环、蹲姿待机、待机时的转身、以及待机中的小动作（Break）。45 个 FBX。

## 已确认的文件

| 文件 | 含义 |
|---|---|
| `M_Neutral_Idle_turn_left.FBX` | 站立待机时向左转身 |
| `M_Neutral_Idle_turn_right.FBX` | 站立待机时向右转身 |
| `M_Neutral_Crouch_Idle_Loop.FBX` | 蹲姿待机循环 |
| `M_Neutral_Crouch_Idle_Break_v01 ~ v05.FBX` | 蹲姿待机的小动作（换重心等） |

站立待机主循环：`M_Neutral_Stand_Idle_Loop.FBX`（**Stand 不能省**，蹲姿是 `Crouch_Idle_Loop`）。

## 阶段一推荐

| # | 文件 | 用途 |
|---|---|---|
| 1 | `M_Neutral_Stand_Idle_Loop.FBX` | 站立主循环 |
| 2 | `M_Neutral_Stand_Idle_Break_v01.FBX` | 待机小动作（可选，增加生气） |
| 3 | `M_Neutral_Idle_turn_left.FBX` | 待机左转 |
| 4 | `M_Neutral_Idle_turn_right.FBX` | 待机右转 |

**蹲姿的 4 类全部跳过**——阶段一没有蹲键。

## 使用注意
- 待机循环必须勾 `Loop`。
- 待机转身（`turn_left/right`）在第三人称里很重要：玩家转鼠标、角色站着不动时，如果直接插值 Rotation 会"滑脚"。用这两段配 `Turn In Place` 逻辑可以解决，但这属于**手感优化（G5）**，阶段一可以先不做。
