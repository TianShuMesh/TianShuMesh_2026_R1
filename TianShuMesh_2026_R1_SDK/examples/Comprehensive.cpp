// 版权所有 (c) 2026 大型电磁工业软件教育部重点实验室，保留所有权利。
// Copyright (c) 2026 大型电磁工业软件教育部重点实验室. All rights reserved.

/**
 * @brief 全流程综合示例：针对阶梯同轴谐振腔模型，演示 SAT 路径自动修复、非流形虚拟拓扑与属性附着、先验高级自适应尺寸场与局部加密源、双曲面剖分引擎切换、边界保形体剖分及面/体多准则质量优化。
 * Full-pipeline comprehensive example on a stepped coaxial cavity resonator, demonstrating SAT path auto-repair, non-manifold virtual topology and attribute attachment, a priori advanced adaptive sizing with local refinement sources, dual surface engine switching, boundary-conforming volume meshing, and surface/volume quality optimization.
 */

#include <cmath>
#include <filesystem>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

#include "ComLogger.h"
#include "EModel.h"
#include "EModelRepair.h"
#include "EMesh.h"
#include "EMeshAttribute.h"
#include "EEdgeMeshGenerate.h"
#include "ESurfMeshGenerate.h"
#include "ESurfMeshGeneratDA.h"
#include "EVolumMeshGenerate.h"
#include "EMeshOptimization.h"

// ======================== 用户可配置参数 ========================
// ======================== User-Configurable Settings ========================

// 输入原始 SAT 文件路径（UTF-8 编码，相对工作目录 SDK/examples）。
// Input raw SAT file path (UTF-8 encoded, relative to SDK/examples).
const std::string InputSat = "models/Comprehensive.sat";

// 中间修复模型与分阶段网格输出目录（相对工作目录 SDK/examples，重复运行将覆盖上次结果）。
// Output directory for the repaired SAT and staged meshes (relative to SDK/examples; overwrites previous outputs).
const std::string OutDir = "output/Comprehensive";

// 全局基准尺寸系数：基准目标边长 h0 = 模型包围盒对角线长度 × BaseSizeFactor。
// Global base sizing factor: target base edge length h0 = bounding-box diagonal * BaseSizeFactor.
const double BaseSizeFactor = 0.10;

// 曲面剖分引擎开关：false 使用约束 Delaunay（ESurfMeshGenerate），true 使用前沿推进 AFT（ESurfMeshGeneratDA）。
// Surface engine toggle: false for constrained Delaunay (ESurfMeshGenerate), true for advancing front AFT (ESurfMeshGeneratDA).
const bool UseAdvancingFrontSurface = false;

// 统一检查前置条件或返回码，失败时抛异常以触发末尾的资源清理。
// Check a precondition or status code, throwing on failure so cleanup runs at the end of main().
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

// 查找距离阶梯同轴谐振柱顶部耦合端面（z ≈ 1.65，圆心在原点附近）最近的虚拟几何面 ID。
// Locate the virtual face ID closest to the coaxial post top face (z ~= 1.65, centered near the origin).
static int SelectRefinementFace(const std::map<int, EGFace *> &faceMap)
{
    int selectedId = faceMap.begin()->first;
    for (const auto &[faceId, facePtr] : faceMap)
    {
        ComPoint minPt, maxPt;
        EGEntityGetEGFaceBoxPoints(facePtr, minPt, maxPt);
        const double zSpan = std::abs(maxPt.Getz() - minPt.Getz());
        const double cx    = 0.5 * (minPt.Getx() + maxPt.Getx());
        const double cy    = 0.5 * (minPt.Gety() + maxPt.Gety());
        const double cz    = 0.5 * (minPt.Getz() + maxPt.Getz());
        if (zSpan < 1.0e-4 && std::abs(cz - 1.65) < 1.0e-3 && std::hypot(cx, cy) < 0.1)
        {
            selectedId = faceId;
            break;
        }
    }
    return selectedId;
}

