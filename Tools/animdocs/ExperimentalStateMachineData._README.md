# ExperimentalStateMachineData（实验数据）· 说明

## 里面是什么
**只有 1 个文件，而且不是动画。**

```
StrafeOffsetCurveContainer.FBX
```

从名字看，它是**横移偏移曲线容器**（Strafe Offset Curve Container）：给 Motion Matching 用的"横移时骨骼偏移量"曲线数据，不是动作序列。

## 阶段一怎么用
**不要导入。**

即使导入，它也不会变成可播放的动画序列，只会在 Content 里多一个看不懂的资产。用普通 BlendSpace + AimOffset 完全不需要它。

## 阶段二可能用到
只有当你真的启用 **Motion Matching（PoseSearch）** 做横移时，这个曲线容器才有意义。到那时再回来处理。

## 备注
这个文件夹的名字（Experimental = 实验性）本身就说明它不属于"动画素材"，是 GASP 工程里配套的状态机实验数据。
