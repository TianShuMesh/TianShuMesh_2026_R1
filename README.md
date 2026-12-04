# 天枢网格 TianShuMesh 2026 R1

**面向电磁多物理场有限元仿真的自适应非结构网格生成软件与 C++ SDK**  
*Adaptive Unstructured Mesh Generation Software & C++ SDK for Electromagnetic and Multiphysics Finite Element Simulation*

**电子科技大学 · 大型电磁工业软件教育部重点实验室**  
*Key Laboratory of Large-Scale Electromagnetic Industrial Software, Ministry of Education, University of Electronic Science and Technology of China (UESTC)*

[**简体中文**](#cn) | [**English**](#english) · [中文发布说明 (PDF)](天枢网格_2026_R1_Release_Note.pdf) · [Release Notes (PDF)](TianShuMesh_2026_R1_Release_Note.pdf) · [桌面软件帮助 (PDF)](天枢网格_2026_R1_独立桌面软件_帮助文档.pdf) · [SDK 帮助文档 (PDF)](天枢网格_2026_R1_SDK_帮助文档.pdf) · [SDK 快速接入指南](TianShuMesh_2026_R1_SDK/README.md)

---

<a id="cn"></a>

| 发布信息 | 说明 |
| --- | --- |
| **发布版本** | `TianShuMesh 2026 R1`（首次公开发布 / Initial Public Release） |
| **发布日期** | `2026-12-05` |
| **支持平台** | Windows 10 / Windows 11 x64（推荐 Windows 11 x64） |
| **交付形态** | **天枢网格独立桌面软件**（交互式桌面安装程序） + **天枢网格 C++ SDK**（Release / Debug 双配置开发包） |
| **发布仓库** | https://github.com/TianShuMesh/TianShuMesh_2026_R1 （收录于 [EMCAE 产品总库](https://github.com/EMCAE-Support/EMCAE)） |
| **技术支持与商务联系** | [GitHub Issues](https://github.com/TianShuMesh/TianShuMesh_2026_R1/issues) · `tianshumesh@gmail.com` |

---

## 一、产品概述

**天枢网格（TianShuMesh）** 由电子科技大学**大型电磁工业软件教育部重点实验室**自主研发，是一款面向高频/低频电磁及多物理场有限元（FEM）等数值仿真的自适应非结构网格生成软件。软件针对复杂电子装备与多部件装配中常见的脏几何缺陷、跨尺度微小特征、多材料共形界面与周期电磁结构等前处理难题，以 CAD 几何模型或封闭表面网格为输入，提供**几何诊断与自动清理、非流形虚拟几何层构建、先验自适应尺寸场控制、一维/二维/三维递进式网格剖分、显式周期面零残差匹配、生成后自适应细化、多准则质量优化以及几何物理属性映射**等完整前处理能力，生成的网格可直接服务于各类有限元与数值求解器。

`TianShuMesh 2026 R1` 底层共用一套高性能 C++ 几何与网格计算内核，兼顾独立工程交互与求解器进程内深度集成，对外同步提供两种交付形态：

- **天枢网格独立桌面软件**：面向工程前处理人员的交互式桌面软件，集工程管理（`.mproj`）、几何导入与参数化建模、几何诊断与自动清理、材料/边界/激励前处理、2D/3D 网格剖分与优化、三维切面浏览及质量评价图表于一体。
- **天枢网格 C++ SDK**：面向有限元求解器研发与二次开发团队的 Windows x64（Release / Debug 双配置）独立开发包，包含 10 个核心功能模块的公开头文件、导入库、动态运行库、4 套 Visual Studio 2022 自包含示例工程及 5 组典型电磁工程算例。

---

## 二、仓库交付清单与目录导航

本仓库包含天枢网格 `2026 R1` 的全部正式交付程序、开发包、文档与演示材料（注：`.exe` 安装程序与 `.pptx` 技术报告通过 **Git LFS** 托管，使用 `git clone` 克隆仓库前请确认本机已执行 `git lfs install`）：

| 文件 / 目录 | 类型 | 说明 |
| --- | --- | --- |
| [`TianShuMesh_2026_R1_Standalone Desktop Software_x64_Setup.exe`](TianShuMesh_2026_R1_Standalone%20Desktop%20Software_x64_Setup.exe) | 桌面端安装包 | 天枢网格独立桌面软件 Windows x64 安装程序（内置运行依赖与默认配置） |
| [`TianShuMesh_2026_R1_SDK/`](TianShuMesh_2026_R1_SDK/) | C++ 开发包 | 完全自包含的 C++ SDK（含头文件、Release/Debug 库与运行库、4 套 VS2022 示例与 5 组工程算例） |
| [`TianShuMesh_2026_R1_SDK/README.md`](TianShuMesh_2026_R1_SDK/README.md) | 快速指南 | SDK 编译环境要求、4 套示例运行步骤、10 模块接口速查与自有工程接入说明 |
| [`天枢网格_2026_R1_Release_Note.pdf`](天枢网格_2026_R1_Release_Note.pdf) · [`English`](TianShuMesh_2026_R1_Release_Note.pdf) | 发布说明 | 中英文正式软件发布说明（核心算法、交付清单、适用边界、路线图与许可协议 EULA） |
| [`天枢网格_2026_R1_独立桌面软件_帮助文档.pdf`](天枢网格_2026_R1_独立桌面软件_帮助文档.pdf) · [`English`](TianShuMesh_2026_R1_Standalone%20Desktop%20Software_Help.pdf) | 用户手册 | 独立桌面软件完整操作手册（快速入门、特征建模、修复、加密、周期匹配、后处理及 9 套练习案例） |
| [`天枢网格_2026_R1_SDK_帮助文档.pdf`](天枢网格_2026_R1_SDK_帮助文档.pdf) · [`English`](TianShuMesh_2026_R1_SDK_Help.pdf) | 开发手册 | C++ SDK 完整模块架构、数据结构、API 参考手册与集成指南（中英双版本） |
| [`天枢网格：面向电磁计算的非结构网格生成技术与应用.pptx`](天枢网格：面向电磁计算的非结构网格生成技术与应用.pptx) | 技术报告 | 核心算法原理、系统架构与典型电磁工程应用演示文稿 |

---

## 三、核心算法与技术特性

1. **CAD 几何检查与多模式自动化清理（`EModelRepair`）**
   - 支持剖分前按根实体或局部选区独立检查连接性、拓扑闭合性、相交/自相交、参数曲线残差与容差。
   - 采用 **3 档固定预设**（稳定 / 增强 / 激进）与 **9 栏 24 项自定义配置**（连接性、相交、重叠、拓扑、几何重建与简化、参数曲线、特征重建、容差化）三路径隔离架构。
   - 具备**重叠面自动发现裁修与宿主接管**、**缺曲面自动识别补面**、**受损圆角过渡带自动重建**三类定向缺陷重建能力；提供直通文件修复接口 `EMRAutoRepairSatFile` 以及带原实体后继状态（唯一/移除/歧义）的变更证据交付接口 `EMRAutoRepairModelWithDelivery`，保障下游材料、端口与边界映射不断链。

2. **轻量级非流形虚拟几何层（`EModel`）**
   - 将线程级 ACIS 会话管理与模型生命周期解耦，既可使用随包附带的 90 天评估运行环境开箱运行，也可零配置无缝接入宿主程序自有的合法授权 ACIS 环境。
   - 构建统一非流形元胞拓扑（`EGVertex` / `EGEdge` / `EGFace` / `EGRegion`），自动处理多部件共享界面、内嵌金属薄片与独立零厚度薄片（`STANDALONE_SHEET`）的共形单次离散与两侧引用。
   - 完整维护**原始 CAD 实体 ↔ 虚拟拓扑 ↔ 离散网格**三级双向索引，并提供裁剪边/面精确投影、带朝向法向、主曲率与主方向、黎曼度量矩阵及线程安全一阶导数查询，直接支撑电磁高阶曲面有限元基函数贴体映射。

3. **全局尺寸控制与 SPD 张量先验自适应尺寸场（`EMeshAttribute`）**
   - 支持绝对尺寸（`Absolute`）、包围盒对角线比例（`ModelDiagonal`）与参考波长（`ReferenceWavelength`）三种尺寸基准，以及 `Uniform`（均匀）、`Advanced`（高级自适应）、`Auto`（自动）三种模式。
   - 基于曲面法向偏转角（3 种面内高曲率采样模式）与几何邻近因子自动加密细小特征与窄缝；采用**对称正定（SPD）度量张量融合**与对数域平滑控制尺寸增长率，依托受约束 Delaunay 背景网格与 AABB 树支持并行构建与连续查询，并支持按面、体及球/盒/圆柱/环面等空间图元布置自定义局部加密源。

4. **双引擎曲面剖分与稳健边界保形四面体生体（`EEdgeMeshGenerate` / `ESurfMeshGenerate` / `ESurfMeshGeneratDA` / `EVolumMeshGenerate`）**
   - **递进式共形曲面离散**：共享几何边按弧长积分仅离散一次并锁定复用；参数域基于第一基本形式构造黎曼各向异性度量消除参数拉伸畸变，支持**约束 Delaunay** 与**前沿推进法（AFT）**双曲面引擎自由切换，自动切分并缝合圆柱、圆环等周期曲面 Seam 接缝与退化极点。
   - **三维四面体剖分与边界恢复**：结合 Shewchuk 自适应精度几何谓词与 Bowyer–Watson 星形空腔恢复生成无翻转正体积四面体；通过精确线面求交、“加点—分裂—小空腔移除”三步法与可选壳变换稳健恢复薄层、重合直边等复杂内部材料界面；同时提供**无需 CAD 模型、由外部水密三角面网格直接生成四面体**的独立入口。

5. **显式刚体周期面配对与零残差双射网格（`ComPeriodic`）**
   - 面向相控阵天线单元胞、频率选择表面（FSS）与旋转电机扇区，支持平移、任意轴旋转（含 180°）、镜像及其组合正交变换 $\mathbf{x}_{\text{slave}} = \mathbf{Q}\mathbf{x}_{\text{master}} + \mathbf{t}$。
   - 在全局均匀尺寸下实现主从面节点与三角形严格一一对应且**坐标残差为 0**，支持体剖分前周期同步面优化（2–2 换边、Laplacian 与数值光顺，校验失败自动原子回滚），并在导出网格时同步生成含双精度坐标、UV 与文件索引映射的 `<meshName>.periodic.json` 侧车文件。

6. **求解器误差驱动的生成后自适应细化（`EMeshAdaptiveRefine`）**
   - 曲面支持边二分与 Rivara 最长边二分，四面体支持 Delaunay 细化与二分细化；支持几何属性场（`Attribute`）、解析源（`Analytic`）以及面向有限元求解器多轮自适应迭代的**全量逐节点目标尺寸（`Vertex`）**三种驱动源，具备迭代轮次、新增单元上限与质量下限预算控制。

7. **20+ 项质量评估与 5 工序可编排质量优化（`EMeshOptimization`）**
   - 内置纵横比（标准 / Frobenius / Gamma / Delta）、Shape、Radius Ratio、Edge Ratio、最小/平均二面角、雅可比与缩放雅可比（Scaled Jacobian）、偏斜度等 20 余项指标。
   - 支持自由编排**广义薄元拓扑分解**（消除 sliver/cap/spade/wedge）、**局部拓扑重连**（2–2 / 2–3 / 3–2 换面与 3–10 环消边）、**3–10 环壳变换**、**Laplacian 光顺**与**多准则数值光顺**（GD / CG / L-BFGS / MinNLC + 对数屏障防翻转），并在体网格优化中完整保留理想导体零厚度独立薄片及其 CAD 面归属。

### 多格式数据交换支持

| 数据交换类别 | 支持格式与附载内容 |
| --- | --- |
| **CAD 几何输入** | **内核原生**：`SAT`（文件路径、内存实体列表或界面导入）；**独立桌面软件另支持**：`SAB`、`STEP` (`.step/.stp`)、`IGES` (`.igs/.iges`)、`Parasolid` (`.x_t/.x_b`)、`JT`、`CATIA` (`.CATPart/.CATProduct`)、`SolidWorks` (`.sldprt/.sldasm`)、`Creo` (`.prt/.asm`) |
| **外部网格输入** | `VTK` / `VTU`、`STL`、`OBJ`、`PLY`、`OFF`、`Gmsh MSH`（ASCII 2.x/4.x）；独立桌面软件另支持 `TetGen / TetView`（同名 `.ele` + `.node`） |
| **网格结果导出** | `VTK` / `VTU`（XML / Legacy，ASCII / Binary，可附载 `vertSize`、`vertType`、`tetQuality`、`triQuality`、`faceEntityID`、`regionEntityID` 等字段）、`TetView`、`Gmsh MSH`、`STL`、`OBJ`、`PLY`、`OFF` |
| **周期配对侧车** | `<meshName>.periodic.json`（双精度坐标、拓扑分类、UV、主从节点/三角形双射表与导出文件编号对照） |

---

## 四、天枢网格独立桌面软件（交互界面端）

天枢网格独立桌面软件面向电磁与多物理场仿真前处理工程师，提供从几何建模修复、物理条件绑定、精细网格控制到三维可视化质量诊断的一体化桌面闭环：

- **双工作模式与多设计工程管理**：以 `.mproj` 工程文件组织多套设计对比方案，提供**网格划分模式**（由 CAD 模型生成 2D/3D 网格）与**网格优化模式**（导入外部网格执行拓扑与光顺优化），支持中英文界面切换、多种图标主题及系统内存占用预警保护。
- **内置参数化特征建模与多维拾取**：支持工作坐标系（WCS）、基准面、参数化约束草图、基本体（球/方块/柱/锥/环）、拉伸/旋转/扫掠/放样、简单孔/锥孔/沉孔/沉头孔、圆角/倒角/抽壳、布尔并差交及线性/圆周阵列与镜像；提供点/线/面/面片/实体多级拾取、曲线/曲面类型过滤、遮挡重叠候选透视预览及拓扑关联扩展。
- **电磁前处理、局部加密与周期配对**：内置几何尺寸查询、最短距离/夹角/半径三维标注测量、小面/短边筛查与自动模型修复；支持电磁材料库检索维护（相对介电常数 $\varepsilon_r$、相对磁导率 $\mu_r$、电导率 $\sigma$、电/磁损耗角正切、磁矫顽力，支持 JSON/XML 批量导入）及边界/激励端口定义绑定；支持 CAD 面/体局部尺寸加密、9 类空间自定义加密源（点/线/折线/平面/圆/球/长方体/圆柱/环面）三维轮廓预览与交互式主从周期面配对。
- **切面浏览、质量图表与随包案例库**：提供线框、实体、网格边检查与 X/Y/Z 轴向交互切平面；支持 20+ 项四面体质量云图着色、直方图/柱状图/折线图统计、异常单元阈值筛查与一键聚焦隔离、异常清单 CSV 导出及 1080p/4K 白底高清渲染图导出；软件“开始 → 案例库”内置 **9 套典型工程交互案例**（板件自适应、多腔装配属性、单腔局部加密对比、分段腔体剖切、环形结构异常定位、PCB 生成与优化对比、立方体周期匹配、草图拉伸建模、双腔体连续修复）。

### 运行环境与快速上手

- **操作系统**：Windows 10 / Windows 11 x64（推荐 Windows 11 x64）
- **运行依赖**：随安装包提供原生运行库与默认配置，系统需具备 `Microsoft VC++ v14 x64 Redistributable` 与 `.NET 10 Desktop Runtime x64`（无需安装任何编译器或开发环境）。

1. **安装与新建工程**：运行 [`TianShuMesh_2026_R1_Standalone Desktop Software_x64_Setup.exe`](TianShuMesh_2026_R1_Standalone%20Desktop%20Software_x64_Setup.exe) 完成安装并启动软件；在“开始”页签新建**网格划分**或**网格优化**工程（建议使用纯英文/数字路径），也可直接从“开始 → 案例库”打开随附练习案例。
2. **几何准备与修复**：在“建模”页签导入 CAD 模型（或通过“特征建模”自建几何），按需执行几何测量与小几何筛查；在“模型处理”页签启用**模型修复**并核对修复后几何。
3. **前处理与网格生成**：按需完成材料、边界/激励设置以及局部加密或周期主从面配对；在“2D / 3D”页签配置全局尺寸与自适应开关，点击**网格生成**（优化工程点击**网格优化**），通过任务进度窗格与信息窗口实时查看阶段日志。
4. **后处理检查与交付**：点击**网格展示**打开结果，在“后处理”页签启用 **X/Y/Z 切面**检查内部体单元，运行**评价选择**与**图表展示 / 异常检查**复核网格质量，保存 `.mproj` 工程并导出所需网格文件。完整图文指引详见 [《独立桌面软件帮助文档》](天枢网格_2026_R1_独立桌面软件_帮助文档.pdf)。

---

## 五、天枢网格 C++ SDK（二次开发包）

[`TianShuMesh_2026_R1_SDK/`](TianShuMesh_2026_R1_SDK/) 目录保持完全自包含，提供 **Release**（`win-x64`）与 **Debug**（`win-x64-debug`，天枢自有模块与支持库均带 `d` 后缀）双配置二进制载荷，开箱即可在 Visual Studio 2022 中编译运行或集成至自有求解器工程。

### 1. SDK 目录结构与 10 大功能模块

```text
TianShuMesh_2026_R1_SDK/
├── include/
│   ├── ComLib/          # 10 个头文件：10 个功能模块公开头（网格实体与属性以不透明句柄暴露，内部类成员通过 TISINTERNAL 隔离）
│   └── Common/          # 12 个头文件：公共常量、结构化日志、张量/点向量、周期配对与 VTK 写出器头
├── lib/
│   ├── win-x64/         # 18 个 Release 导入库（10 模块 + CommonSupport.lib + 7 个 VTK 9.5 导入库）
│   └── win-x64-debug/   # 18 个 Debug 导入库（10 模块 d + CommonSupportd.lib + 7 个 VTK 9.5 导入库）
├── bin/
│   ├── win-x64/         # 38 个 Release 运行文件（模块 DLL + CommonSupport.dll + 几何/渲染/VTK DLL + 预置 INI 模板）
│   └── win-x64-debug/   # 38 个 Debug 运行文件与预置 INI 模板
├── examples/            # TianShuSdkExamples.sln 及 4 套独立 VS2022 示例源码、专属 SAT 模型与默认参考 VTU 网格
├── cases/               # 5 组典型电磁器件与天线阵列 SAT 工程算例及模型预览图（1.sat ~ 5.sat）
└── README.md            # SDK 详细调用链路、编译参数与常见问题排查指南
```

| 分类 | 模块名称 | 公开头文件 | 核心职责 |
| --- | --- | --- | --- |
| 基础 | `EModel` | [`EModel.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EModel.h) | ACIS 会话管理、SAT 读入、非流形虚拟拓扑构建、高精度几何查询与 CAD/网格双向关联 |
| 基础 | `EMesh` | [`EMesh.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EMesh.h) | 网格实体容器、周期匹配预检/校验/映射查询及多格式网格导入导出 |
| 修复 | `EModelRepair` | [`EModelRepair.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EModelRepair.h) | CAD 脏几何诊断、3 档预设与 9 栏精细自动修复、直通 SAT 修复及实体后继交付 |
| 尺寸 | `EMeshAttribute` | [`EMeshAttribute.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EMeshAttribute.h) | 全局尺寸基准、SPD 度量张量自适应背景场、面/体/空间加密源与并行队列清理 |
| 网格 | `EEdgeMeshGenerate` | [`EEdgeMeshGenerate.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EEdgeMeshGenerate.h) | 沿局部尺寸场的弧长积分一维几何边共形离散 |
| 网格 | `ESurfMeshGenerate` | [`ESurfMeshGenerate.h`](TianShuMesh_2026_R1_SDK/include/ComLib/ESurfMeshGenerate.h) | 黎曼度量映射下的约束 Delaunay 二维曲面三角形剖分 |
| 网格 | `ESurfMeshGeneratDA` | [`ESurfMeshGeneratDA.h`](TianShuMesh_2026_R1_SDK/include/ComLib/ESurfMeshGeneratDA.h) | 黎曼度量映射下的前沿推进法（AFT / DA）二维曲面三角形剖分 |
| 网格 | `EVolumMeshGenerate` | [`EVolumMeshGenerate.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EVolumMeshGenerate.h) | 三维边界保形 Delaunay 四面体剖分、复杂内界面恢复及外部水密表面网格直接生体 |
| 细化 | `EMeshAdaptiveRefine` | [`EMeshAdaptiveRefine.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EMeshAdaptiveRefine.h) | 面/体网格生成后自适应局部细化（支持求解器逐节点目标尺寸驱动） |
| 优化 | `EMeshOptimization` | [`EMeshOptimization.h`](TianShuMesh_2026_R1_SDK/include/ComLib/EMeshOptimization.h) | 20+ 项质量指标评估、薄元分解、局部拓扑重连、壳变换与多准则数值光顺 |

> **配套动态支持库 `CommonSupport.dll` / `CommonSupport.lib`**：内置封装 VTK 9.5 依赖并提供 `ComPoint`、`ComTensor`、`ComVtr`、`ComLogger`、`ComVtkWriter` / `MeshVtkWriter` 等公共实现，消费工程链接 `CommonSupport(d).lib` 即可跨 VS2022 各小版本工具集稳定工作，无需手动链接 7 个 VTK 导入库。

### 2. 四套随包 VS2022 示例工程

[`TianShuMesh_2026_R1_SDK/examples/`](TianShuMesh_2026_R1_SDK/examples/) 提供由浅入深的四套 C++20 独立示例（均含中英双语两行注释、专属 SAT 模型与默认参考 VTU 网格）：

| 示例工程 | 样例模型 | 默认参考输出 | 演示链路与适用场景 |
| --- | --- | --- | --- |
| [`Simple.cpp`](TianShuMesh_2026_R1_SDK/examples/Simple.cpp) | [`Simple.sat`](TianShuMesh_2026_R1_SDK/examples/models/Simple.sat) | [`Simple.vtu`](TianShuMesh_2026_R1_SDK/examples/meshes/Simple.vtu) | **极简入门**：4 步完成 ACIS 会话与非流形拓扑构建 → 均匀尺寸边/面/体递进剖分 → VTU 导出与资源释放 |
| [`Comprehensive.cpp`](TianShuMesh_2026_R1_SDK/examples/Comprehensive.cpp) | [`Comprehensive.sat`](TianShuMesh_2026_R1_SDK/examples/models/Comprehensive.sat) | [`Comprehensive.vtu`](TianShuMesh_2026_R1_SDK/examples/meshes/Comprehensive.vtu) | **全流程综合**：双区阶梯同轴谐振腔路径直通修复（`EMRAutoRepairSatFile`）→ 属性附着 → `Advanced` 曲率/邻近自适应与面/体/窄缝球加密 → Delaunay/AFT 切换 → 面/体质量优化 |
| [`Periodic.cpp`](TianShuMesh_2026_R1_SDK/examples/Periodic.cpp) | [`Periodic.sat`](TianShuMesh_2026_R1_SDK/examples/models/Periodic.sat) | [`Periodic.vtu`](TianShuMesh_2026_R1_SDK/examples/meshes/Periodic.vtu) · [`.periodic.json`](TianShuMesh_2026_R1_SDK/examples/meshes/Periodic.periodic.json) | **复杂周期匹配**：四区多层电磁周期单元胞 X/Y 双向 4 组耦合周期面识别、ID 重映射与预解析、双引擎零残差周期剖分与同步面优化、体优化边界锁定及 `.periodic.json` 侧车导出 |
| [`AssemblyandSolveMesh.cpp`](TianShuMesh_2026_R1_SDK/examples/AssemblyandSolveMesh.cpp) | [`AssemblyandSolveMesh.sat`](TianShuMesh_2026_R1_SDK/examples/models/AssemblyandSolveMesh.sat) | [`_Material.vtu`](TianShuMesh_2026_R1_SDK/examples/meshes/AssemblyandSolveMesh_Material.vtu) · [`_Boundary.vtu`](TianShuMesh_2026_R1_SDK/examples/meshes/AssemblyandSolveMesh_Boundary.vtu) | **装配体求解网格提取**：双体相交装配体原始 ACIS 索引向虚拟几何层按优先级传递材料/端口/有限导体/PEC 属性，自适应剖分优化后直接提取有限元求解器节点分类、四面体材料与局部面边界数组 |

### 3. 五组典型电磁工程算例（`SDK/cases/`）

[`TianShuMesh_2026_R1_SDK/cases/`](TianShuMesh_2026_R1_SDK/cases/) 随包附带 5 组典型高频与微波电真空电磁结构 SAT 模型，可直接传入 SDK 示例或导入独立桌面软件进行剖分与质量评估：

| 算例 1：微带贴片天线阵 | 算例 2：多腔同轴滤波器 | 算例 3：侧馈介质谐振腔 | 算例 4：波导膜片滤波器 | 算例 5：螺旋线慢波结构 |
| :---: | :---: | :---: | :---: | :---: |
| <img src="TianShuMesh_2026_R1_SDK/cases/1.png" width="150" alt="Case 1"> | <img src="TianShuMesh_2026_R1_SDK/cases/2.png" width="150" alt="Case 2"> | <img src="TianShuMesh_2026_R1_SDK/cases/3.png" width="150" alt="Case 3"> | <img src="TianShuMesh_2026_R1_SDK/cases/4.png" width="150" alt="Case 4"> | <img src="TianShuMesh_2026_R1_SDK/cases/5.png" width="150" alt="Case 5"> |
| [`1.sat`](TianShuMesh_2026_R1_SDK/cases/1.sat) | [`2.sat`](TianShuMesh_2026_R1_SDK/cases/2.sat) | [`3.sat`](TianShuMesh_2026_R1_SDK/cases/3.sat) | [`4.sat`](TianShuMesh_2026_R1_SDK/cases/4.sat) | [`5.sat`](TianShuMesh_2026_R1_SDK/cases/5.sat) |

### 4. 快速编译运行与工程接入要点

在已安装 **Visual Studio 2022「使用 C++ 的桌面开发」（MSVC v143 x64 + Windows 10/11 SDK）** 的开发机上，可直接打开 [`TianShuSdkExamples.sln`](TianShuMesh_2026_R1_SDK/examples/TianShuSdkExamples.sln) 按 `Ctrl+F5` 运行，或在 **VS2022 开发者 PowerShell** 中执行：

```powershell
cd .\TianShuMesh_2026_R1_SDK\examples
msbuild .\TianShuSdkExamples.sln /p:Configuration=Release /p:Platform=x64 /m
$env:PATH = "..\bin\win-x64;$env:PATH"
.\build\bin\win-x64\TianShuSdkSimple.exe
.\build\bin\win-x64\TianShuSdkComprehensive.exe
.\build\bin\win-x64\TianShuSdkPeriodic.exe
.\build\bin\win-x64\TianShuSdkAssemblyandSolveMesh.exe
```

**接入自有 C++ 工程关键约定**（完整说明见 [`TianShuMesh_2026_R1_SDK/README.md`](TianShuMesh_2026_R1_SDK/README.md)）：
- **包含目录**：必须同时添加 `include/ComLib` 与 `include/Common`。
- **编译器与 ABI 对齐**：统一使用 `MSVC v143 x64`、`C++20`、**`/MD`** 与 **`_ITERATOR_DEBUG_LEVEL=0`**（注意：**Debug 配置下同样必须使用 `/MD` + `_ITERATOR_DEBUG_LEVEL=0` + `MY_DEBUG`，切勿使用 `/MDd` 或定义 `_DEBUG`**），并添加 `WIN32_LEAN_AND_MEAN;NOMINMAX;SPA_NO_AUTO_LINK`。
- **运行配置与资源释放**：使用随包 90 天评估 ACIS 环境时，需在 EXE 同目录放置同名 `.ini` 预置配置文件（可由 `bin/*/TianShuSdkExample.ini` 复制改名），并在结束时严格按逆序释放算法模块 → `EMeshAttributeCleanupParallel()` → `EModelDelete(model)` → `EModelTerminationACIS(&logger)`；使用自有合法授权 ACIS 环境时无需同名 `.ini` 及会话启停调用。

---

## 六、适用边界与后续研发计划

- **当前版本适用边界**：当前支持 `Windows 10 / 11 x64`；显式周期面配对要求全局 `Uniform` 均匀尺寸且同一任务不与局部加密混用；`EMeshAdaptiveRefine` 当前提供局部加密（细化），暂不包含网格粗化，其中 `Vertex` 逐节点尺寸驱动适用于四面体体网格细化。
- **后续重点演进方向**：
  1. **特征级几何自动简化与原生多格式 CAD 扩展**：面向倒角、圆角与盲/通孔发展按电磁尺度与端口保护筛选的自动去特征能力，扩展更多 CAD 格式内核级原生直读。
  2. **多核并行剖分、优化与分布式分区**：推进基于 METIS 加权对偶图分区与 OpenMP 的大规模曲面/四面体并行剖分、区域分解并行优化及分布式求解器网格分区。
  3. **前沿推进棱柱边界层、各向异性网格与质量反馈动网格**：支撑薄涂覆/趋肤深度层棱柱混合网格、IC 封装大长宽比介质层/过孔阵列张量各向异性网格以及热力变形边界随动网格。
  4. **智能网格代理（`MeshAgent`）与跨平台演进**：结合自然语言交互、三维拓扑拾取与内核低质单元闭环诊断降低复杂装配手工调参成本，并持续推进 Linux 等跨平台版本支持。

---

## 七、许可条款摘要（EULA）、技术支持与致谢

### 1. 最终用户许可与使用约束摘要

`TianShuMesh 2026 R1` 以二进制目标代码形式提供**免费内部评估试用版本**（非开源软件，不适用 GPL 等开源许可），其全部著作权及相关知识产权归**电子科技大学大型电磁工业软件教育部重点实验室**及天枢网格开发团队所有。下载、安装或使用本软件与 C++ SDK 即视为同意完整许可协议（详见 [《软件发布说明》第 8 章](天枢网格_2026_R1_Release_Note.pdf)）：

- **免费内部评估与 90 天试用期限**：仅限高校、科研机构、企业及个人用于内部技术评估、功能验证与学习测试；随包附带 ACIS 与图形渲染评估运行库的版本严格限定于 **90 天评估试用期**内运行，严禁通过改系统时钟、跨机转移或重置状态等方式规避期限（长期科研教学或工程使用请联系版权方获取正式许可，或在 SDK 中切换至自有合法授权 ACIS 环境）。
- **禁止商业闭源集成、逆向工程、二次分发与拆包**：未经版权方事先书面许可，严禁用于商业产品闭源集成、收费计算/云服务或商业再分发；严禁反编译、反汇编或逆向还原二进制库；严禁镜像托管、二次转发安装包，或剥离提取随包嵌入的 ACIS、HOOPS、VTK 等第三方运行库与预置运行配置文件用于天枢网格以外的任何用途。

### 2. 错误报告与商务合作联系

- **Issue 缺陷反馈**：https://github.com/TianShuMesh/TianShuMesh_2026_R1/issues （反馈时建议附带系统/VS 版本、最小复现模型与参数、日志 `TianShuMeshLog.txt` / `EmMpMeshLog.txt` 及报错阶段）
- **技术支持与商业授权邮箱**：`tianshumesh@gmail.com`

### 3. 致谢

感谢**成都波矢量科技有限公司**为天枢网格 `2026 R1` 提供的 ACIS 与 HOOPS 技术支持。

---

<a id="english"></a>

# TianShuMesh 2026 R1 (English Overview)

**Adaptive Unstructured Mesh Generation Software & C++ SDK for Electromagnetic and Multiphysics Finite Element Simulation**  
*Key Laboratory of Large-Scale Electromagnetic Industrial Software (Ministry of Education), University of Electronic Science and Technology of China (UESTC)*

[Release Notes (PDF)](TianShuMesh_2026_R1_Release_Note.pdf) · [Desktop Software Help (PDF)](TianShuMesh_2026_R1_Standalone%20Desktop%20Software_Help.pdf) · [C++ SDK Manual (PDF)](TianShuMesh_2026_R1_SDK_Help.pdf) · [SDK Integration Guide](TianShuMesh_2026_R1_SDK/README.md)

## 1. Product Overview

**TianShuMesh**, developed by the Key Laboratory of Large-Scale Electromagnetic Industrial Software (MOE) at UESTC, is an adaptive unstructured mesh generation package purpose-built for electromagnetic and multiphysics finite element simulation. Accepting CAD geometric models or closed surface meshes as input, TianShuMesh delivers a complete pre-processing pipeline spanning **dirty-CAD inspection and automated cleanup, non-manifold virtual geometry construction, SPD metric-tensor sizing fields, 1D/2D/3D progressive meshing, explicit zero-residual periodic face pairing, post-generation adaptive refinement, multi-criteria mesh quality optimization, and CAD-to-mesh physical attribute propagation**.

Built upon a unified high-performance computational meshing kernel (`Windows 10 / Windows 11 x64`, Initial Public Release `2026-12-05`), **TianShuMesh 2026 R1** ships simultaneously in two forms:

1. **TianShuMesh Standalone Desktop Software** ([`TianShuMesh_2026_R1_Standalone Desktop Software_x64_Setup.exe`](TianShuMesh_2026_R1_Standalone%20Desktop%20Software_x64_Setup.exe)): Turnkey interactive desktop environment unifying `.mproj` multi-design project management, live Chinese/English UI switching, parametric feature modeling, multi-format CAD/mesh import, automated CAD repair, electromagnetic material/boundary/excitation setup, 2D/3D adaptive & periodic meshing, mesh optimization, X/Y/Z clipping planes, 20+ 3D quality contour/chart diagnostics, and 9 built-in interactive tutorial projects.
2. **TianShuMesh C++ SDK** ([`TianShuMesh_2026_R1_SDK/`](TianShuMesh_2026_R1_SDK/)): Self-contained Windows x64 development kit (`Release` & `Debug` configurations) exposing 10 modular libraries (`EModel`, `EMesh`, `EModelRepair`, `EMeshAttribute`, `EEdgeMeshGenerate`, `ESurfMeshGenerate`, `ESurfMeshGeneratDA`, `EVolumMeshGenerate`, `EMeshAdaptiveRefine`, `EMeshOptimization` + `CommonSupport`), 22 public headers, 4 ready-to-run Visual Studio 2022 example projects (`Simple`, `Comprehensive`, `Periodic`, `AssemblyandSolveMesh`), and 5 electromagnetic CAD benchmark cases (`cases/1.sat`–`5.sat`).

## 2. Quick Start

### Standalone Desktop Software
- **Prerequisites**: Windows 10 / 11 x64 (Windows 11 x64 recommended), Microsoft VC++ v14 x64 Redistributable, and `.NET 10 Desktop Runtime x64`.
- **Workflow**: Run `TianShuMesh_2026_R1_Standalone Desktop Software_x64_Setup.exe` → Launch the app and create a **Mesh Generation** or **Mesh Optimization** project (ASCII alphanumeric directory paths recommended) or open a project from **Start → Case Library** → Import/build CAD geometry, run **Model Repair**, assign materials/boundaries/local refinements or periodic pairs → Click **Generate Mesh** → Inspect interior tetrahedra with **X/Y/Z Clipping Planes** and evaluate quality contours/histograms under **Post-processing**. See [`TianShuMesh_2026_R1_Standalone Desktop Software_Help.pdf`](TianShuMesh_2026_R1_Standalone%20Desktop%20Software_Help.pdf) for full details.

### C++ SDK (Visual Studio 2022)
- **Toolchain & ABI**: Visual Studio 2022 (`MSVC v143 x64`), Windows 10/11 SDK, `C++20`, `/MD`, `_ITERATOR_DEBUG_LEVEL=0` (**important**: enforce `/MD` + `_ITERATOR_DEBUG_LEVEL=0` + `MY_DEBUG` in `Debug | x64` as well; never use `/MDd` or `_DEBUG`), and define `WIN32_LEAN_AND_MEAN;NOMINMAX;SPA_NO_AUTO_LINK`.
- **Build & Run Bundled Examples**:
  ```powershell
  cd .\TianShuMesh_2026_R1_SDK\examples
  msbuild .\TianShuSdkExamples.sln /p:Configuration=Release /p:Platform=x64 /m
  $env:PATH = "..\bin\win-x64;$env:PATH"
  .\build\bin\win-x64\TianShuSdkSimple.exe
  ```
- **ACIS Runtime Modes**: When running with the bundled 90-day evaluation ACIS runtime, place a matching `<YourAppName>.ini` (copied from `bin/*/TianShuSdkExample.ini`) next to your executable and call `EModelInitializationACIS` / `EModelTerminationACIS` on the same thread; when integrating into an application with its own licensed ACIS environment, omit those session calls and the `.ini` file. See [`TianShuMesh_2026_R1_SDK/README.md`](TianShuMesh_2026_R1_SDK/README.md) and [`TianShuMesh_2026_R1_SDK_Help.pdf`](TianShuMesh_2026_R1_SDK_Help.pdf).

## 3. License Summary (EULA), Support & Acknowledgments

- **Free Evaluation License**: `TianShuMesh 2026 R1` is a proprietary binary evaluation release owned by the **Key Laboratory of Large-Scale Electromagnetic Industrial Software (MOE) at UESTC** and the TianShuMesh Development Team. Non-exclusive internal evaluation is granted strictly within the **90-day evaluation period** for bundled ACIS/HOOPS runtimes. Closed-source commercial integration, reverse engineering, secondary redistribution/mirroring, and unbundling of embedded third-party runtimes are strictly prohibited without prior written authorization. Full EULA terms are provided in Section 8 of [`TianShuMesh_2026_R1_Release_Note.pdf`](TianShuMesh_2026_R1_Release_Note.pdf).
- **Bug Reports & Commercial Inquiries**: [GitHub Issues](https://github.com/TianShuMesh/TianShuMesh_2026_R1/issues) · `tianshumesh@gmail.com`
- **Acknowledgments**: We gratefully thank **Chengdu Wavevector Technology Co., Ltd.** for providing ACIS and HOOPS technical support.

---

© 2026 电子科技大学 · 大型电磁工业软件教育部重点实验室 | University of Electronic Science and Technology of China (UESTC) · Key Lab of Large-Scale Electromagnetic Industrial Software, MOE
