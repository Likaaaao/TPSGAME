# Crouch（蹲伏）· 动画说明

## 用途
蹲姿下的全套移动动画：蹲着走、蹲着跑、蹲姿转向、蹲姿起停。**431 个 FBX，是第二大目录。**

## 结构
和站立版完全同构，只是类别段换成 `Crouch`：
- `Crouch_Idle_Turn_045/090/135/180_L/R` —— 蹲姿原地转身
- `Crouch_Loop_<方向>` / `Crouch_Start_<方向>` / `Crouch_Stop_<方向>`
- `Crouch_Box_*` / `Crouch_Diamond_*` / `Crouch_Hourglass_*` / `Crouch_Prism_*` —— Motion Matching 路径数据

## 阶段一怎么用
**全部跳过。**

理由：你的项目没有蹲键，`ATPSHeroCharacter` 也没有蹲的输入和状态。导入 431 个用不到的动画，只会让编辑器启动变慢、Content Browser 变卡。

## 阶段二再考虑
如果以后要做"掩体射击"，蹲姿是必需的。到那时再导入，只取 `Crouch_Loop_F` + `Crouch_Idle_Loop` + `Crouch_Start/Stop_F` 约 5 个即可。
