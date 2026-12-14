// 版权所有 (c) 2026 大型电磁工业软件教育部重点实验室，保留所有权利。
// Copyright (c) 2026 大型电磁工业软件教育部重点实验室. All rights reserved.

/**
 * @brief 装配体属性传递与求解网格导出示例：演示双体相交装配体非流形虚拟拓扑构建、原始 ACIS 体/面索引到虚拟几何层的材料与端口/导体边界属性传递、先验自适应剖分，以及面向电磁求解器的四面体材料数组与表面边界数组提取和 VTU 导出。
 * Assembly attribute transfer and solver mesh export example: demonstrates non-manifold virtual topology creation on an intersecting two-body assembly, material and port/conductor boundary propagation from original ACIS body/face indices to virtual geometry, a priori adaptive meshing, and solver-ready volume material / surface boundary array extraction with VTU export.
 */

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <windows.h>
#include <shlwapi.h>
#include <wrl/client.h>
#include <xmllite.h>

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "xmllite.lib")

#include "ComLogger.h"
#include "ComVtkWriter.h"
#include "EModel.h"
#include "EMesh.h"
#include "EMeshAttribute.h"
#include "EEdgeMeshGenerate.h"
#include "ESurfMeshGenerate.h"
#include "ESurfMeshGeneratDA.h"
#include "EVolumMeshGenerate.h"
#include "EMeshOptimization.h"

// ======================== 用户可配置参数 ========================
// ======================== User-Configurable Settings ========================

// 输入装配体 SAT 模型所在目录（UTF-8 编码，相对工作目录 SDK/examples）。
// Directory containing the input assembly SAT model (UTF-8 encoded, relative to SDK/examples).
const std::string SatDir = "models";

// 输入装配体 SAT 文件名（可带或不带 .sat 扩展名）。
// Input assembly SAT file name (with or without the .sat extension).
const std::string SatName = "AssemblyandSolveMesh.sat";

// 分阶段网格与求解网格输出目录（相对工作目录 SDK/examples，重复运行将覆盖上次结果）。
// Output directory for staged and solver-ready meshes (relative to SDK/examples; overwrites previous outputs).
const std::string OutDir = "output/AssemblyandSolveMesh";

// 全局基准尺寸系数：基准目标边长 h0 = 模型包围盒对角线长度 × BaseSizeFactor。
// Global base sizing factor: target base edge length h0 = bounding-box diagonal * BaseSizeFactor.
const double BaseSizeFactor = 0.14;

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

static void CheckVtu(const std::filesystem::path &file, int points, int cells)
{
    Check(std::filesystem::is_regular_file(file) && std::filesystem::file_size(file) > 0, "Missing or empty VTU.");
    Microsoft::WRL::ComPtr<IStream> stream;
    Microsoft::WRL::ComPtr<IXmlReader> reader;
    Check(SUCCEEDED(SHCreateStreamOnFileW(file.c_str(), STGM_READ | STGM_SHARE_DENY_WRITE, &stream)) &&
              SUCCEEDED(CreateXmlReader(IID_PPV_ARGS(&reader), nullptr)) &&
              SUCCEEDED(reader->SetInput(stream.Get())), "Cannot open VTU XML.");

    auto attributeEquals = [&](const wchar_t *name, std::wstring_view expected) {
        const wchar_t *value = nullptr;
        if (reader->MoveToAttributeByName(name, nullptr) != S_OK) return false;
        const bool matches = reader->GetValue(&value, nullptr) == S_OK && expected == value;
        reader->MoveToElement();
        return matches;
    };
    bool grid = false, piece = false, hasPoints = false, hasCells = false;
    XmlNodeType type;
    HRESULT status;
    while ((status = reader->Read(&type)) == S_OK)
    {
        if (type != XmlNodeType_Element) continue;
        const wchar_t *name = nullptr;
        UINT depth = 0;
        Check(reader->GetLocalName(&name, nullptr) == S_OK && reader->GetDepth(&depth) == S_OK, "Invalid VTU element.");
        const std::wstring_view tag(name);
        if (depth == 0)
            Check(tag == L"VTKFile" && attributeEquals(L"type", L"UnstructuredGrid"), "Invalid VTU root.");
        else if (depth == 1 && tag == L"UnstructuredGrid")
            grid = true;
        else if (depth == 2 && grid && tag == L"Piece")
            piece = attributeEquals(L"NumberOfPoints", std::to_wstring(points)) &&
                    attributeEquals(L"NumberOfCells", std::to_wstring(cells));
        else if (depth == 3 && piece && tag == L"Points")
            hasPoints = true;
        else if (depth == 3 && piece && tag == L"Cells")
            hasCells = true;
    }
    Check(status == S_FALSE && piece && hasPoints && hasCells, "Incomplete VTU or unexpected mesh counts.");
}

