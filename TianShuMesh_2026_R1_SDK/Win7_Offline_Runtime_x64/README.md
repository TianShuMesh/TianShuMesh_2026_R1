# Windows 7 SP1 x64 运行库（C++ SDK Release）

在 **Windows 7 SP1 x64** 上运行基于天枢网格 C++ SDK 编译的 **Release x64 程序**时，需将本目录中的 52 个 DLL 一并复制到程序目录。Windows 10/11 请使用标准 VC++ v14 x64 运行库，无需复制这 52 个 DLL。Debug 库仅供开发机使用。

**天枢网格独立桌面软件**请使用专用安装包 [`TianShuMesh_2026_R1_Standalone_Win7-SP1_x64_Setup.exe`](../../TianShuMesh_2026_R1_Standalone_Win7-SP1_x64_Setup.exe)。该安装包已内置运行依赖，**切勿将 SDK 的 52 个 DLL 复制到桌面软件目录**。

## 部署使用随包评估运行库的程序

1. 将本目录中的 **52 个 DLL** 全部复制到 Release `.exe` 所在目录。
2. 将 SDK [`bin/win-x64/`](../bin/win-x64/) 中的 **37 个运行库 DLL** 也复制到该目录。
3. 将同一运行库目录中的 `TianShuSdkExample.ini` 复制到 EXE 旁，改成与 EXE 同名的预置 `.ini`，例如 `App.exe` 配 `App.ini`。随包示例工程在构建时已完成此步。

完成后直接运行即可。

## 运行库版本

- 42 个 App-Local UCRT DLL 来自 Windows 10 SDK `10.0.19041.0`，其中 `ucrtbase.dll` 的文件版本为 `10.0.19041.5609`。
- 10 个 VC++ v143 CRT 和 OpenMP DLL 来自 VC++ Redist `14.44.35112`，随包 10 个 DLL 的文件版本均为 `14.44.35211.0`。

---

## English Quick Guide (Windows 7 SP1 x64 Only)

To run **Release x64 applications built with the C++ SDK** on **Windows 7 SP1 x64**, copy the 52 DLLs in this folder next to your executable. On Windows 10/11, use the standard VC++ v14 x64 runtime and skip these 52 DLLs.

1. Copy all **52 DLLs** from this folder into the directory containing your Release `.exe`.
2. Copy the **37 runtime DLLs** from [`bin/win-x64/`](../bin/win-x64/) into the same directory.
3. For the bundled evaluation runtime, copy `TianShuSdkExample.ini` from that folder next to the executable. Rename the preset `.ini` to match the executable, for example `App.ini` for `App.exe`. The example projects do this at build time.

The pack contains 42 App-Local UCRT DLLs from Windows 10 SDK `10.0.19041.0` and 10 VC++ v143 CRT and OpenMP DLLs from VC++ Redist `14.44.35112`. All 10 VC++ files report version `14.44.35211.0`.

For **TianShuMesh Standalone Desktop Software** on Windows 7 SP1 x64, use [`TianShuMesh_2026_R1_Standalone_Win7-SP1_x64_Setup.exe`](../../TianShuMesh_2026_R1_Standalone_Win7-SP1_x64_Setup.exe). It includes its own dependencies. **Do not copy the SDK's 52 DLLs into the desktop installation directory.**
