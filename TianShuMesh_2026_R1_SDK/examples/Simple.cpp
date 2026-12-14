// 版权所有 (c) 2026 大型电磁工业软件教育部重点实验室，保留所有权利。
// Copyright (c) 2026 大型电磁工业软件教育部重点实验室. All rights reserved.

/**
 * @brief 极简入门示例：传入 SAT 路径，完成均匀尺寸边/面/体网格生成并导出 Simple.vtu。
 * Minimal quick-start example: pass a SAT file path to generate uniform edge/surface/volume meshes and export Simple.vtu.
 */

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include "ComLogger.h"
#include "EModel.h"
#include "EMesh.h"
#include "EMeshAttribute.h"
#include "EEdgeMeshGenerate.h"
#include "ESurfMeshGenerate.h"
#include "EVolumMeshGenerate.h"

// ======================== 用户可配置参数 ========================
// ======================== User-Configurable Settings ========================

// 输入 SAT 模型所在目录（UTF-8 编码，相对工作目录 SDK/examples）。
// Directory containing the input SAT model (UTF-8 encoded, relative to SDK/examples).
const std::string SatDir = "models";

// 输入 SAT 文件名（可带或不带 .sat 扩展名）。
// Input SAT file name (with or without the .sat extension).
const std::string SatName = "Simple.sat";

// 网格输出目录（相对工作目录 SDK/examples，重复运行将覆盖上次结果）。
// Mesh output directory (relative to SDK/examples; repeated runs overwrite previous outputs).
const std::string OutDir = "output/Simple";

// 全局目标网格尺寸（与模型坐标同单位）。
// Global target mesh edge length (in the same length unit as the model).
const double MeshSize = 0.3;

// 统一检查前置条件或返回值，失败时抛出异常并在 main() 末尾统一释放资源。
// Check a condition or return code, throwing on failure so main() releases all resources cleanly.
static void Check(bool ok, const char *msg)
{
    if (!ok) throw std::runtime_error(msg);
}

static std::filesystem::path PathFromUtf8(const std::string &text)
{
    return std::filesystem::path(std::u8string(text.begin(), text.end()));
}

static std::string PathToUtf8(const std::filesystem::path &path)
{
    const auto bytes = path.generic_u8string();
    return std::string(bytes.begin(), bytes.end());
}

