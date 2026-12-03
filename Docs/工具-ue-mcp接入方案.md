# 工具：ue-mcp 接入方案（待执行）

> 记录日期：2026-12-03
> 状态：**未安装**，等用户手动安装
> 目的：换掉或补充 Epic 官方 ModelContextProtocol，补齐官方工具集缺的能力

---

## 一、为什么要装

| 能力 | 官方 MCP | ue-mcp |
|---|---|---|
| 动画域（动画蓝图 / 蒙太奇 / 混合空间 / 重定向 / Control Rig） | ❌ 只有只读的 BehaviorTree，无 AnimGraph | ✅ 文档声明支持 |
| C++ 工具链（查引擎符号、lint 头文件、构建、Live Coding） | ❌ | ✅ `verify_symbols` / `lint_cpp_header` / `build` / `live_coding_compile` |
| 多步工作流 + 失败回滚（YAML Flows） | ❌ | ✅ |
| 域覆盖（材质 / PCG / 植被 / 地形 / 音频 / Niantic） | 部分 | ✅ 更全 |
| 授权 | 引擎自带（NoRedist） | MIT |

**最高价值项**：C++ 符号检索 + 头文件 lint。写 GAS 代码时能先确认 API 存在、拿到正确的 `#include` 和模块名，省掉一半"编译-报错-再查"的循环。

---

## 二、安装步骤

```powershell
# 1. 需要 Node.js 20+
node -v

# 2. 初始化（会安装编辑器插件、写 MCP 客户端配置）
npx ue-mcp init

# 3. 重启 UE 编辑器一次，让桥接插件加载
```

---

## 三、接进 DSH 的配置

追加到 `C:\Users\34057\.dsh\profiles\desktop\cordis.patch.yml`（以及 `web` 那份）末尾：

```yaml
# ue-mcp（社区版，与 mcp-unreal 二选一）
- insert:
    - id: mcp-uemcp
      name: '@deepseek-ai/dsh-mcp-client'
      config:
        serverName: uemcp
        transport: stdio
        # Windows 上 npx 是 .cmd，直接 spawn 会失败，必须用 cmd 包一层
        command: 'C:\Windows\System32\cmd.exe'
        args: ['/c', 'npx', '-y', 'ue-mcp']
        # build / build_engine_index 这类动作要跑几分钟
        toolCallTimeoutMs: 180000
```

改完**重启 DSH**。

---

## 四、三步验证（可证伪）

装完先让它做这三件事，**全过才切换**：

| # | 验证项 | 通过标准 |
|---|---|---|
| 1 | 创建 AnimBP，Target Skeleton = `SK_Mannequin` | 资产出现在 Content 里 |
| 2 | AnimGraph 里加 BlendSpacePlayer + Output Pose 并连线 | 图里能看到两个节点和一条连线 |
| 3 | 编译 | 0 error |

任何一步失败 → 退回官方 MCP，不恋战。

---

## 五、切换规则（重要）

**它和 Epic 官方 MCP 只能留一套**，两套同时驱动一个编辑器会互相干扰。

正确顺序：

```
1. 先保留 mcp-unreal，安装 ue-mcp 并完成验证
2. 验证通过 → 在 cordis.patch.yml 里把 mcp-unreal 那段注释掉
3. 重启 DSH
```

**不要先关官方再验证**——验证失败时你会两套都没有。

回滚：把注释去掉，删掉或注释 `mcp-uemcp` 段，重启 DSH。

---

## 六、已知不确定点

| 项 | 状态 |
|---|---|
| 动画图节点覆盖范围 | 文档写"读写图表、节点、引脚"，但**具体支持哪些 AnimGraphNode 未知** |
| 5.8.4 适配 | 声明支持 5.4–5.9，小版本差异未验证 |
| 编译失败时报错是否可读 | 未验证 |
| 与官方 MCP 的端口/通道冲突 | 未实测，只知道它自己会检测官方服务并存 |

---

## 七、参考

- 官网：https://ue-mcp.com/
- 工具参考：https://ue-mcp.com/docs/tool-reference
- GitHub：https://github.com/db-lyon/ue-mcp