// 导出指定实体类别（边/面/体）的 VTU 网格文件，可附带体几何分类与单元质量场。
// Export a VTU mesh file for the requested entity class (edge, face, or volume region), optionally with CAD region IDs and element quality.
static void ExportVtu(EMesh *mesh, const char *name, EMEntityClassType type, bool withRegionAttributes)
{
    MeshIOOptions out;
    // 指定输出路径与文件主名（自动追加 .vtu 后缀）。
    // Set output directory and base file name (.vtu extension is added automatically).
    out.meshPath_ = OutDir;
    out.meshName_ = name;
    // 采用 XML VTU 格式；binary_=false 输出可读 ASCII，大规模网格建议设为 true 以缩小文件体积。
    // Write XML VTU format; binary_=false outputs readable ASCII (use true for large meshes).
    out.vtkOptions_.xml_    = true;
    out.vtkOptions_.binary_ = false;
    // 输出节点及当前指定维度的网格单元（Edge / Face / Region）。
    // Export vertices together with the requested mesh entity class (Edge, Face, or Region).
    out.vtkOptions_.meshEleOut_ = {EMEntityClassType::Vertex, type};
    if (withRegionAttributes)
    {
        // 附加四面体质量（tetQuality）与所属几何体编号（regionEntityID），便于在 ParaView 中按介质区和质量着色。
        // Attach tetrahedron quality (tetQuality) and owning CAD region ID (regionEntityID) for ParaView visualization.
        out.vtkOptions_.meshAttrOut_ = {
            {RegionAttrNames[0], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Region},
            {RegionAttrNames[5], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Region}};
    }
    else
    {
        out.vtkOptions_.meshAttrOut_.clear();
    }
    Check(EMeshExportMeshToVTKWithAttribute(mesh, out) == 0, "VTU export failed.");
}