int main()
{
    // 创建公共日志对象及各核心模块句柄（均遵循 *New 创建、*Delete 释放）。
    // Create the shared logger and core module handles (each created with *New and freed with *Delete).
    ComLogger           logger;
    EModel             *model = EModelNew(&logger);
    EMesh              *mesh  = EMeshNew(&logger);
    EMeshAttribute     *attr  = EMeshAttributeNew(&logger);
    EEdgeMeshGenerate  *edge  = EEdgeMeshGenerateNew(&logger);
    ESurfMeshGenerate  *surf  = ESurfMeshGenerateNew(&logger);
    EVolumMeshGenerate *vol   = EVolumMeshGenerateNew(&logger);
    bool acisInitialized = false;
    int result = 1;

    try
    {
        const auto outputDir = PathFromUtf8(OutDir);
        std::filesystem::create_directories(outputDir);
        Check(model && mesh && attr && edge && surf && vol, "Cannot create SDK objects.");

        // 1. 启动天枢 ACIS 会话，并从 SAT 路径构建非流形虚拟几何拓扑。
        // 1. Start the TianShu ACIS session and build non-manifold virtual topology directly from the SAT path.
        // 说明：编译项目时会自动在 EXE 同目录生成同名授权配置文件；若使用自有 ACIS 会话，跳过此步直接调用 EModelNew 即可。
        // Note: building copies the matching authorization INI alongside the EXE; skip this call when using your own ACIS session.
        Check(EModelInitializationACIS(&logger) == 0, "ACIS session initialization failed.");
        acisInitialized = true;
        Check(EModelCreateNonManifoldModelFromEntityList(model, SatDir, SatName) == 0, "Cannot load SAT model.");

        // 2. 配置全局均匀尺寸参数。
        // 2. Configure uniform global mesh sizing parameters.
        MeshSizingOptions sizing;
        // 选择均匀尺寸模式（Uniform：全局按统一目标边长剖分）。
        // Select Uniform sizing mode (mesh the entire model with a single target edge length).
        sizing.sizingMode_ = MeshSizingMode::Uniform;
        // 设置全局目标边长 h0。
        // Set the global target edge length h0.
        sizing.SetTargetMeshSize(MeshSize);
        // 示例默认采用单线程构建尺寸场（设为 1 可启用多线程并行）。
        // Use single-threaded sizing preparation by default (set to 1 to enable multithreading).
        sizing.enableParallel = 0;

        // 3. 构建边采样与尺寸场，并执行一维边网格离散。
        // 3. Build edge sample points and sizing data, then generate the 1D edge mesh.
        EMeshAttributeCreatEndSamplePointForEGEdgeMap(attr, &logger, model, sizing);
        EEdgeMeshGenerateGenerateEdgeMesh(edge, model, attr, mesh);
        Check(EMeshGetEdgeCount(mesh) > 0, "Edge meshing failed.");

        // 4. 传入尺寸配置，在已离散的边网格约束下生成二维三角形表面网格。
        // 4. Apply sizing options and generate the 2D triangular surface mesh constrained by edge meshes.
        ESurfMeshGenerateSetParameters(surf, sizing);
        ESurfMeshGenerateGenerateSurfMesh(surf, model, attr, mesh);
        Check(EMeshGetFaceCount(mesh) > 0, "Surface meshing failed.");

        // 5. 配置体剖分参数，以封闭表面网格为边界生成三维四面体体网格。
        // 5. Configure volume options and generate the 3D tetrahedral volume mesh from the closed surface.
        EVolumMeshGenerateSetOptiParameters(vol, VolumMeshGenerationOptions{});
        EVolumMeshGenerateGenerateVolumMesh(vol, model, attr, mesh);
        Check(EMeshGetRegionCount(mesh) > 0, "Volume meshing failed.");

        // 6. 配置 VTU 导出参数并写出最终体网格 Simple.vtu（可用 ParaView 打开查看）。
        // 6. Configure VTU export options and write the final Simple.vtu (viewable in ParaView).
        MeshIOOptions out;
        // 指定输出目录与不含扩展名的输出文件主名。
        // Specify output directory and base file name (without extension).
        out.meshPath_ = PathToUtf8(outputDir);
        out.meshName_ = "Simple";
        // xml_=true 输出现代 .vtu 格式；binary_=false 输出 ASCII 文本便于排查，大网格建议改为 true。
        // xml_=true writes modern .vtu; binary_=false writes ASCII for inspection (set true for large meshes).
        out.vtkOptions_.xml_    = true;
        out.vtkOptions_.binary_ = false;
        // 指定导出的网格实体类别：节点（Vertex）与四面体体单元（Region）。
        // Select mesh entity classes to export: vertices and tetrahedral volume regions.
        out.vtkOptions_.meshEleOut_ = {EMEntityClassType::Vertex, EMEntityClassType::Region};
        // 清空附加属性场列表，仅输出基础几何拓扑。
        // Clear optional attribute fields to export pure mesh geometry and connectivity.
        out.vtkOptions_.meshAttrOut_.clear();
        Check(EMeshExportMeshToVTKWithAttribute(mesh, out) == 0, "Cannot export Simple.vtu.");

        std::cout << "Tetrahedra: " << EMeshGetRegionCount(mesh)
                  << "\nOutput: " << PathToUtf8(outputDir / L"Simple.vtu") << '\n';
        result = 0;
    }
    catch (const std::exception &e) { std::cerr << "Error: " << e.what() << '\n'; }
    catch (...)                     { std::cerr << "Error: unknown SDK exception.\n"; }

    // 7. 逆序释放各剖分器与网格对象，先清理并行队列并释放 model，最后终止天枢 ACIS 会话。
    // 7. Release generators and mesh in reverse order, clean up the parallel queue, delete model, and terminate the TianShu ACIS session last.
    if (vol)   EVolumMeshGenerateDelete(vol);
    if (surf)  ESurfMeshGenerateDelete(surf);
    if (edge)  EEdgeMeshGenerateDelete(edge);
    if (attr)  EMeshAttributeDelete(attr);
    if (mesh)  EMeshDelete(mesh);
    try { EMeshAttributeCleanupParallel(); } catch (...) { result = 1; }
    if (model) EModelDelete(model);
    if (model != nullptr)
    {
        std::cerr << "EModelDelete failed to release the model.\n";
        result = 1;
    }
    if (acisInitialized && EModelTerminationACIS(&logger) != 0) result = 1;
    return result;
}
