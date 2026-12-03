# LookAtPOI（注视目标）· 动画说明

## 用途
角色在**不同移动状态下转头看向某个兴趣点**（Point of Interest）的动画。11 个 FBX。

## 已确认的文件

| 文件 | 含义 |
|---|---|
| `LookAtPOI_test_crouch_loop.FBX` | 蹲姿看目标的循环 |
| `LookAtPOI_test_patrol_idle_loop_V2.FBX` | 巡逻待机时看目标 |
| `LookAtPOI_test_patrol_walk_01_V2.FBX` | 巡逻行走时看目标（版本 1） |
| `LookAtPOI_test_patrol_walk_02_V2.FBX` | 巡逻行走时看目标（版本 2） |
| `LookAtPOI_test_relaxed_idle_loop.FBX` | 松弛待机看目标 |
| `LookAtPOI_test_relaxed_idle_loop_add.FBX` | 松弛待机看目标（additive 版） |
| `LookAtPOI_test_sprint_loop.FBX` | 冲刺时看目标 |
| `LookAtPOI_test_walk_loop.FBX` | 行走时看目标 |
| `LookAtPOI_test_relaxed_gesture_agree_v2 / _disagree_v2 / _come_on_in.FBX` | 手势应答（同意/不同意/示意进来） |

## 阶段一怎么用
**跳过。** 理由：

1. 你的敌人 AI 在阶段二才做，PVE 兵线才有"看向玩家"的需求
2. 玩家角色不需要"看兴趣点"
3. `gesture_*` 三个是 NPC 对话手势，和竞技射击无关

## 阶段二可能用到
做兵线 AI 时，敌人"发现玩家"的瞬间如果用 `LookAtPOI` 配 `Aim Offset` 会更自然。到那时再导入。