int main()
{
    // 创建公共日志与全流程核心模块实例（每个模块均由 *New 创建并在结束时由 *Delete 释放）。
    // Create the shared logger and pipeline module instances (each created by *New and freed by *Delete).
    ComLogger               logger;
    EModel                 *model    = EModelNew(&logger);
    EMesh                  *mesh     = EMeshNew(&logger);
    EMeshAttribute         *attr     = EMeshAttributeNew(&logger);
    EEdgeMeshGenerate      *edge     = EEdgeMeshGenerateNew(&logger);
    ESurfMeshGenerate      *surf     = ESurfMeshGenerateNew(&logger);
    ESurfMeshGeneratDA     *surfDA   = ESurfMeshGeneratDANew(&logger);
    EVolumMeshGenerate     *vol      = EVolumMeshGenerateNew(&logger);
    EMeshOptimization      *opti     = EMeshOptimizationNew(&logger);
    EMRPublic::EMRRepairer *repairer = nullptr;
    bool acisInitialized = false;
    int result = 1;

    try
    {
        const auto outputDir = PathFromUtf8(OutDir);
        std::filesystem::create_directories(outputDir);
        Check(model && mesh && attr && edge && surf && surfDA && vol && opti, "Cannot create SDK objects.");

        // 1. 启动天枢 ACIS 会话，并调用 EModelRepair 按路径对原始 SAT 执行自动几何清理。
        // 1. Start the TianShu ACIS session and run path-based automatic geometry repair via EModelRepair.
        Check(EModelInitializationACIS(&logger) == 0, "ACIS session initialization failed.");
        acisInitialized = true;
        repairer = EMRPublic::EMRCreateRepairer();
        Check(repairer != nullptr, "Cannot create model repairer.");

        // 指定修复后 SAT 的输出文件名与完整路径（不得覆盖原始输入文件）。
        // Set the output file name and full path for the repaired SAT (must not overwrite the input file).
        const std::string repairedName = "repaired.sat";
        const std::string repairedPath = PathToUtf8(outputDir / PathFromUtf8(repairedName));

        // 选择自动修复预设模式：1=稳定（轻度缺陷），2=增强（中等缺陷），3=激进（默认），-1=自定义。
        // Select automatic repair preset: 1=stable, 2=enhanced, 3=aggressive (default), -1=custom.
        EMRPublic::EMRAutomaticOptions repairOpt;
        repairOpt.mode = 1;

        // 执行路径直通自动修复，返回修复状态与清理前后点/边/面/壳/体统计。
        // Run direct SAT-to-SAT automatic repair, returning status and entity counts before/after repair.
        const auto repair = EMRPublic::EMRAutoRepairSatFile(*repairer, InputSat, repairOpt, repairedPath);
        Check(repair.delivered &&
                  (repair.status == EMRPublic::EMRStatus::EMRCompleted ||
                   repair.status == EMRPublic::EMRStatus::EMRPartial),
              "SAT auto-repair failed.");
        std::cout << "1. Repair: "
                  << (repair.status == EMRPublic::EMRStatus::EMRPartial ? "Partial" : "Completed")
                  << " (faces " << repair.before.faces << " -> " << repair.after.faces << ")\n";

        // 2. 读入修复后的 SAT 构建非流形虚拟几何层，查询几何尺度并演示物理属性附着。
        // 2. Load the repaired SAT to build non-manifold virtual topology, query scale, and attach attributes.
        Check(EModelCreateNonManifoldModelFromEntityList(model, OutDir, repairedName) == 0,
              "Cannot build non-manifold model.");

        // 获取模型包围盒对角线长度，并据此换算全局基准尺寸 h0。
        // Query the model bounding-box diagonal and derive the global base size h0.
        const double diag = EModelGetBBoxDiag(model);
        const double h0   = diag * BaseSizeFactor;

        // 提取虚拟几何面表与体表，供后续属性标记与局部加密指定目标编号。
        // Retrieve virtual face and region maps for attribute tagging and local refinement targeting.
        std::map<int, EGFace *>   faceMap;
        std::map<int, EGRegion *> regionMap;
        EModelGetEGFaceMap(model, faceMap);
        EModelGetEGRegionMap(model, regionMap);
        Check(!faceMap.empty() && regionMap.size() >= 2, "Unexpected virtual topology for stepped cavity resonator.");

        // 选取同轴谐振柱顶面与加载介质圆柱体作为局部加密与物理属性标记目标。
        // Select the coaxial post cap face and dielectric loading region as attribute and local refinement targets.
        const int targetFaceId   = SelectRefinementFace(faceMap);
        const int targetRegionId = regionMap.rbegin()->first;
        Check(EGEntitySetEntityIntAtrribut(EGFaceAsEntity(faceMap.at(targetFaceId)), "PortID", 1) == 0,
              "Cannot set PortID on the selected face.");
        int materialCode = 10;
        for (const auto &[regionId, regionPtr] : regionMap)
        {
            (void)regionId;
            Check(EGEntitySetEntityIntAtrribut(EGRegionAsEntity(regionPtr), "MaterialID", materialCode) == 0,
                  "Cannot set MaterialID on the region.");
            materialCode += 10;
        }
        std::cout << "2. Topology: " << regionMap.size() << " region(s), " << faceMap.size()
                  << " face(s), bbox diagonal = " << diag << ", h0 = " << h0 << '\n';

        // 3. 配置先验高级自适应尺寸场（Advanced）并叠加几何面、几何体与空间区域局部加密源。
        // 3. Configure the a priori Advanced adaptive sizing field with face, region, and spatial refinement sources.
        MeshSizingOptions sizing;
        // 切换至高级自适应模式（Advanced），基于背景度量场连续查询局部目标边长。
        // Switch to Advanced mode to query local target edge lengths from a background metric sizing field.
        sizing.sizingMode_ = MeshSizingMode::Advanced;
        // 设置全局尺寸上限 h0，所有自适应与局部源最终受此上限及最小比例约束。
        // Set the global upper size bound h0; adaptive and local sources are clamped within [h_min, h0].
        sizing.SetTargetMeshSize(h0);
        // 最小自适应尺寸下限比例：h_min = minMeshSizeRatio_ * h0，防止极小特征导致单元数失控。
        // Minimum adaptive size ratio (h_min = minMeshSizeRatio_ * h0) to prevent excessive over-refinement.
        sizing.minMeshSizeRatio_ = 0.14;
        // 相邻单元尺寸最大渐变增长率（典型值 1.2 ~ 1.5），用于对数域光滑过渡。
        // Maximum size gradation growth rate (typically 1.2-1.5) for smooth metric field regularization.
        sizing.sizeGrowthRate_ = 1.35;
        // 分别开启面网格与体网格阶段的自适应尺寸场查询。
        // Enable adaptive sizing field queries for both surface meshing and volume meshing stages.
        sizing.enableAdaptiveFaceMesh = 1;
        sizing.enableAdaptiveVolMesh  = 1;
        // 分别开启曲率自适应（按曲面转角加密）与几何邻近自适应（窄缝/薄壁自动加密）。
        // Enable curvature adaptation (refine curved surfaces) and proximity adaptation (refine narrow gaps).
        sizing.enableCurvatureAdaptation = 1;
        sizing.enableProximityAdaptation = 1;
        // 示例默认采用单线程构建背景尺寸场（设为 1 可开启并行构建）。
        // Use single-threaded background field construction by default (set to 1 for parallel build).
        sizing.enableParallel = 0;

        // 局部加密源 1：在同轴谐振柱顶部耦合端面施加面尺寸加密。
        // Local source 1: refine the coaxial resonator post cap face.
        EMeshAttributeSetFaceRefine(attr, targetFaceId, h0 * 0.45);

        // 局部加密源 2：在加载介质块区域内限制最大体单元尺寸。
        // Local source 2: cap maximum element size inside the dielectric loading region.
        EMeshAttributeSetRegionRefine(attr, targetRegionId, h0 * 0.65);

        // 局部加密源 3：在同轴柱顶与上盖板之间的强场窄缝区（z ≈ 1.82）布置空间球体加密源。
        // Local source 3: register a spatial spherical refinement zone in the coaxial coupling gap (z ~= 1.82).
        EMeshSizeRegion sphereSource;
        sphereSource.shape      = EMeshSizeRegion::Shape::Sphere;
        sphereSource.center[0]  = 0.0;
        sphereSource.center[1]  = 0.0;
        sphereSource.center[2]  = 1.82;
        // 设置球内加密区半径、球内目标尺寸以及外侧平滑过渡带宽度。
        // Set the inner refinement sphere radius, target size inside the sphere, and outer transition width.
        sphereSource.radius     = 0.55;
        sphereSource.size       = h0 * 0.35;
        sphereSource.transition = 0.50;
        EMeshAttributeSetVolumeRegionRefine(attr, sphereSource);

        // 基于上述尺寸配置与全部局部源构建背景尺寸场并完成几何边采样。
        // Build the background sizing field and sample all geometric edges using the registered sources.
        EMeshAttributeCreatEndSamplePointForEGEdgeMap(attr, &logger, model, sizing);

        // 4. 生成一维边网格并导出 edge.vtu。
        // 4. Generate the 1D edge mesh and export edge.vtu.
        EEdgeMeshGenerateGenerateEdgeMesh(edge, model, attr, mesh);
        Check(EMeshGetEdgeCount(mesh) > 0, "Edge meshing failed.");
        ExportVtu(mesh, "edge", EMEntityClassType::Edge, false);

        // 5. 生成二维自适应曲面网格（可在约束 Delaunay 与前沿推进 AFT 之间切换）并执行面质量优化。
        // 5. Generate the 2D adaptive surface mesh (switchable between Delaunay and AFT) and optimize surface quality.
        if (UseAdvancingFrontSurface)
        {
            // 前沿推进法（AFT）曲面剖分引擎。
            // Advancing-front (AFT) surface meshing engine.
            ESurfMeshGenerateGenerateSurfMeshDA(surfDA, model, attr, mesh, sizing);
        }
        else
        {
            // 约束 Delaunay 曲面剖分引擎。
            // Constrained Delaunay surface meshing engine.
            ESurfMeshGenerateSetParameters(surf, sizing);
            ESurfMeshGenerateGenerateSurfMesh(surf, model, attr, mesh);
        }
        Check(EMeshGetFaceCount(mesh) > 0, "Surface meshing failed.");

        // 在进入体剖分前执行曲面网格光顺优化，提升表面三角形质量。
        // Smooth and optimize the surface mesh before volume generation to improve boundary triangle quality.
        EMeshOptimizationRunSurfaceOpti(opti, model, mesh, SurfaceMeshOptimizationOptions{});
        ExportVtu(mesh, "surface", EMEntityClassType::Face, false);
        std::cout << "3. Surface: " << EMeshGetFaceCount(mesh) << " triangles\n";

        // 6. 生成三维边界保形自适应四面体网格。
        // 6. Generate the 3D boundary-conforming adaptive tetrahedral volume mesh.
        VolumMeshGenerationOptions volOpt;
        // 开启壳变换辅助非凸边界恢复（默认 true），提升复杂几何边界保形稳健性。
        // Enable shell transformations for boundary recovery (default true) on complex non-convex geometry.
        volOpt.useShellTrans_ = true;
        EVolumMeshGenerateSetOptiParameters(vol, volOpt);
        EVolumMeshGenerateGenerateVolumMesh(vol, model, attr, mesh);
        Check(EMeshGetRegionCount(mesh) > 0, "Volume meshing failed.");
        std::cout << "4. Initial volume: " << EMeshGetRegionCount(mesh) << " tetrahedra\n";

        // 7. 执行体网格多准则质量优化（薄元分解 + 拓扑优化 + 光顺），获取质量汇总并导出 Comprehensive.vtu。
        // 7. Run multi-criteria volume optimization (sliver removal, flips, smoothing), collect summary, and export Comprehensive.vtu.
        EMeshVolumeQualitySummary quality;
        EMeshOptimizationRunVolumeOptiWithQualitySummary(opti, mesh, VolumeMeshOptimizationOptions{}, quality);
        Check(quality.available && quality.tetrahedra == EMeshGetRegionCount(mesh), "Missing quality summary.");
        ExportVtu(mesh, "Comprehensive", EMEntityClassType::Region, true);

        std::cout << "5. Optimized volume: " << quality.tetrahedra
                  << " tetrahedra, minimum mean ratio = " << quality.minimumMeanRatio
                  << "\nOutput directory: " << OutDir << '\n';
        result = 0;
    }
    catch (const std::exception &e) { std::cerr << "Error: " << e.what() << '\n'; }
    catch (...)                     { std::cerr << "Error: unknown SDK exception.\n"; }

    // 8. 按逆序释放全部算法模块、网格与修复器，先清理并行队列并释放 model，最后终止天枢 ACIS 会话。
    // 8. Release all modules, mesh, and repairer in reverse order, clean up the parallel queue, delete model, and terminate the TianShu ACIS session last.
    if (opti)     EMeshOptimizationDelete(opti);
    if (vol)      EVolumMeshGenerateDelete(vol);
    if (surfDA)   ESurfMeshGeneratDADelete(surfDA);
    if (surf)     ESurfMeshGenerateDelete(surf);
    if (edge)     EEdgeMeshGenerateDelete(edge);
    if (attr)     EMeshAttributeDelete(attr);
    if (mesh)     EMeshDelete(mesh);
    if (repairer) EMRPublic::EMRDestroyRepairer(repairer);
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