// 导出指定实体类别（边/面/体）的 VTU 网格文件。
// Export a VTU mesh file for the requested entity class (edge, face, or volume region).
static void ExportVtu(EMesh *mesh, const char *name, EMEntityClassType type)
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
    out.vtkOptions_.meshAttrOut_.clear();
    Check(EMeshExportMeshToVTKWithAttribute(mesh, out) == 0, "VTU export failed.");
}

// 按优先级为虚拟几何实体写入整型属性（仅当未设置或候选值优先级更高时更新）。
// Assign an integer attribute to a virtual entity by priority (updates only when absent or when candidate value is higher).
static void SetHigherPriorityIntAttribute(EGEntity *entity, const std::string &attrName, int value)
{
    int numAtts = -1;
    // 判断实体上是否已存在目标整型属性。
    // Check whether the target integer attribute already exists on the entity.
    Check(EGEntityGetEntityIntAtrributNUm(entity, attrName, numAtts) == 0 && (numAtts == 0 || numAtts == 1),
          "Invalid entity integer attribute count.");
    if (numAtts == 0)
    {
        Check(EGEntitySetEntityIntAtrribut(entity, attrName, value) == 0, "Cannot set entity integer attribute.");
    }
    else if (numAtts == 1)
    {
        std::vector<int> existing;
        Check(EGEntityGetEntityIntAtrribut(entity, attrName, existing) == 0 && existing.size() == 1,
              "Cannot read entity integer attribute.");
        // 比较已有属性与当前候选属性的优先级。
        // Compare priorities of the existing and candidate attribute values.
        if (existing[0] < value)
        {
            Check(EGEntityRemoveEntityIntAtrribut(entity, attrName) == 0, "Cannot remove entity integer attribute.");
            Check(EGEntitySetEntityIntAtrribut(entity, attrName, value) == 0, "Cannot update entity integer attribute.");
        }
    }
}

