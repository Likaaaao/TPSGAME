# Poses（姿态库）· 动画说明

## 用途
**静态姿态参考库**，不是循环动画。用于做 Additive（叠加）动画和姿态匹配。33 个 FBX。

## 已确认的文件

| 文件 | 含义 |
|---|---|
| `M_Neutral_Run_Lean_Pose_Base.FBX` | 跑动倾斜的中性基准姿态 |
| `M_Neutral_Run_Lean_Pose_Left.FBX` | 左倾姿态 |
| `M_Neutral_Run_Lean_Pose_Right.FBX` | 右倾姿态 |
| `M_Neutral_Run_Lean_Pose_Left_into / _out.FBX` | 进入/退出左倾的过渡 |
| `M_Neutral_Run_Pose_F_hold.FBX` | 前向持握姿态 |

## 用途解释
`Lean`（倾斜）是第三人称手感的关键细节：角色跑动转弯时上半身朝转弯方向压——没有这个，转弯会显得"僵直"。

典型用法：以 `Pose_Base` 为基准，`Pose_Left/Right` 作为 **Additive** 叠加到跑动循环上，用一个 -1 到 +1 的参数控制倾斜方向。

## 阶段一怎么用
**可以完全跳过。** 理由：这属于"手感打磨"，是你 G5 阶段的事，而且要先有稳定的跑动循环才有意义。

## 使用注意
- 这是**单帧姿态**，不是动画，导入后时间长度极短。
- 要做 Additive 必须先正确设置 `Additive Anim Type` 和 `Base Pose`，设错会看到角色"抽搐"。
