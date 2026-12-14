# 天枢网格 C++ SDK（TianShuMesh C++ SDK）使用指南

天枢网格 C++ SDK（TianShuMesh C++ SDK）是面向电磁仿真的 C++ 几何与网格引擎动态库（Windows x64，Visual Studio 2022 / C++20 构建，Release 产物统一支持 **Windows 7 SP1 x64 ~ Windows 11 x64** 运行，提供 **Release** 与 **Debug** 双配置），覆盖几何模型构建、CAD 自动修复、一维/二维/三维网格生成、先验与后验自适应细化及多准则网格优化。

本指南中的 `<SDK_ROOT>` 指本文件所在目录 `TianShuMesh_2026_R1_SDK/`。除命令和示例源码中的相对路径外，下文的目录均以此为起点。`TianShuMesh 2026 R1` SDK 共 217 个文件，含 22 个公开头文件、Release 与 Debug 库、Win7 运行库、示例及工程算例。

四套示例均无需外部 ACIS 或 VTK 开发包。建议从 `Simple` 开始，再按需要阅读自动修复、周期配对和装配体求解示例。

> **系统平台与 Win7 部署速览**：
> - **开发与编译**：Windows 10 / Windows 11 x64 + Visual Studio 2022（MSVC v143 x64 / C++20）。
> - **Windows 10 / Windows 11 x64 运行**：使用 `bin/win-x64/`（Release）或 `bin/win-x64-debug/`（Debug）+ 系统标准 VC++ v14 x64 运行库，**无需也不要复制** `Win7_Offline_Runtime_x64/`。
> - **Windows 7 SP1 x64 运行（仅 Release）**：须将 `bin/win-x64/` 中的 **37 个运行库 DLL**、同名预置 `.ini`（评估模式）以及 [`Win7_Offline_Runtime_x64/`](Win7_Offline_Runtime_x64/README.md) 中的 **全部 52 个 DLL**（42 个 UCRT + 10 个 VC++ v143 CRT/OpenMP）一并复制到 Release `.exe` 同目录，详细清单与拷贝命令见[第 5 步](#win7-deploy)。
> - **独立桌面软件**：请按系统选装 [`Win10-11` 安装包](../README.md#desktop-cn) 或 [`Win7-SP1` 专用安装包](../README.md#desktop-cn)，**切勿**将 SDK `Win7_Offline_Runtime_x64/` 中的 52 个 DLL 复制到桌面软件安装目录。

---

## 1. 快速上手：跑通随包示例

[`examples/`](examples/) 提供四套独立的 C++ 源码工程。各工程默认读取 [`examples/models/`](examples/models/) 中的同名 SAT 模型。可用 ParaView 或天枢网格独立桌面软件打开 [`examples/meshes/`](examples/meshes/) 中的 VTU 参考网格。

| 示例源码 | 专属样例模型 | 默认参考网格（VTU） | 覆盖范围与适用场景 |
| --- | --- | --- | --- |
| [Simple.cpp](examples/Simple.cpp) | [Simple.sat](examples/models/Simple.sat) | [Simple.vtu](examples/meshes/Simple.vtu) | **极简入门**：指定 SAT 路径与全局均匀尺寸，4 步完成非流形拓扑 → 边/面/体网格剖分 → 导出 `Simple.vtu` |
| [Comprehensive.cpp](examples/Comprehensive.cpp) | [Comprehensive.sat](examples/models/Comprehensive.sat) | [Comprehensive.vtu](examples/meshes/Comprehensive.vtu) | **全流程综合**：针对双区阶梯同轴谐振腔，演示 SAT 路径自动修复（`EMRAutoRepairSatFile`）→ 非流形拓扑与属性附着 → `Advanced` 先验曲率/邻近自适应尺寸场与局部加密源（面/体/窄缝球体）→ 双曲面引擎切换（Delaunay / AFT）与面优化 → 边界保形体网格 → 多准则体质量优化，导出 `edge.vtu`、`surface.vtu`、`Comprehensive.vtu` |
| [Periodic.cpp](examples/Periodic.cpp) | [Periodic.sat](examples/models/Periodic.sat) | [Periodic.vtu](examples/meshes/Periodic.vtu) · [Periodic.periodic.json](examples/meshes/Periodic.periodic.json) | **复杂周期匹配**：针对四区非流形多层电磁周期单元胞（介质基板 + 空气域 + 偏心圆柱谐振柱 + 偏心方形贴片），演示 X/Y 双向 4 组耦合周期面自动发现、外部编号重映射（`EModelRemapPeriodicFaces`）与几何方案预解析（`EModelResolvePeriodicFaces`）、非法非均匀配置前置拒绝诊断、`Uniform` 边/面剖分（Delaunay / AFT 双引擎）与周期同步面优化、四区共形体剖分与周期保护体优化、内存逐节点/逐三角形残差校验及统一导出 `Periodic.vtu` + `Periodic.periodic.json` |
| [AssemblyandSolveMesh.cpp](examples/AssemblyandSolveMesh.cpp) | [AssemblyandSolveMesh.sat](examples/models/AssemblyandSolveMesh.sat) | [AssemblyandSolveMesh_Material.vtu](examples/meshes/AssemblyandSolveMesh_Material.vtu) · [AssemblyandSolveMesh_Boundary.vtu](examples/meshes/AssemblyandSolveMesh_Boundary.vtu) | **装配体属性传递与求解网格导出**：针对双体相交装配体，演示原始 ACIS 体/面索引（`EModelGetBodyByIndex` / `EModelGetFaceByIndex`）向非流形虚拟几何层的材料、端口、有限导体与默认 PEC/内部面优先级属性传递、`Advanced` 自适应体剖分与质量优化、面向求解器的体节点分类/四面体材料/四面体局部面边界及压缩表面三角形数组组装，并通过 `MeshVtkWriter` 导出 `AssemblyandSolveMesh_Material.vtu` 与 `AssemblyandSolveMesh_Boundary.vtu` |

### 在 Visual Studio 2022 中运行

1. 打开 [TianShuSdkExamples.sln](examples/TianShuSdkExamples.sln)，在顶部工具栏选择 **Release | x64**（或 **Debug | x64**）。
2. 右键 `Simple`、`Comprehensive`、`Periodic` 或 `AssemblyandSolveMesh` → **设为启动项目** → 按 **Ctrl+F5** 即可直接编译并运行（各自默认读取上表对应 `examples/models/<项目名>.sat` 模型）。
   - 如需测试 [`cases/`](cases/) 中的工程算例，在 `Simple.cpp` 顶部设置 `SatDir = "../cases"`、`SatName = "1.sat"`（可换为 `2.sat` 至 `5.sat`），按模型单位调整 `MeshSize` 后重新编译运行。其余三套工程分别依赖特定的多区、周期或装配拓扑。
3. 在 `examples/build/bin/win-x64/`（Debug 为 `examples/build/bin/win-x64-debug/`）查看生成的 EXE 和自动复制的同名预置 `.ini`。中间文件位于 `examples/build/obj/`。运行时以 `<SDK_ROOT>/examples/` 为工作目录，结果写入 `examples/output/<项目名>/`。重复运行会覆盖该项目的上次输出，保留 `examples/meshes/` 中的参考网格。

### 命令行构建与运行（VS2022 开发者 PowerShell）

在 Windows 10/11 x64 开发机上进入 `<SDK_ROOT>/examples/`。每种配置使用独立的开发者 PowerShell 会话，避免加载其他配置的 DLL。

```powershell
# 构建并运行 Release 示例
# Build and run the Release examples.
msbuild .\TianShuSdkExamples.sln /p:Configuration=Release /p:Platform=x64 /m
$env:PATH = "..\bin\win-x64;$env:PATH"
.\build\bin\win-x64\TianShuSdkSimple.exe
.\build\bin\win-x64\TianShuSdkComprehensive.exe
.\build\bin\win-x64\TianShuSdkPeriodic.exe
.\build\bin\win-x64\TianShuSdkAssemblyandSolveMesh.exe

# 构建并运行 Debug 示例
# Build and run the Debug examples.
msbuild .\TianShuSdkExamples.sln /p:Configuration=Debug /p:Platform=x64 /m
$env:PATH = "..\bin\win-x64-debug;$env:PATH"
.\build\bin\win-x64-debug\TianShuSdkSimple.exe
.\build\bin\win-x64-debug\TianShuSdkComprehensive.exe
.\build\bin\win-x64-debug\TianShuSdkPeriodic.exe
.\build\bin\win-x64-debug\TianShuSdkAssemblyandSolveMesh.exe
```

---

## 2. 典型调用流程（对照示例阅读）

SDK 多数模块对象采用 **`*New(&logger)` 创建、配套 `*Delete(ptr)` 释放** 的统一风格；`EModelRepair` 模块例外，采用无参 **`EMRCreateRepairer()` 创建、`EMRDestroyRepairer(ptr)` 释放**（详见下方场景 B）。

### 场景 A：极简 SAT 剖分流程（对应 [Simple.cpp](examples/Simple.cpp)）

```text
1. 创建模块对象        EModelNew / EMeshNew / EMeshAttributeNew / 边·面·体剖分器
2. 启动会话并读入 SAT  EModelInitializationACIS(&logger)
                     → EModelCreateNonManifoldModelFromEntityList(model, SatDir, SatName)
3. 均匀尺寸与递进剖分  EMeshAttributeCreatEndSamplePointForEGEdgeMap → EEdgeMeshGenerateGenerateEdgeMesh
                     → ESurfMeshGenerateGenerateSurfMesh → EVolumMeshGenerateGenerateVolumMesh
4. 导出与释放          EMeshExportMeshToVTKWithAttribute → 释放各模块 → EMeshAttributeCleanupParallel()
                     → EModelDelete(model) → EModelTerminationACIS(&logger)
```

### 场景 B：全流程自动修复、先验自适应剖分与质量优化（对应 [Comprehensive.cpp](examples/Comprehensive.cpp)）

```text
1. SAT 自动修复        EModelInitializationACIS(&logger) → EMRCreateRepairer → EMRAutoRepairSatFile(inputSat, outputSat)
2. 虚拟拓扑与属性      EModelCreateNonManifoldModelFromEntityList(model, OutDir, repairedName)
                     → EModelGetBBoxDiag / EModelGetEG*Map / EGEntitySetEntityIntAtrribut
3. 先验自适应尺寸场    MeshSizingMode::Advanced（曲率 + 邻近）
                     + EMeshAttributeSetFaceRefine / SetRegionRefine / SetVolumeRegionRefine(Sphere)
4. 边/面/体递进剖分    EEdgeMeshGenerate → ESurfMeshGenerate（或 ESurfMeshGeneratDA）+ 面优化 → EVolumMeshGenerate
5. 体质量优化与导出    EMeshOptimizationRunVolumeOptiWithQualitySummary → EMeshExportMeshToVTKWithAttribute
6. 按序释放资源        逆序释放各模块与修复器 → EMeshAttributeCleanupParallel() → EModelDelete(model) → EModelTerminationACIS(&logger)
```

### 场景 C：复杂多层周期匹配网格生成（对应 [Periodic.cpp](examples/Periodic.cpp)）

```text
1. 读入多区非流形模型  EModelInitializationACIS(&logger) → EModelCreateNonManifoldModelFromEntityList
                     → EModelGetEGFaceMap / EGEntityGetEGFaceBoxPoints 自动识别多层周期面
2. 外部编号重映射与预检 EModelRemapPeriodicFaces → EModelResolvePeriodicFaces（验证多对耦合约束图）
3. 空网格登记周期约束  EMeshPreparePeriodicMatches(mesh, model, genOpt)（强制全局 Uniform 尺寸模式）
                     → EMeshAttributeCreatEndSamplePointForEGEdgeMap → EEdgeMeshGenerateGenerateEdgeMesh
4. 周期面剖分与同步优化 ESurfMeshGenerate（或 ESurfMeshGeneratDA）自动复制主面到从面
                     → EMeshOptimizationRunSurfaceOpti（体剖分前执行同步 2-2 换边 + 光顺）
5. 边界保形体剖分与优化 EVolumMeshGenerateGenerateVolumMesh → EMeshOptimizationRunVolumeOptiWithQualitySummary
6. 终检、导出与释放    EMeshValidatePeriodicMatches(mesh, model, true) → EMeshGetPeriodicMeshMaps
                     → EMeshExportMesh(mesh, out, requestId) → 释放各模块 → EModelDelete(model) → EModelTerminationACIS(&logger)
```

### 场景 D：装配体属性传递与求解网格导出（对应 [AssemblyandSolveMesh.cpp](examples/AssemblyandSolveMesh.cpp)）

```text
1. 读入相交装配体      EModelInitializationACIS(&logger) → EModelCreateNonManifoldModelFromEntityList
2. 原始索引属性传递    EModelGetFaceByIndex / EModelGetBodyByIndex → EModelGetEGFaceFromAcisFace / GetEGRegionFromAcisBody
                     → 按优先级写入 boundaryIndex（端口/有限导体/默认 PEC/内部面）与 MaterialIndex
3. 自适应剖分与优化    MeshSizingMode::Advanced → 边/面/体剖分与面/体质量优化 → EMeshBuildAllMeshEntities
4. 求解数组提取与导出  检查相邻体的两个槽位，分别按对顶点确定局部面编号，压缩表面三角形索引
                     → 用 MeshVtkWriter::WriteMeshMaterial / writeTriUg 将材料和边界网格写入同目录的两个 .tmp.vtu 文件
                     → 用 CheckVtu 分别解析两个文件的 XML，核对网格类型、节点数和单元数
                     → 两项校验都通过后，备份并替换正式文件，替换失败时回滚
5. 按序释放资源        释放求解数组与各模块 → EMeshAttributeCleanupParallel() → EModelDelete(model) → EModelTerminationACIS(&logger)
```

> **可选扩展**：如需在已有面/体网格上对接求解器误差估计开展**生成后自适应细化**，可进一步引入 [EMeshAdaptiveRefine.h](include/ComLib/EMeshAdaptiveRefine.h)（`EMeshAdaptiveRefineImportEMesh` → `SetParameters` → `RunSurface` / `RunBodyRedGreen` / `RunBodyDelaunay`）。

---

## 3. 目录结构与模块速查

### 目录布局

```text
<SDK_ROOT>/
├── include/
│   ├── ComLib/          # 10 个核心模块公开头（网格实体与属性以不透明句柄暴露，内部类成员通过 TISINTERNAL 隔离）
│   └── Common/          # 公共配置、日志、数学类型、周期配对与 VTK 写出头（ComConstants.h 等）
├── lib/
│   ├── win-x64/         # Release 导入库（10 模块 + CommonSupport 动态库导入库 + 7 个 VTK 9.5 库）
│   └── win-x64-debug/   # Debug 导入库（模块与支持库均带 d 后缀 + 7 个 VTK 9.5 库）
├── bin/
│   ├── win-x64/                  # 38 个 Release 运行文件（10 模块 + CommonSupport.dll + 配套几何/可视化库 + 23 个 VTK 9.5 DLL + 预置 INI 模板）
│   └── win-x64-debug/            # 38 个 Debug 运行文件（模块与支持库带 d 后缀 + Debug 版配套运行库 + 23 个 VTK 9.5 DLL + 预置 INI 模板）
├── Win7_Offline_Runtime_x64/     # Windows 7 SP1 x64 运行库（52 个官方 App-Local UCRT + VC++ v143 CRT/OpenMP DLL + 中英文说明，在 Win7 上运行 Release 程序时复制到 EXE 同目录，Win10/11 无需复制）
├── cases/                        # 5 个 SAT 工程算例和 5 张同名 PNG 预览图
└── examples/
    ├── TianShuSdkExamples.sln          # VS2022 示例解决方案
    ├── Simple.cpp / .vcxproj           # 极简入门示例
    ├── Comprehensive.cpp / .vcxproj    # 全流程综合示例
    ├── Periodic.cpp / .vcxproj                 # 复杂多层周期匹配示例
    ├── AssemblyandSolveMesh.cpp / .vcxproj     # 装配体属性传递与求解网格导出示例
    ├── models/                                 # 四个示例一对一专属同名 SAT 模型（Simple / Comprehensive / Periodic / AssemblyandSolveMesh）
    └── meshes/                                 # 四个示例默认生成的同名 VTU 参考网格与周期侧车 JSON
```

### 10 个核心模块速查表

> Debug 配置下，下表核心模块与 `CommonSupport.lib` 的库名和 DLL 名均带 **`d`** 后缀（如 `EMeshd.lib` / `EMeshd.dll`）。

| 分类 | 模块名 | 公开头文件 | 职责 | 常用入口 |
| --- | --- | --- | --- | --- |
| 基础 | `EModel` | [EModel.h](include/ComLib/EModel.h) | ACIS 会话管理、SAT 读取、非流形拓扑构建与实体双向映射 | `EModelInitializationACIS`、`EModelTerminationACIS`、`EModelCreateNonManifoldModelFromEntityList`、`EModelGetAcisFaceFromEGFace` |
| 基础 | `EMesh` | [EMesh.h](include/ComLib/EMesh.h) | 网格容器、顶点/边/面/体实体只读查询与 VTU 导入导出 | `EMeshNew`、`EMeshGetRawVertexAt`、`EMeshGetRawFaceAt`、`EMeshExportMeshToVTKWithAttribute` |
| 修复 | `EModelRepair` | [EModelRepair.h](include/ComLib/EModelRepair.h) | CAD 几何与拓扑自动检测、SAT 路径/实体自动修复 | `EMRCreateRepairer`、`EMRAutoRepairSatFile`、`EMRAutoRepairModel` |
| 尺寸 | `EMeshAttribute` | [EMeshAttribute.h](include/ComLib/EMeshAttribute.h) | 先验自适应尺寸场、局部尺寸源、边采样与并行队列管理 | `EMeshAttributeSetFaceRefine`、`EMeshAttributeSetVolumeRegionRefine`、`EMeshAttributeCleanupParallel` |
| 网格 | `EEdgeMeshGenerate` | [EEdgeMeshGenerate.h](include/ComLib/EEdgeMeshGenerate.h) | 一维边网格离散 | `EEdgeMeshGenerateGenerateEdgeMesh` |
| 网格 | `ESurfMeshGenerate` | [ESurfMeshGenerate.h](include/ComLib/ESurfMeshGenerate.h) | 约束 Delaunay 二维三角曲面网格生成 | `ESurfMeshGenerateSetParameters`、`ESurfMeshGenerateGenerateSurfMesh` |
| 网格 | `ESurfMeshGeneratDA` | [ESurfMeshGeneratDA.h](include/ComLib/ESurfMeshGeneratDA.h) | 前沿推进（AFT / DA）二维曲面网格生成 | `ESurfMeshGenerateGenerateSurfMeshDA` |
| 网格 | `EVolumMeshGenerate` | [EVolumMeshGenerate.h](include/ComLib/EVolumMeshGenerate.h) | 三维边界保形四面体网格生成 | `EVolumMeshGenerateSetOptiParameters`、`EVolumMeshGenerateGenerateVolumMesh` |
| 细化 | `EMeshAdaptiveRefine` | [EMeshAdaptiveRefine.h](include/ComLib/EMeshAdaptiveRefine.h) | 面/体网格后验自适应加密（Delaunay / 红绿细化） | `EMeshAdaptiveRefineImportEMesh`、`EMeshAdaptiveRefineRunBodyRedGreen` |
| 优化 | `EMeshOptimization` | [EMeshOptimization.h](include/ComLib/EMeshOptimization.h) | 曲面/体网格质量光顺优化与质量统计 | `EMeshOptimizationRunSurfaceOpti`、`EMeshOptimizationRunVolumeOptiWithQualitySummary` |

配套支持库：`CommonSupport.dll` / `CommonSupport.lib`（Debug 为 `CommonSupportd.dll` / `CommonSupportd.lib`）为动态库，内置封装 VTK 9.5 依赖并提供 `ComPoint`、`ComTensor`、`ComVtr`、`ComLogger`、`ComVtkWriter` / `MeshVtkWriter` 等公共类的实现。**所有消费工程均需链接 `CommonSupport.lib`（Debug 为 `CommonSupportd.lib`），并在运行时加载随包 `CommonSupport.dll`（Debug 为 `CommonSupportd.dll`）**；调用 `ComVtkWriter` / `MeshVtkWriter` **无需额外手动链接 7 个 VTK 9.5 导入库**，且兼容任意 VS2022 小版本工具集（如 17.8 / 14.38 及以上）。

---

## 4. 接入你自己的 VS2022 工程

将 SDK 集成到自有 C++ 项目时，按以下 6 步配置即可（可直接对照 [Simple.vcxproj](examples/Simple.vcxproj)、[Comprehensive.vcxproj](examples/Comprehensive.vcxproj)、[Periodic.vcxproj](examples/Periodic.vcxproj) 与 [AssemblyandSolveMesh.vcxproj](examples/AssemblyandSolveMesh.vcxproj)）：

### 第 1 步：配置包含目录

- 同时添加 `<SDK_ROOT>/include/ComLib` 与 `<SDK_ROOT>/include/Common`。
- **直接调用 VTK C++ API 时追加**：本机 VTK `9.5.0` 开发头目录（链接与运行可直接使用随包 VTK 库）。

### 第 2 步：对齐编译器与 ABI（关键）

公开接口传递 C++ 类与 STL 容器，消费工程必须严格匹配以下工具链与 ABI：

| 配置项 | Release \| x64 | Debug \| x64 |
| --- | --- | --- |
| 工具集 / 语言标准 | VS2022 MSVC v143 / C++20 | VS2022 MSVC v143 / C++20 |
| 运行时库与迭代器 | `/MD`、`_ITERATOR_DEBUG_LEVEL=0` | **`/MD`、`_ITERATOR_DEBUG_LEVEL=0`（不要用 `/MDd` 或定义 `_DEBUG`）** |
| 预处理器定义 | `NDEBUG;_ITERATOR_DEBUG_LEVEL=0;WIN32_LEAN_AND_MEAN;NOMINMAX;SPA_NO_AUTO_LINK` | `MY_DEBUG;_ITERATOR_DEBUG_LEVEL=0;WIN32_LEAN_AND_MEAN;NOMINMAX;SPA_NO_AUTO_LINK` |
| 编译选项 | 建议 `/utf-8` | `/Od`（关闭优化），建议 `/utf-8` |
| SDK 库 / DLL 目录 | `<SDK_ROOT>/lib/win-x64` / `<SDK_ROOT>/bin/win-x64` | `<SDK_ROOT>/lib/win-x64-debug` / `<SDK_ROOT>/bin/win-x64-debug` |

> **禁止定义内部宏**：`*_EXPORTS`、`COMMONSUPPORT_EXPORTS`、`COMMONSUPPORT_STATIC` 与 `TISINTERNAL` 仅供引擎源码自身编译使用，消费端切勿定义。

### 第 3 步：配置链接库

- **常规接入（按需链接模块 `.lib` + `CommonSupport.lib`）**：
  - 极简剖分（对应 `Simple.vcxproj`）：`EModel.lib;EMesh.lib;EMeshAttribute.lib;EEdgeMeshGenerate.lib;ESurfMeshGenerate.lib;EVolumMeshGenerate.lib;CommonSupport.lib`
  - 周期匹配 / 装配体求解网格（对应 `Periodic.vcxproj` / `AssemblyandSolveMesh.vcxproj`）：在极简剖分基础上追加 `ESurfMeshGeneratDA.lib;EMeshOptimization.lib`
  - 全流程综合（对应 `Comprehensive.vcxproj`）：再按需追加 `EModelRepair.lib`（如需后验细化另加 `EMeshAdaptiveRefine.lib`；Debug 下所有天枢自有库均带 `d` 后缀）。
  - **调用 `ComVtkWriter` / `MeshVtkWriter`（[ComVtkWriter.h](include/Common/ComVtkWriter.h)）**：VTK 9.5 依赖已封装在 `CommonSupport.dll`（Debug 为 `CommonSupportd.dll`）内部，**只需链接 `CommonSupport.lib`（Debug 为 `CommonSupportd.lib`）即可，不再需要手动追加 7 个 VTK 9.5 导入库**。新接入工程导出网格仍建议优先调用 `EMesh.dll` 封装的 `EMeshExportMesh` 或 `EMeshExportMeshToVTKWithAttribute`（支持多格式路由、双精度坐标及周期配对侧车导出）；`MeshVtkWriter` 作为兼容旧调用方的简化 `void` 写入器保留（内部同样自动创建缺失父目录，但无返回状态码，调用后需核实输出文件；`ComVtkWriter::WriteTetFile` 在输入或写出失败时抛出异常并以临时文件完成后替换目标）。
- **直接调用 VTK C++ 接口（按需）**：
  - 仅当工程自身源码直接 `#include <vtk*.h>` 并调用 VTK C++ API 时，才需要从随包的 7 个 VTK 9.5 导入库中选择所需的库。Release 位于 `lib/win-x64/`，Debug 位于 `lib/win-x64-debug/`，文件名相同，无 `d` 后缀。
    ```text
    vtkCommonCore-9.5.lib;vtkCommonDataModel-9.5.lib;vtkCommonExecutionModel-9.5.lib;vtkIOCore-9.5.lib;vtkIOLegacy-9.5.lib;vtkIOXML-9.5.lib;vtksys-9.5.lib
    ```

### 第 4 步：准备运行时 DLL 与预置运行配置 INI

1. 将 `<SDK_ROOT>/bin/win-x64/`（Debug 为 `<SDK_ROOT>/bin/win-x64-debug/`）加入调试或运行时的 `PATH`，或将所需 DLL 复制到 EXE 同目录。
2. **ACIS 会话与预置运行配置 INI**：
   - **使用随包 ACIS 库（90 天评估期）** 时，从对应配置的 `bin/*/TianShuSdkExample.ini` 复制预置配置文件到 **EXE 同目录**，并改为与 EXE 同名（如 `MyApp.exe` 对应 `MyApp.ini`）。在同一线程调用 `EModelInitializationACIS(&logger)` 启动会话。配套运行组件由 `EModel.dll` 按需动态加载，消费工程无需额外静态链接对应的 `.lib`。
   - **使用调用方自有 ACIS 库与授权**：跳过 `EModelInitializationACIS` / `EModelTerminationACIS`，完成自有 ACIS 初始化后直接调用 `EModelNew` / `EModelReleaseMemory` / `EModelDelete`，且无需部署随包预置运行配置 `.ini`。

<a id="win7-deploy"></a>

### 第 5 步：分平台部署（Windows 10/11 与 Windows 7 SP1 x64 拷贝清单）

| 目标系统 | 支持配置 | 需复制到 Release `.exe` 同目录的文件 | 实测状态与说明 |
| --- | --- | --- | --- |
| **Windows 11 x64** / **Windows 10 (1607+) x64** | Release / Debug（Debug 仅开发机） | 1. `bin/win-x64/` 下的 37 个运行库 DLL（或加入 `PATH`）<br>2. 评估模式下复制 `TianShuSdkExample.ini` 并改名为 `<程序名>.ini` | **Windows 11 x64 已实测全通**，Windows 10 待单独实机复验。系统自带 UCRT，配标准 VC++ v14 x64 运行库即可，**不要复制** `Win7_Offline_Runtime_x64/`。 |
| **Windows 7 SP1 x64** | **仅 Release** | 1. `bin/win-x64/` 下的 **37 个运行库 DLL**<br>2. 评估模式下复制 `bin/win-x64/TianShuSdkExample.ini` 并改名为 `<程序名>.ini`<br>3. `Win7_Offline_Runtime_x64/` 下的 **全部 52 个 DLL** | **Windows 7 Professional SP1 x64 Build 7601 已实测全通**（含 4 套示例、5 组算例与 CP936 中文目录）。复制完成后直接运行即可。 |

#### Windows 7 SP1 x64 具体需要复制的文件明细

将以下 **3 组文件**全部复制到 Release `.exe` 同一目录即可直接运行：

1. **天枢引擎与 VTK/ACIS 运行库（37 个 DLL，来自 `bin/win-x64/`）**：
   - 10 个核心模块 DLL：`EModel.dll`、`EMesh.dll`、`EModelRepair.dll`、`EMeshAttribute.dll`、`EEdgeMeshGenerate.dll`、`ESurfMeshGenerate.dll`、`ESurfMeshGeneratDA.dll`、`EVolumMeshGenerate.dll`、`EMeshAdaptiveRefine.dll`、`EMeshOptimization.dll`；
   - 公共支持与配套库（4 个）：`CommonSupport.dll`、`CommercialAuthorization.dll`、`SPAAcisDs.dll`、`hoops.dll`；
   - VTK 9.5 运行库（23 个）：`bin/win-x64/` 下全部 `vtk*-9.5.dll`。
2. **同名预置运行配置文件（1 个，仅随包 90 天评估模式需要）**：
   - 将 `bin/win-x64/TianShuSdkExample.ini` 复制到 Release `.exe` 同目录，并改名为与可执行文件同名（例如 `MyApp.exe` 对应 `MyApp.ini`；4 套示例工程在构建时已自动复制同名 `.ini`）。若使用自有合法授权 ACIS 环境则无需此文件。
3. **Windows 7 App-Local 系统运行库（52 个 DLL，来自 [`Win7_Offline_Runtime_x64/`](Win7_Offline_Runtime_x64/README.md)）**：
   - **42 个 Universal CRT DLL**（`Windows 10 SDK 10.0.19041.0`）：`ucrtbase.dll`（文件版本 `10.0.19041.5609`）及全部 `api-ms-win-core-*.dll`、`api-ms-win-crt-*.dll`；
   - **10 个 VC++ v143 CRT & OpenMP DLL**（`VS2022 14.44.35112`，文件版本均为 `14.44.35211.0`）：`concrt140.dll`、`msvcp140.dll`、`msvcp140_1.dll`、`msvcp140_2.dll`、`msvcp140_atomic_wait.dll`、`msvcp140_codecvt_ids.dll`、`vcruntime140.dll`、`vcruntime140_1.dll`、`vcruntime140_threads.dll`、`vcomp140.dll`。

**PowerShell 打包示例**（随包评估模式）。在开发机的 `<SDK_ROOT>` 目录运行以下命令，将 89 个 DLL 和 `MyApp.ini` 放到 `MyApp.exe` 所在目录。请按实际程序名和路径调整。

```powershell
$dst = "D:\Deploy\MyApp"
$runtime = @(Get-ChildItem -LiteralPath .\bin\win-x64 -Filter *.dll -File -ErrorAction Stop)
$win7 = @(Get-ChildItem -LiteralPath .\Win7_Offline_Runtime_x64 -Filter *.dll -File -ErrorAction Stop)
if ($runtime.Count -ne 37 -or $win7.Count -ne 52) { throw "请检查 SDK 和 Win7 运行库是否完整。" }

New-Item -ItemType Directory -Path $dst -Force -ErrorAction Stop | Out-Null
($runtime + $win7) | Copy-Item -Destination $dst -Force -ErrorAction Stop
Copy-Item -LiteralPath .\bin\win-x64\TianShuSdkExample.ini -Destination (Join-Path $dst "MyApp.ini") -Force -ErrorAction Stop
```

### 第 6 步：注意资源释放、中文路径与桌面软件边界

- **释放顺序** 先释放网格、算法模块和修复器，再在启动 ACIS 的线程执行 `EMeshAttributeCleanupParallel()`、`EModelDelete(model)` 和 `EModelTerminationACIS(&logger)`。`EModelDelete(EModel *&)` 成功后将句柄置空，失败时保留原句柄，应检查并报告。复用模型时检查 `EModelReleaseMemory(model)` 的返回值。使用自有 ACIS 会话时，在关闭自有建模器之前销毁模型，跳过天枢的会话终止调用。
- **中文路径（CP936）** 四套示例在 C++20 下用 `std::u8string` 构造 Windows 宽路径，通过 `generic_u8string()` 将拼接结果转成 SDK 接收的 UTF-8 字符串，Windows 7 的 CP936 系统代码页无需修改。
- **独立桌面软件** 请按[系统选包指南](../README.md#desktop-cn)分别下载 **Windows 10/11 安装包**或 **Windows 7 SP1 专用安装包**。Windows 7 SP1 专用安装包已自带运行依赖，**切勿**将 SDK `Win7_Offline_Runtime_x64/` 中的 52 个 DLL 复制到桌面软件目录。

---

## SDK 技术参考

### 常用模块细节与升级注意事项

- **SAT 路径自动修复（`EModelRepair`）**：`EMRAutoRepairSatFile` 支持直接传入 UTF-8 输入/输出 SAT 路径完成自动清理，兼容 9 栏 24 项分栏配置（`ModelRepairOptions` 总控 + 8 个独立修复子栏）、`EMRSetRepairConfiguration` 与 `EMRRequest.configuration`，支持预设 `1/2/3`、自定义 `-1` 及显式分类接口三条互不干扰的消费路径。
- **几何与拓扑双向映射（`EModel`）**：通过 `EModelGetAcisFaceFromEGFace`、`EModelGetAcisBodyFromEGRegion`、`EModelGetEGFaceFromAcisFace`、`EModelGetEGRegionFromAcisBody` 以及索引查询 `EModelGetFaceByIndex` / `EModelGetBodyByIndex` 实现原始 CAD 实体与虚拟几何层的双向关联；通过 `EGVertexAsEntity`、`EGEdgeAsEntity`、`EGFaceAsEntity`、`EGRegionAsEntity` 将虚拟几何句柄转为 `EGEntity*` 以读写整数属性；几何重建或模型释放后须重新获取借用指针。
- **周期面配对（`ComPeriodic`）**：周期配对类型定义在 [ComPeriodic.h](include/Common/ComPeriodic.h) 与 [ComPeriodicPlan.h](include/Common/ComPeriodicPlan.h) 中，启用周期网格生成时要求使用全局 `Uniform` 尺寸模式且在空网格、边离散前调用 `EMeshPreparePeriodicMatches`；周期同步面优化须在体剖分前执行；如需输出包含文件编号对照表的 `<meshName>.periodic.json` 侧车文件，请使用统一导出入口 `EMeshExportMesh(mesh, out, requestId)` 并在 `out.vtkOptions_.meshEleOut_` 中同时包含 `Vertex`、`Face`、`Region`（详见 [Periodic.cpp](examples/Periodic.cpp)）。
- **网格实体与生命周期（`EMesh`）**：`EMEntity`、`EMVertex`、`EMEdge`、`EMFace`、`EMRegion` 在 [EMesh.h](include/ComLib/EMesh.h) 中以不透明句柄形式提供，外部请通过 `EMeshGetRawVertexAt` / `EMeshGetRawFaceAt`、`EM*AsEntity` 及 `EMEntityGet*` 系列公开接口访问实体数据；从 `EMesh` 获取的借用指针在拓扑修改后须重新获取。

### 常见问题排查

| 现象 | 常见原因与处理 |
| --- | --- |
| 启动报 `0xC0000135` / 找不到 DLL | 核对 EXE 旁的运行库或 `PATH`，Release 使用 `bin/win-x64/`，Debug 使用 `bin/win-x64-debug/`。 |
| Win7 启动报缺失 `api-ms-win-crt-*.dll` / `ucrtbase.dll` 或 `msvcp140*.dll` | 将 [`Win7_Offline_Runtime_x64/`](Win7_Offline_Runtime_x64/README.md) 中的全部 52 个 DLL 复制到你的 Release `.exe` 同目录即可（Windows 10 / 11 无需复制）。 |
| `EModelInitializationACIS` 返回 `-1` | 检查 EXE 同目录下的同名 `.ini`（从 `bin/*/TianShuSdkExample.ini` 复制改名）、配套运行 DLL 和评估有效期。 |
| 编译报 `min` / `max` 或 Windows 宏冲突 | [ComLogger.h](include/Common/ComLogger.h) 在 Windows 下包含 `<windows.h>`，请在工程预处理器定义中加入 `WIN32_LEAN_AND_MEAN;NOMINMAX`。 |
| Debug 链接报错（`_ITERATOR_DEBUG_LEVEL` 不匹配） | 误用了 `/MDd` 或定义了 `_DEBUG`；Debug 配置必须使用 `/MD` + `_ITERATOR_DEBUG_LEVEL=0` + `MY_DEBUG`。 |
| 找不到 `CommonSupport.dll` / `CommonSupportd.dll` 或链接报 `LNK2019` | 确认 `bin/win-x64/`（或 `bin/win-x64-debug/`）已在 `PATH` 中，或已将对应的支持库和 23 个 VTK 9.5 DLL 复制到 EXE 同目录。检查是否已链接对应的导入库，且未定义 `COMMONSUPPORT_STATIC`、`COMMONSUPPORT_EXPORTS` 或 `TISINTERNAL`。 |