int main()
{
    // 创建公共日志与核心模块实例（每个模块均由 *New 创建并在结束时由 *Delete 释放）。
    // Create the shared logger and pipeline module instances (each created by *New and freed by *Delete).
    ComLogger           logger;
    EModel             *model  = EModelNew(&logger);
    EMesh              *mesh   = EMeshNew(&logger);
    EMeshAttribute     *attr   = EMeshAttributeNew(&logger);
    EEdgeMeshGenerate  *edge   = EEdgeMeshGenerateNew(&logger);
    ESurfMeshGenerate  *surf   = ESurfMeshGenerateNew(&logger);
    ESurfMeshGeneratDA *surfDA = ESurfMeshGeneratDANew(&logger);
    EVolumMeshGenerate *vol    = EVolumMeshGenerateNew(&logger);
    EMeshOptimization  *opti   = EMeshOptimizationNew(&logger);
    bool acisInitialized = false;
    int result = 1;

    // 求解网格体/面数组缓冲区（集中声明并在 main() 末尾统一释放，避免异常路径泄漏）。
    // Solver volume/surface mesh array buffers (declared here so cleanup runs cleanly even on exceptions).
    // 节点总数与三维节点坐标数组（长度 3 * nodeCnt_）。
    // Total node count and contiguous 3D node coordinate array (length 3 * nodeCnt_).
    int     nodeCnt_        = 0;
    double *nodeCord_       = nullptr;
    // 节点所属几何维度分类（0=体，1=面，2=边，3=点）。
    // Geometric classification of each node (0=region, 1=face, 2=edge, 3=vertex).
    int    *nodeType_       = nullptr;
    // 四面体总数与四面体顶点连接数组（长度 4 * tetraCnt_）。
    // Tetrahedron count and connectivity array (four node indices per tetrahedron).
    int     tetraCnt_       = 0;
    int    *tetraNodeArray_ = nullptr;
    // 四面体四个局部面的边界编号数组（长度 4 * tetraCnt_）。
    // Boundary condition IDs for the four local faces of each tetrahedron.
    int    *tetraFaceBc_    = nullptr;
    // 四面体所属材料编号数组（长度 tetraCnt_）。
    // Material IDs for each tetrahedron.
    int    *tetraMaterial_  = nullptr;

    // 表面三角形总数与压缩后的表面节点总数。
    // Surface triangle count and compacted surface vertex count.
    int     faceNum_        = 0;
    int     vertexNum_      = 0;
    // 压缩后的表面节点三维坐标数组（长度 3 * vertexNum_）。
    // Compacted 3D surface vertex coordinates (length 3 * vertexNum_).
    double *faceNodeCoord_  = nullptr;
    // 表面三角形顶点连接数组（长度 3 * faceNum_）。
    // Three compacted vertex indices per surface triangle.
    int    *faceNode_       = nullptr;
    // 表面三角形边界类型编号数组（长度 faceNum_）。
    // Boundary type ID for each surface triangle.
    int    *faceBoundary_   = nullptr;

    try
    {
        const auto outputDir = PathFromUtf8(OutDir);
        std::filesystem::create_directories(outputDir);
        Check(model && mesh && attr && edge && surf && surfDA && vol && opti, "Cannot create SDK objects.");

        // 1. 启动天枢 ACIS 会话并读入装配体 SAT 构建非流形虚拟几何层。
        // 1. Start the TianShu ACIS session and load the assembly SAT to build non-manifold virtual topology.
        // 模型由两个相交长方体组成：块 1 起点 (0,0,0) 至终点 (10,7,5)，块 2 起点 (7,4,3) 至终点 (17,11,8)。
        // The model consists of two intersecting blocks: Block 1 spans (0,0,0)-(10,7,5) and Block 2 spans (7,4,3)-(17,11,8).
        Check(EModelInitializationACIS(&logger) == 0, "ACIS session initialization failed.");
        acisInitialized = true;
        Check(EModelCreateNonManifoldModelFromEntityList(model, SatDir, SatName) == 0,
              "Cannot build non-manifold assembly model.");

        // 获取模型包围盒对角线长度，并据此换算全局基准尺寸 h0。
        // Query the model bounding-box diagonal and derive the global base size h0.
        const double diag = EModelGetBBoxDiag(model);
        const double h0   = diag * BaseSizeFactor;

        // 提取虚拟几何面表与体表，供后续属性传递与网格反查。
        // Retrieve virtual face and region maps for attribute propagation and mesh extraction.
        std::map<int, EGFace *>   faceMap;
        std::map<int, EGRegion *> regionMap;
        EModelGetEGFaceMap(model, faceMap);
        EModelGetEGRegionMap(model, regionMap);
        Check(!faceMap.empty() && !regionMap.empty(), "Empty virtual topology.");

        // 2. 演示原始 ACIS 几何索引到非流形虚拟几何层的边界与材料属性传递。
        // 2. Demonstrate boundary and material attribute propagation from original ACIS indices to virtual geometry.
        // 为原始模型第 1 个体第 1 块第 1 壳第 2 个面设置端口边界 1，第 2 个体第 1 块第 1 壳第 6 个面设置端口边界 2。
        // Assign port boundary 1 to body 0 / face 1 and port boundary 2 to body 1 / face 5 in the original model.
        EModelFaceIndex port1Index;
        port1Index.bodyIndex = 0;
        port1Index.idLump    = 0;
        port1Index.idShell   = 0;
        port1Index.idFace    = 1;
        const int boundaryID1 = 1;

        EModelFaceIndex port2Index;
        port2Index.bodyIndex = 1;
        port2Index.idLump    = 0;
        port2Index.idShell   = 0;
        port2Index.idFace    = 5;
        const int boundaryID2 = 2;

        // 为原始模型第 1 个体设置材料 1，第 2 个体设置材料 2。
        // Assign material 1 to original body 0 and material 2 to original body 1.
        const int material1BodyIndex = 0;
        const int material2BodyIndex = 1;
        const int materialID1        = 1;
        const int materialID2        = 2;

        // 按索引定位原始输入模型中的两个端口 ACIS 面，并映射到对应的非流形虚拟几何面集合。
        // Locate both original ACIS port faces by index and map them to the corresponding virtual faces.
        FACE *port1ACIS = EModelGetFaceByIndex(model, port1Index);
        FACE *port2ACIS = EModelGetFaceByIndex(model, port2Index);
        Check(port1ACIS != nullptr && port2ACIS != nullptr, "Cannot locate original ACIS port faces by index.");

        std::map<int, EGFace *> tEGFaceMap1;
        std::map<int, EGFace *> tEGFaceMap2;
        Check(EModelGetEGFaceFromAcisFace(model, port1ACIS, tEGFaceMap1) == 0, "Cannot map port 1 ACIS face.");
        Check(EModelGetEGFaceFromAcisFace(model, port2ACIS, tEGFaceMap2) == 0, "Cannot map port 2 ACIS face.");

        // 给对应虚拟几何面按优先级写入端口边界标记。
        // Assign port boundary tags to the mapped virtual faces by priority.
        for (auto &[faceId, facePtr] : tEGFaceMap1)
        {
            (void)faceId;
            SetHigherPriorityIntAttribute(EGFaceAsEntity(facePtr), "boundaryIndex", boundaryID1);
        }
        tEGFaceMap1.clear();

        for (auto &[faceId, facePtr] : tEGFaceMap2)
        {
            (void)faceId;
            SetHigherPriorityIntAttribute(EGFaceAsEntity(facePtr), "boundaryIndex", boundaryID2);
        }
        tEGFaceMap2.clear();

        // 按体索引定位原始模型体，并映射到非流形分解后的所有虚拟几何体（含相交重叠区）。
        // Locate original ACIS bodies by index and map them to all non-manifold virtual regions (including overlap zones).
        BODY *body1ACIS = EModelGetBodyByIndex(model, material1BodyIndex);
        BODY *body2ACIS = EModelGetBodyByIndex(model, material2BodyIndex);
        Check(body1ACIS != nullptr && body2ACIS != nullptr, "Cannot locate original ACIS bodies by index.");

        std::map<int, EGRegion *> tEGRegionMap1;
        std::map<int, EGRegion *> tEGRegionMap2;
        Check(EModelGetEGRegionFromAcisBody(model, body1ACIS, tEGRegionMap1) == 0, "Cannot map body 1 ACIS regions.");
        Check(EModelGetEGRegionFromAcisBody(model, body2ACIS, tEGRegionMap2) == 0, "Cannot map body 2 ACIS regions.");

        // 给映射得到的虚拟几何体按优先级写入材料编号（重叠区保留高优先级材料编号）。
        // Assign material tags to mapped virtual regions by priority (overlap zones keep the higher-priority ID).
        for (auto &[regionId, regionPtr] : tEGRegionMap1)
        {
            (void)regionId;
            SetHigherPriorityIntAttribute(EGRegionAsEntity(regionPtr), "MaterialIndex", materialID1);
        }
        tEGRegionMap1.clear();

        for (auto &[regionId, regionPtr] : tEGRegionMap2)
        {
            (void)regionId;
            SetHigherPriorityIntAttribute(EGRegionAsEntity(regionPtr), "MaterialIndex", materialID2);
        }
        tEGRegionMap2.clear();

        // 处理金属体（材料编号 > 100）带来的有限导体边界（编号 3）。
        // Apply finite-conductivity boundary conditions (ID 3) on faces bounding metal bodies (material ID > 100).
        const int metalMaterialThreshold = 100;
        const int finiteConductorBcId    = 3;
        for (auto &[regionId, regionPtr] : regionMap)
        {
            (void)regionId;
            std::vector<int> intAtrribut;
            Check(EGEntityGetEntityIntAtrribut(EGRegionAsEntity(regionPtr), "MaterialIndex", intAtrribut) == 0 &&
                      !intAtrribut.empty(), "Missing MaterialIndex on the region.");
            if (intAtrribut[0] > metalMaterialThreshold)
            {
                std::vector<EGFace *> listRegionFace;
                EGEntityGetFaceFromEG(model, regionPtr, listRegionFace);
                for (EGFace *facePtr : listRegionFace)
                {
                    SetHigherPriorityIntAttribute(EGFaceAsEntity(facePtr), "boundaryIndex", finiteConductorBcId);
                }
            }
        }

        // 处理其余未标记虚拟几何面：仅邻接单个体的外表面默认设为 PEC（4），共享内部面设为无边界（0）。
        // Assign defaults to remaining untagged virtual faces: exterior faces default to PEC (4), interior shared faces to 0.
        const int defaultPecBcId = 4;
        const int interiorBcId   = 0;
        for (auto &[regionId, regionPtr] : regionMap)
        {
            (void)regionId;
            std::vector<EGFace *> listRegionFace;
            EGEntityGetFaceFromEG(model, regionPtr, listRegionFace);
            for (EGFace *facePtr : listRegionFace)
            {
                std::vector<EGRegion *> listFaceRegion;
                EGEntityGetRegionFromEG(model, facePtr, listFaceRegion);
                int numAtts = -1;
                Check(EGEntityGetEntityIntAtrributNUm(EGFaceAsEntity(facePtr), "boundaryIndex", numAtts) == 0,
                      "Cannot query boundaryIndex count.");
                if (numAtts == 0)
                {
                    const int bcId = (listFaceRegion.size() == 1) ? defaultPecBcId : interiorBcId;
                    Check(EGEntitySetEntityIntAtrribut(EGFaceAsEntity(facePtr), "boundaryIndex", bcId) == 0,
                          "Cannot set default face boundaryIndex.");
                }
            }
        }

        std::cout << "1. Topology: " << regionMap.size() << " region(s), " << faceMap.size()
                  << " face(s), bbox diagonal = " << diag << ", h0 = " << h0 << '\n';

        // 3. 配置先验高级自适应尺寸场（Advanced）并完成几何边采样。
        // 3. Configure the a priori Advanced adaptive sizing field and sample all geometric edges.
        MeshSizingOptions sizing;
        // 切换至高级自适应模式（Advanced），基于背景度量场连续查询局部目标边长。
        // Switch to Advanced mode to query local target edge lengths from a background metric sizing field.
        sizing.sizingMode_ = MeshSizingMode::Advanced;
        // 设置全局尺寸上限 h0，所有自适应尺寸最终受 [h_min, h0] 区间约束。
        // Set the global upper size bound h0; adaptive sizes are clamped within [h_min, h0].
        sizing.SetTargetMeshSize(h0);
        // 最小自适应尺寸下限比例：h_min = minMeshSizeRatio_ * h0。
        // Minimum adaptive size ratio: h_min = minMeshSizeRatio_ * h0.
        sizing.minMeshSizeRatio_ = 0.08;
        // 相邻单元尺寸最大渐变增长率（典型值 1.2 ~ 1.5），用于平滑过渡。
        // Maximum size gradation growth rate (typically 1.2-1.5) for smooth size transitions.
        sizing.sizeGrowthRate_ = 1.35;
        // 分别开启面网格与体网格阶段的自适应尺寸场查询。
        // Enable adaptive sizing field queries for both surface and volume meshing stages.
        sizing.enableAdaptiveFaceMesh = 1;
        sizing.enableAdaptiveVolMesh  = 1;
        // 分别开启曲率自适应与几何邻近自适应。
        // Enable curvature adaptation and geometric proximity adaptation.
        sizing.enableCurvatureAdaptation = 1;
        sizing.enableProximityAdaptation = 1;
        // 示例默认采用单线程构建背景尺寸场（设为 1 可开启并行构建）。
        // Use single-threaded background field construction by default (set to 1 for parallel build).
        sizing.enableParallel = 0;

        EMeshAttributeCreatEndSamplePointForEGEdgeMap(attr, &logger, model, sizing);

        // 4. 生成一维边网格并导出 edge.vtu。
        // 4. Generate the 1D edge mesh and export edge.vtu.
        EEdgeMeshGenerateGenerateEdgeMesh(edge, model, attr, mesh);
        Check(EMeshGetEdgeCount(mesh) > 0, "Edge meshing failed.");
        ExportVtu(mesh, "edge", EMEntityClassType::Edge);

        // 5. 生成二维自适应曲面网格并执行面质量光顺优化，导出 surface.vtu。
        // 5. Generate the 2D adaptive surface mesh, optimize surface quality, and export surface.vtu.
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

        EMeshOptimizationRunSurfaceOpti(opti, model, mesh, SurfaceMeshOptimizationOptions{});
        ExportVtu(mesh, "surface", EMEntityClassType::Face);
        std::cout << "2. Surface: " << EMeshGetFaceCount(mesh) << " triangles\n";

        // 6. 生成三维边界保形自适应四面体网格。
        // 6. Generate the 3D boundary-conforming adaptive tetrahedral volume mesh.
        VolumMeshGenerationOptions volOpt;
        // 开启壳变换辅助非凸边界恢复（默认 true），提升装配体交界面保形稳健性。
        // Enable shell transformations for boundary recovery (default true) on assembly interfaces.
        volOpt.useShellTrans_ = true;
        EVolumMeshGenerateSetOptiParameters(vol, volOpt);
        EVolumMeshGenerateGenerateVolumMesh(vol, model, attr, mesh);
        Check(EMeshGetRegionCount(mesh) > 0, "Volume meshing failed.");
        std::cout << "3. Initial volume: " << EMeshGetRegionCount(mesh) << " tetrahedra\n";

        // 7. 执行体网格多准则质量优化，获取质量汇总并导出 volume.vtu。
        // 7. Run multi-criteria volume optimization, collect summary, and export volume.vtu.
        EMeshVolumeQualitySummary quality;
        EMeshOptimizationRunVolumeOptiWithQualitySummary(opti, mesh, VolumeMeshOptimizationOptions{}, quality);
        Check(quality.available && quality.tetrahedra == EMeshGetRegionCount(mesh), "Missing quality summary.");
        ExportVtu(mesh, "volume", EMEntityClassType::Region);
        std::cout << "4. Optimized volume: " << quality.tetrahedra
                  << " tetrahedra, minimum mean ratio = " << quality.minimumMeanRatio << '\n';

        // 8. 补齐完整网格实体关联关系，并提取电磁求解器所需的体/面数组与材料/边界属性。
        // 8. Build full mesh entity associations and extract solver-ready volume/surface arrays with material/boundary tags.
        Check(EMeshBuildAllMeshEntities(mesh, model) == 0, "EMeshBuildAllMeshEntities failed.");

        // 8.1 提取全部网格节点坐标及其所属几何实体维度分类。
        // 8.1 Extract all mesh node coordinates and their geometric entity classifications.
        nodeCnt_  = static_cast<int>(EMeshGetAllVertexCount(mesh));
        Check(nodeCnt_ > 0, "Empty vertex list.");
        nodeCord_ = new double[static_cast<std::size_t>(3) * static_cast<std::size_t>(nodeCnt_)];
        nodeType_ = new int[static_cast<std::size_t>(nodeCnt_)];
        std::memset(nodeType_, -1, static_cast<std::size_t>(nodeCnt_) * sizeof(int));

        std::vector<EMVertex *> tVertexList;
        EMeshGetVertexList(mesh, tVertexList);
        Check(static_cast<int>(tVertexList.size()) >= nodeCnt_, "Vertex list size mismatch.");

        for (int i = 0; i < nodeCnt_; ++i)
        {
            EMEntitySetUserID(tVertexList[static_cast<std::size_t>(i)], i);
        }
        for (int i = 0; i < nodeCnt_; ++i)
        {
            ComPoint tVertexPosition;
            EMEntityGetVertexPosition(tVertexList[static_cast<std::size_t>(i)], tVertexPosition);
            nodeCord_[3 * i + 0] = tVertexPosition.Getx();
            nodeCord_[3 * i + 1] = tVertexPosition.Gety();
            nodeCord_[3 * i + 2] = tVertexPosition.Getz();

            EGEntityClassType tModelEntityType;
            EMEntityGetModelEntity(tVertexList[static_cast<std::size_t>(i)], tModelEntityType);
            if (tModelEntityType == EGEntityClassType::Region)
                nodeType_[i] = 0;
            else if (tModelEntityType == EGEntityClassType::Face)
                nodeType_[i] = 1;
            else if (tModelEntityType == EGEntityClassType::Edge)
                nodeType_[i] = 2;
            else if (tModelEntityType == EGEntityClassType::Vertex)
                nodeType_[i] = 3;
        }

        // 8.2 提取全部四面体单元连接表及四面体各局部面边界编号数组。
        // 8.2 Extract tetrahedral element connectivity and per-local-face boundary condition IDs.
        tetraCnt_       = static_cast<int>(EMeshGetAllRegionCount(mesh));
        Check(tetraCnt_ > 0, "Empty region list.");
        tetraNodeArray_ = new int[static_cast<std::size_t>(4) * static_cast<std::size_t>(tetraCnt_)];
        tetraFaceBc_    = new int[static_cast<std::size_t>(4) * static_cast<std::size_t>(tetraCnt_)];

        std::vector<EMRegion *> tRegionList;
        EMeshGetRegionList(mesh, tRegionList);
        Check(tRegionList.size() == static_cast<std::size_t>(tetraCnt_), "Region list size mismatch.");
        for (EMRegion *regPtr : tRegionList)
        {
            EMEntitySetUserID(regPtr, -1);
        }

        int regIndex = 0;
        for (EMRegion *regPtr : tRegionList)
        {
            int testId = -10;
            EMEntityGetUserID(regPtr, testId);
            if (testId == -1)
            {
                EMEntitySetUserID(regPtr, regIndex);
                ComboFourInt tVertexID;
                EMEntityGetRegionVertexID(regPtr, tVertexID);
                for (int corner = 0; corner < 4; ++corner)
                {
                    int tUserID = -1;
                    EMEntityGetUserID(tVertexList[static_cast<std::size_t>(tVertexID.value_[corner])], tUserID);
                    tetraNodeArray_[4 * regIndex + corner] = tUserID;
                    // 默认四个局部面均无边界属性（0）。
                    // Initialize all four local tetrahedron faces with no boundary condition (0).
                    tetraFaceBc_[4 * regIndex + corner] = 0;
                }
                ++regIndex;
            }
        }

        // 共享面两侧的对顶点局部编号可能不同，须分别计算。
        // The two tetrahedra sharing a face can have different local indices for the opposite vertex.
        std::vector<EMFace *> tFaceList;
        EMeshGetFaceList(mesh, tFaceList);
        for (auto &[faceId, facePtr] : faceMap)
        {
            (void)faceId;
            std::vector<int> intAtrribut;
            Check(EGEntityGetEntityIntAtrribut(EGFaceAsEntity(facePtr), "boundaryIndex", intAtrribut) == 0 &&
                      !intAtrribut.empty(), "Missing boundaryIndex attribute on virtual face.");

            std::vector<int> tFaceIDFromEM;
            EGEntityGetFaceFromEM(facePtr, tFaceIDFromEM);
            for (int emFaceId : tFaceIDFromEM)
            {
                Check(emFaceId >= 0 && static_cast<std::size_t>(emFaceId) < tFaceList.size(), "Invalid mesh face index.");
                const auto *face = tFaceList[static_cast<std::size_t>(emFaceId)];
                ComboToInt tRegionID;
                ComboThreeInt tVertexIDFace;
                EMEntityGetFaceRegionID(face, tRegionID);
                EMEntityGetFaceVertexID(face, tVertexIDFace);
                for (int regionId : tRegionID.value_)
                {
                    if (regionId < 0) continue;
                    Check(static_cast<std::size_t>(regionId) < tRegionList.size(), "Invalid adjacent region index.");
                    const auto *region = tRegionList[static_cast<std::size_t>(regionId)];
                    int regionUserID = -1;
                    EMEntityGetUserID(region, regionUserID);
                    Check(regionUserID >= 0 && regionUserID < tetraCnt_, "Invalid adjacent region user ID.");
                    ComboFourInt tVertexIDRegion;
                    EMEntityGetRegionVertexID(region, tVertexIDRegion);
                    int opposite = -1;
                    for (int corner = 0; corner < 4; ++corner)
                    {
                        if (std::ranges::find(tVertexIDFace.value_, tVertexIDRegion.value_[corner]) == std::end(tVertexIDFace.value_))
                        {
                            Check(opposite < 0, "Triangle does not belong to the adjacent region.");
                            opposite = corner;
                        }
                    }
                    Check(opposite >= 0, "Missing opposite vertex.");
                    tetraFaceBc_[4 * regionUserID + opposite] = intAtrribut[0];
                }
            }
        }

        // 8.3 提取全部四面体单元所属的材料编号数组。
        // 8.3 Extract per-tetrahedron material IDs from virtual geometric regions.
        tetraMaterial_ = new int[static_cast<std::size_t>(tetraCnt_)];
        std::memset(tetraMaterial_, -1, static_cast<std::size_t>(tetraCnt_) * sizeof(int));
        for (auto &[regionId, regionPtr] : regionMap)
        {
            (void)regionId;
            std::vector<int> indexValue;
            Check(EGEntityGetEntityIntAtrribut(EGRegionAsEntity(regionPtr), "MaterialIndex", indexValue) == 0 &&
                      !indexValue.empty(), "Missing MaterialIndex attribute on virtual region.");

            std::vector<int> tRegionIDFromEM;
            EGEntityGetRegionFromEM(regionPtr, tRegionIDFromEM);
            for (int emRegionId : tRegionIDFromEM)
            {
                int regionUserID = -1;
                EMEntityGetUserID(tRegionList.at(static_cast<std::size_t>(emRegionId)), regionUserID);
                Check(regionUserID >= 0 && regionUserID < tetraCnt_, "Invalid material region user ID.");
                tetraMaterial_[regionUserID] = indexValue.front();
            }
        }

        // 8.4 提取压缩索引后的表面三角形网格及逐面边界类型数组。
        // 8.4 Extract the compacted surface triangular mesh and per-triangle boundary type array.
        std::set<int>      tempNodeID;
        std::map<int, int> tempNodeMap;
        std::vector<int>   faceOldNode;
        std::vector<int>   faceType;
        int tempFaceNum = 0;

        for (auto &[faceId, facePtr] : faceMap)
        {
            (void)faceId;
            std::vector<int> intAtrribut;
            Check(EGEntityGetEntityIntAtrribut(EGFaceAsEntity(facePtr), "boundaryIndex", intAtrribut) == 0 &&
                      !intAtrribut.empty(), "Missing boundaryIndex attribute during surface extraction.");

            std::vector<int> tFaceIDFromEM;
            EGEntityGetFaceFromEM(facePtr, tFaceIDFromEM);
            for (int emFaceId : tFaceIDFromEM)
            {
                ComboThreeInt tVertexIDFace;
                EMEntityGetFaceVertexID(tFaceList.at(static_cast<std::size_t>(emFaceId)), tVertexIDFace);
                faceOldNode.push_back(tVertexIDFace.value_[0]);
                faceOldNode.push_back(tVertexIDFace.value_[1]);
                faceOldNode.push_back(tVertexIDFace.value_[2]);
                tempNodeID.insert(tVertexIDFace.value_[0]);
                tempNodeID.insert(tVertexIDFace.value_[1]);
                tempNodeID.insert(tVertexIDFace.value_[2]);
                ++tempFaceNum;
                faceType.push_back(intAtrribut[0]);
            }
        }

        vertexNum_ = static_cast<int>(tempNodeID.size());
        faceNum_   = tempFaceNum;
        int tNodeID = 0;
        for (int oldId : tempNodeID)
        {
            tempNodeMap.emplace(oldId, tNodeID++);
        }

        faceNodeCoord_ = new double[static_cast<std::size_t>(vertexNum_) * static_cast<std::size_t>(3)];
        faceNode_      = new int[static_cast<std::size_t>(faceNum_) * static_cast<std::size_t>(3)];
        faceBoundary_  = new int[static_cast<std::size_t>(faceNum_)];

        tNodeID = 0;
        for (int oldId : tempNodeID)
        {
            ComPoint tVertexPosition;
            EMEntityGetVertexPosition(tVertexList[static_cast<std::size_t>(oldId)], tVertexPosition);
            faceNodeCoord_[tNodeID * 3 + 0] = tVertexPosition.Getx();
            faceNodeCoord_[tNodeID * 3 + 1] = tVertexPosition.Gety();
            faceNodeCoord_[tNodeID * 3 + 2] = tVertexPosition.Getz();
            ++tNodeID;
        }

        for (int i = 0; i < tempFaceNum; ++i)
        {
            const int vertexID1 = faceOldNode[static_cast<std::size_t>(i) * 3 + 0];
            const int vertexID2 = faceOldNode[static_cast<std::size_t>(i) * 3 + 1];
            const int vertexID3 = faceOldNode[static_cast<std::size_t>(i) * 3 + 2];
            Check(tempNodeMap.find(vertexID1) != tempNodeMap.end() &&
                      tempNodeMap.find(vertexID2) != tempNodeMap.end() &&
                      tempNodeMap.find(vertexID3) != tempNodeMap.end(),
                  "Surface triangle vertex missing from compacted node map.");

            faceNode_[i * 3 + 0] = tempNodeMap.at(vertexID1);
            faceNode_[i * 3 + 1] = tempNodeMap.at(vertexID2);
            faceNode_[i * 3 + 2] = tempNodeMap.at(vertexID3);
            faceBoundary_[i]     = faceType[static_cast<std::size_t>(i)];
        }

        // 9. 通过 CommonSupport 内置 MeshVtkWriter 导出带材料编号的四面体网格与带边界编号的三角面网格。
        // 9. Export material-tagged tetrahedra and boundary-tagged surface triangles via MeshVtkWriter in CommonSupport.
        namespace fs = std::filesystem;
        const auto materialFile = outputDir / L"AssemblyandSolveMesh_Material.vtu";
        const auto boundaryFile = outputDir / L"AssemblyandSolveMesh_Boundary.vtu";
        const auto materialTmp = fs::path(materialFile).replace_extension(L".tmp.vtu");
        const auto boundaryTmp = fs::path(boundaryFile).replace_extension(L".tmp.vtu");
        const auto materialBak = fs::path(materialFile).replace_extension(L".bak.vtu");
        const auto boundaryBak = fs::path(boundaryFile).replace_extension(L".bak.vtu");
        bool materialSaved = false, boundarySaved = false, materialMoved = false;
        std::error_code ec;
        try
        {
            fs::remove(materialTmp);
            fs::remove(boundaryTmp);
            fs::remove(materialBak);
            fs::remove(boundaryBak);

            const auto materialPrefix = PathToUtf8(outputDir / materialTmp.stem());
            const auto boundaryPrefix = PathToUtf8(outputDir / boundaryTmp.stem());
            MeshVtkWriter writer;
            writer.WriteMeshMaterial(materialPrefix, nodeCnt_, tetraCnt_, nodeCord_, tetraNodeArray_, tetraMaterial_);
            writer.writeTriUg(boundaryPrefix, vertexNum_, faceNodeCoord_, faceNum_, faceNode_, faceBoundary_);
            CheckVtu(materialTmp, nodeCnt_, tetraCnt_);
            CheckVtu(boundaryTmp, vertexNum_, faceNum_);

            const auto backup = [](const fs::path &file, const fs::path &bak) {
                if (!fs::is_regular_file(file)) return false;
                fs::rename(file, bak);
                return true;
            };
            materialSaved = backup(materialFile, materialBak);
            fs::rename(materialTmp, materialFile);
            materialMoved = true;
            boundarySaved = backup(boundaryFile, boundaryBak);
            fs::rename(boundaryTmp, boundaryFile);
        }
        catch (...)
        {
            std::error_code materialError, boundaryError;
            if (boundarySaved) fs::rename(boundaryBak, boundaryFile, boundaryError);
            if (materialSaved) fs::rename(materialBak, materialFile, materialError);
            else if (materialMoved) fs::remove(materialFile, materialError);
            fs::remove(materialTmp, ec);
            fs::remove(boundaryTmp, ec);
            if (materialError || boundaryError) std::cerr << "VTU rollback failed. Check the output directory.\n";
            throw;
        }
        fs::remove(materialBak, ec);
        fs::remove(boundaryBak, ec);

        std::cout << "5. Solver mesh extracted: " << nodeCnt_ << " volume nodes, " << tetraCnt_
                  << " tetrahedra; " << vertexNum_ << " surface nodes, " << faceNum_ << " boundary triangles\n"
                  << "   - " << PathToUtf8(materialFile) << '\n'
                  << "   - " << PathToUtf8(boundaryFile) << '\n';
        result = 0;
    }
    catch (const std::exception &e) { std::cerr << "Error: " << e.what() << '\n'; }
    catch (...)                     { std::cerr << "Error: unknown SDK exception.\n"; }

    // 10. 释放求解数组缓冲区及全部 SDK 对象，先清理并行队列并释放 model，最后终止天枢 ACIS 会话。
    // 10. Free solver buffers and all SDK handles, clean up the parallel queue, delete model, and terminate the TianShu ACIS session last.
    delete[] nodeCord_;
    delete[] nodeType_;
    delete[] tetraNodeArray_;
    delete[] tetraFaceBc_;
    delete[] tetraMaterial_;
    delete[] faceNodeCoord_;
    delete[] faceNode_;
    delete[] faceBoundary_;

    if (opti)   EMeshOptimizationDelete(opti);
    if (vol)    EVolumMeshGenerateDelete(vol);
    if (surfDA) ESurfMeshGeneratDADelete(surfDA);
    if (surf)   ESurfMeshGenerateDelete(surf);
    if (edge)   EEdgeMeshGenerateDelete(edge);
    if (attr)   EMeshAttributeDelete(attr);
    if (mesh)   EMeshDelete(mesh);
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
