# Walk（行走）· 动画说明

## 用途
角色低速移动（约 0–300 cm/s）的全部动画。446 个 FBX，是最大的一类——因为它是 Motion Matching 的训练数据源。

## 模式含义

| 模式 | 含义 | 什么时候用 |
|---|---|---|
| `Loop_F` | 前向循环 | 常态移动 |
| `Start_F` | 静止 → 起步 | 输入从 0 变非 0 |
| `Stop_F` | 行走 → 停止 | 输入归零 |
| `Turn_L_090` | 行进中左转 90° | 急转向 |
| `Pivot_F_B` | 前进中急转成后退 | 反向输入 |
| `Arc_F_Tight_L` | 窄弧线左转 | 摇杆画弧 |
| `Reface_Start_F_L_180` | 原地转身 180° | 起步前调头 |
| `Transition_Run_to_Walk` | 跑 → 走 | 速度跨越阈值 |
| `Shuffle_F_RFF_to_LFF` | 碎步换脚 | 小范围调位 |
| `Circle_Strafe_L` | 绕圈横移 | 侧移绕圈 |
| `Box` / `Diamond` / `Hourglass` / `Prism` | 直角/菱形/沙漏/棱柱路径 | **Motion Matching 训练数据** |

## 阶段一推荐（8 个，已确认文件名）

| # | 文件 | 用途 |
|---|---|---|
| 1 | `M_Neutral_Walk_Loop_F.FBX` | 主循环 |
| 2 | `M_Neutral_Walk_Loop_F_L_20.FBX` | 左偏 20° 循环 |
| 3 | `M_Neutral_Walk_Loop_F_R_20.FBX` | 右偏 20° 循环 |
| 4 | `M_Neutral_Walk_Loop_FL.FBX` | 左前 45° 循环 |
| 5 | `M_Neutral_Walk_Loop_FR.FBX` | 右前 45° 循环 |
| 6 | `M_Neutral_Walk_Start_F_Lfoot.FBX` | 起步（左脚相位） |
| 7 | `M_Neutral_Walk_Stop_F_Lfoot.FBX` | 停止（左脚相位） |
| 8 | `M_Neutral_Walk_Loop_B.FBX` | 后退循环 |

## 为什么不用其余的

- `Box` / `Diamond` / `Hourglass` / `Prism` 四个系列占了本目录很大比例，是**给 Motion Matching 的路径训练数据**，用 BlendSpace 时完全是废数据。
- `Turn_L/R_045/090/135/180` 要配 Montage + 转向逻辑，阶段一用 `Loop_F_L_20 / R_20` 加插值即可。
- `Pivot` / `Shuffle` / `Spin` 属于高级位移修正，阶段二再说。

## 使用注意

1. `Loop_*` 导入后必须在 `Asset Details` 勾 **`Loop`**，否则播一遍就停。
2. `Start` / `Stop` 必须成对用：只播 `Start` 不接 `Loop`，角色会“起步后原地踏步”。
3. `_Lfoot` / `_Rfoot` 是同一动作的两个相位版本。不做脚部同步就固定用 `_Lfoot`。
