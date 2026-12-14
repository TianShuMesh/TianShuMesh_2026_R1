// 版权所有 (c) 2026 大型电磁工业软件教育部重点实验室，保留所有权利。
// Copyright (c) 2026 大型电磁工业软件教育部重点实验室. All rights reserved.

/**
 * @brief 复杂周期匹配网格生成示例：针对四区域非流形多层电磁周期单元胞，演示多对 X/Y 耦合周期面自动发现、外部编号重映射与几何方案预解析、周期约束准备与诊断捕获、双曲面引擎与同步面优化、边界保形体剖分与周期保护体优化、内存逐节点/逐三角形残差校验及统一 VTU + 周期侧车导出。
 * Complex periodic matching meshing example on a four-region non-manifold multilayer EM periodic unit cell, demonstrating automatic discovery of coupled X/Y periodic face pairs, external-ID remapping and geometry-plan pre-resolution, periodic constraint preparation and diagnostics handling, dual surface engines with synchronized surface optimization, boundary-conforming volume meshing with periodic-preserving volume optimization, in-memory per-node/per-triangle residual verification, and unified VTU + periodic sidecar export.
 */

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ComLogger.h"
#include "ComPeriodic.h"
#include "ComPeriodicPlan.h"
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

// 输入多层电磁周期单元胞 SAT 所在目录（UTF-8 编码，相对工作目录 SDK/examples）。
// Directory containing the multilayer EM periodic unit-cell SAT model (UTF-8 encoded, relative to SDK/examples).
const std::string SatDir = "models";

// 输入周期单元胞 SAT 文件名（含下层介质基板、上层空气域及偏心圆柱/方形谐振结构）。
// Input periodic unit-cell SAT filename (substrate, airbox, off-center cylindrical resonator, and parasitic patch).
const std::string SatName = "Periodic.sat";

// 网格与周期配对文件输出目录（相对工作目录 SDK/examples，重复运行将覆盖上次结果）。
// Output directory for mesh and periodic mapping files (relative to SDK/examples; overwrites previous outputs).
const std::string OutDir = "output/Periodic";

// 全局均匀网格目标边长（周期匹配必须使用全局 Uniform 尺寸模式）。
// Global uniform target edge length (periodic matching requires global Uniform sizing mode).
const double MeshSize = 0.24;

// 周期几何与节点坐标匹配的绝对容差（模型长度单位）。
// Absolute tolerance for periodic geometry and mesh vertex coordinate matching (in model length units).
const double PeriodicTolerance = 1.0e-7;

// 曲面剖分引擎开关：false 使用约束 Delaunay（ESurfMeshGenerate），true 使用前沿推进 AFT（ESurfMeshGeneratDA）。
// Surface engine toggle: false for constrained Delaunay (ESurfMeshGenerate), true for advancing front AFT (ESurfMeshGeneratDA).
const bool UseAdvancingFrontSurface = false;

// 写入 Periodic.periodic.json 顶层 requestId 字段的任务标识（为空时省略该字段）。
// Task identifier written to the top-level requestId field of Periodic.periodic.json (omitted when empty).
const std::string PeriodicRequestId = "tianshu-sdk-periodic-unit-cell";

// 统一检查前置条件或返回码，失败时抛出异常以在 main() 末尾按序释放资源。
// Check a precondition or status code, throwing on failure so main() releases all resources cleanly.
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

// 格式化结构化周期错误列表，便于快速定位配置、几何或拓扑冲突原因。
// Format structured periodic diagnostic records for quick troubleshooting of input, geometry, or topology conflicts.
static std::string FormatPeriodicErrors(const std::vector<PeriodicMeshError> &errors)
{
    if (errors.empty())
        return "No periodic error details recorded.";
    std::ostringstream oss;
    for (std::size_t i = 0; i < errors.size(); ++i)
    {
        const auto &err = errors[i];
        if (i > 0) oss << "; ";
        oss << "[pair=" << err.pairIndex
            << ", stage=" << static_cast<int>(err.stage)
            << ", code=" << static_cast<int>(err.code)
            << ", master=" << err.masterEntityID
            << ", slave=" << err.slaveEntityID << "] "
            << err.reason;
        if (err.hasMeasuredError)
            oss << " (measured=" << err.measuredError << ", allowed=" << err.allowedError << ")";
    }
    return oss.str();
}

// 描述单个虚拟几何面的包围盒信息，用于纯 SDK 方式自动识别周期面。
// Axis-aligned bounding-box descriptor of a virtual CAD face for pure-SDK periodic face discovery.
struct FaceBoxInfo
{
    int faceId = -1;
    ComPoint minPt;
    ComPoint maxPt;
};

// 基于非流形虚拟几何层包围盒自动发现 X/Y 双向多层周期面，同时生成“外部编号 -> 当前 EGFace ID”映射表。
// Automatically discover multilayer X/Y periodic face pairs from virtual face bounding boxes and build an external-to-current ID map.
static void DiscoverPeriodicFacePairs(EModel *model,
                                      double periodicTol,
                                      std::vector<PeriodicFaceMatch> &externalRequests,
                                      std::map<int, int> &externalToCurrentFaceIDs)
{
    externalRequests.clear();
    externalToCurrentFaceIDs.clear();

    std::map<int, EGFace *> faceMap;
    EModelGetEGFaceMap(model, faceMap);
    Check(!faceMap.empty(), "Model contains no virtual CAD faces.");

    // 查询全部虚拟几何面包围盒，统计单元胞在 X/Y 方向的全局边界范围。
    // Query bounding boxes of all virtual faces to determine the global X/Y cell extents.
    std::vector<FaceBoxInfo> allFaces;
    allFaces.reserve(faceMap.size());
    double minX = (std::numeric_limits<double>::max)();
    double maxX = std::numeric_limits<double>::lowest();
    double minY = (std::numeric_limits<double>::max)();
    double maxY = std::numeric_limits<double>::lowest();

    for (const auto &[faceId, facePtr] : faceMap)
    {
        FaceBoxInfo info;
        info.faceId = faceId;
        EGEntityGetEGFaceBoxPoints(facePtr, info.minPt, info.maxPt);
        minX = (std::min)(minX, info.minPt.Getx());
        maxX = (std::max)(maxX, info.maxPt.Getx());
        minY = (std::min)(minY, info.minPt.Gety());
        maxY = (std::max)(maxY, info.maxPt.Gety());
        allFaces.push_back(info);
    }

    const double periodX = maxX - minX;
    const double periodY = maxY - minY;
    const double boxEps  = 1.0e-5;
    Check(periodX > 0.0 && periodY > 0.0, "Invalid periodic cell X/Y extents.");

    // 为所有候选外侧面分配模拟外部编号（例如上游 CAD 系统的持久面 ID），用于演示 EModelRemapPeriodicFaces。
    // Assign symbolic external face IDs (simulating persistent upstream CAD IDs) to demonstrate EModelRemapPeriodicFaces.
    int nextExternalId = 1001;
    std::map<int, int> currentToExternal;
    auto registerExternalId = [&](int currentFaceId) -> int {
        auto it = currentToExternal.find(currentFaceId);
        if (it != currentToExternal.end())
            return it->second;
        const int extId = nextExternalId++;
        currentToExternal[currentFaceId] = extId;
        externalToCurrentFaceIDs[extId]  = currentFaceId;
        return extId;
    };

    // 按指定轴向（0=X 方向，1=Y 方向）配对所有外侧主/从周期面（自动覆盖介质层与空气层多段面）。
    // Pair all exterior master/slave faces along the chosen axis (0=X, 1=Y), automatically spanning both substrate and air layers.
    auto collectAxisPairs = [&](int axis, double minCoord, double maxCoord, const std::array<double, 3> &shift) {
        std::vector<FaceBoxInfo> masters;
        std::vector<FaceBoxInfo> slaves;
        for (const auto &f : allFaces)
        {
            const double lo = (axis == 0) ? f.minPt.Getx() : f.minPt.Gety();
            const double hi = (axis == 0) ? f.maxPt.Getx() : f.maxPt.Gety();
            if (std::abs(lo - minCoord) <= boxEps && std::abs(hi - minCoord) <= boxEps)
                masters.push_back(f);
            else if (std::abs(lo - maxCoord) <= boxEps && std::abs(hi - maxCoord) <= boxEps)
                slaves.push_back(f);
        }

        // 按 Z 下界排序，使输出配对顺序稳定（先下层介质、后上层空气）。
        // Sort by minimum Z so pair ordering is deterministic (substrate layer first, air layer second).
        auto byMinZ = [](const FaceBoxInfo &a, const FaceBoxInfo &b) {
            return a.minPt.Getz() < b.minPt.Getz();
        };
        std::sort(masters.begin(), masters.end(), byMinZ);
        std::sort(slaves.begin(), slaves.end(), byMinZ);
        Check(!masters.empty() && masters.size() == slaves.size(), "Master/slave face count mismatch on periodic walls.");

        for (const auto &m : masters)
        {
            int matchedSlaveId = -1;
            for (const auto &s : slaves)
            {
                const double otherLoM = (axis == 0) ? m.minPt.Gety() : m.minPt.Getx();
                const double otherHiM = (axis == 0) ? m.maxPt.Gety() : m.maxPt.Getx();
                const double otherLoS = (axis == 0) ? s.minPt.Gety() : s.minPt.Getx();
                const double otherHiS = (axis == 0) ? s.maxPt.Gety() : s.maxPt.Getx();
                if (std::abs(otherLoM - otherLoS) <= boxEps &&
                    std::abs(otherHiM - otherHiS) <= boxEps &&
                    std::abs(m.minPt.Getz() - s.minPt.Getz()) <= boxEps &&
                    std::abs(m.maxPt.Getz() - s.maxPt.Getz()) <= boxEps)
                {
                    matchedSlaveId = s.faceId;
                    break;
                }
            }
            Check(matchedSlaveId >= 0,
                  "Cannot find geometrically matching slave face "
                  "for periodic master face.");

            // 构造刚体平移变换 x_slave = Q * x_master + t（SDK 同样支持 PeriodicTransform::Rotation 与 Reflection）。
            // Build rigid translation x_slave = Q * x_master + t (SDK also supports PeriodicTransform::Rotation and Reflection).
            PeriodicFaceMatch pair;
            pair.masterFaceID      = registerExternalId(m.faceId);
            pair.slaveFaceID       = registerExternalId(matchedSlaveId);
            pair.transform         = PeriodicTransform::Translation(shift);
            pair.absoluteTolerance = periodicTol;
            externalRequests.push_back(pair);
        }
    };

    collectAxisPairs(0, minX, maxX, {{periodX, 0.0, 0.0}});
    collectAxisPairs(1, minY, maxY, {{0.0, periodY, 0.0}});
}

// 在独立临时 EMesh 上示范周期约束前置拒绝对话机制（例如非 Uniform 自适应模式），不影响正式网格。
// Demonstrate fail-fast periodic constraint diagnostics on a scratch EMesh (e.g., rejecting Advanced sizing) without touching the main mesh.
static void DemonstratePeriodicDiagnosticGuard(ComLogger *logger, EModel *model, const std::vector<PeriodicFaceMatch> &pairs)
{
    EMesh *probe = EMeshNew(logger);
    Check(probe != nullptr, "Cannot create probe EMesh.");
    try
    {
        MeshGenerationOptions invalidOpt;
        invalidOpt.periodicFaceMatches_ = pairs;
        invalidOpt.meshSizingOptions_.sizingMode_ = MeshSizingMode::Advanced;
        invalidOpt.meshSizingOptions_.SetTargetMeshSize(MeshSize);
        const int rc = EMeshPreparePeriodicMatches(probe, model, invalidOpt);
        Check(rc != 0, "Expected non-uniform periodic configuration to be rejected.");

        std::vector<PeriodicMeshError> probeErrors;
        EMeshGetPeriodicErrors(probe, probeErrors);
        Check(!probeErrors.empty(), "Expected structured PeriodicMeshError diagnostics.");
        std::cout << "   Guard check (expected rejection): " << FormatPeriodicErrors(probeErrors) << '\n';
    }
    catch (...)
    {
        EMeshDelete(probe);
        throw;
    }
    EMeshDelete(probe);
}

// 通过公开只读数组接口在内存中独立逐对核验全部周期节点配对与三角形顶点槽位映射。
// Independently verify all periodic node pairs and triangle vertex slot mappings in memory using public read-only mesh APIs.
static void VerifyPeriodicMeshMapsInMemory(EMesh *mesh, std::size_t expectedPairCount)
{
    std::vector<PeriodicMeshMap> maps;
    std::vector<PeriodicMeshError> errors;
    const int mapStatus = EMeshGetPeriodicMeshMaps(mesh, maps, errors);
    if (mapStatus != 0)
        throw std::runtime_error("EMeshGetPeriodicMeshMaps failed: " + FormatPeriodicErrors(errors));
    Check(maps.size() == expectedPairCount, "Published periodic map count does not match prepared pair count.");

    const std::size_t rawFaceCount = EMeshGetRawFaceCount(mesh);

    double overallMaxResidual = 0.0;
    std::cout << "6. Independent in-memory verification (" << maps.size() << " periodic pairs):\n";
    for (const auto &map : maps)
    {
        Check(map.valid, "PeriodicMeshMap is marked invalid.");
        Check(map.volumeBoundaryVerified, "PeriodicMeshMap volume boundary was not verified.");
        Check(!map.nodes.empty() && !map.triangles.empty(), "PeriodicMeshMap has empty node or triangle matches.");

        // 校验节点配对一一对应，并独立重算 ||Q * x_master + t - x_slave||。
        // Verify one-to-one node bijection and independently recompute ||Q * x_master + t - x_slave||.
        std::unordered_map<int, int> masterToSlaveNode;
        std::unordered_set<int> usedSlaveNodes;
        double pairMaxResidual = 0.0;

        for (const auto &nodePair : map.nodes)
        {
            Check(masterToSlaveNode.emplace(nodePair.masterVertexID, nodePair.slaveVertexID).second,
                  "Duplicate master vertex in periodic node map.");
            Check(usedSlaveNodes.insert(nodePair.slaveVertexID).second,
                  "Duplicate slave vertex in periodic node map.");

            const EMVertex *masterV = EMeshGetRawVertexAt(mesh, static_cast<std::size_t>(nodePair.masterVertexID));
            const EMVertex *slaveV  = EMeshGetRawVertexAt(mesh, static_cast<std::size_t>(nodePair.slaveVertexID));
            Check(masterV != nullptr && slaveV != nullptr, "Raw vertex index out of bounds in periodic node map.");

            ComPoint masterCoord{};
            ComPoint slaveCoord{};
            EMEntityGetVertexPosition(masterV, masterCoord);
            EMEntityGetVertexPosition(slaveV, slaveCoord);
            const ComPoint mapped = map.transform.Apply(masterCoord);
            const double residual = PeriodicDetail::Distance(mapped, slaveCoord);
            Check(std::isfinite(residual) && residual <= map.absoluteTolerance,
                  "Periodic node coordinate residual exceeds allowed tolerance.");
            pairMaxResidual = (std::max)(pairMaxResidual, residual);
        }

        // 校验三角形配对及其 3 个角点经 slaveSlotForMaster 置换后与节点映射完全一致。
        // Verify triangle pairing and confirm all 3 corners mapped via slaveSlotForMaster match the node map.
        std::unordered_set<int> usedMasterTris;
        std::unordered_set<int> usedSlaveTris;
        for (const auto &triPair : map.triangles)
        {
            Check(usedMasterTris.insert(triPair.masterTriangleID).second &&
                      usedSlaveTris.insert(triPair.slaveTriangleID).second,
                  "Duplicate triangle ID in periodic triangle map.");
            Check(triPair.masterTriangleID >= 0 &&
                      static_cast<std::size_t>(triPair.masterTriangleID) < rawFaceCount &&
                      triPair.slaveTriangleID >= 0 &&
                      static_cast<std::size_t>(triPair.slaveTriangleID) < rawFaceCount,
                  "Raw triangle index out of bounds in periodic triangle map.");

            const EMFace *mTri = EMeshGetRawFaceAt(mesh, static_cast<std::size_t>(triPair.masterTriangleID));
            const EMFace *sTri = EMeshGetRawFaceAt(mesh, static_cast<std::size_t>(triPair.slaveTriangleID));
            Check(mTri != nullptr && sTri != nullptr, "Raw triangle pointer is null in periodic triangle map.");

            int mFaceEntityId = -1;
            int sFaceEntityId = -1;
            EMEntityGetEntityID(EMFaceAsEntity(mTri), mFaceEntityId);
            EMEntityGetEntityID(EMFaceAsEntity(sTri), sFaceEntityId);
            Check(mFaceEntityId == map.masterFaceID && sFaceEntityId == map.slaveFaceID,
                  "Periodic triangle CAD face classification disagrees "
                  "with pair master/slave face IDs.");

            ComboThreeInt mVerts{};
            ComboThreeInt sVerts{};
            EMEntityGetFaceVertexID(mTri, mVerts);
            EMEntityGetFaceVertexID(sTri, sVerts);
            for (int slot = 0; slot < 3; ++slot)
            {
                const int slaveSlot = triPair.slaveSlotForMaster[static_cast<std::size_t>(slot)];
                Check(slaveSlot >= 0 && slaveSlot < 3, "Invalid slaveSlotForMaster index.");
                const auto it = masterToSlaveNode.find(mVerts.value_[slot]);
                Check(it != masterToSlaveNode.end() && it->second == sVerts.value_[slaveSlot],
                      "Periodic triangle vertex permutation disagrees "
                      "with node bijection.");
            }
        }

        overallMaxResidual = (std::max)(overallMaxResidual, pairMaxResidual);
        std::cout << "   Pair #" << map.pairIndex
                  << ": face " << map.masterFaceID << " -> " << map.slaveFaceID
                  << " (region " << map.masterRegionID << " -> " << map.slaveRegionID << ")"
                  << ", t=(" << map.transform.t[0] << "," << map.transform.t[1] << "," << map.transform.t[2] << ")"
                  << ", nodes=" << map.nodes.size()
                  << ", triangles=" << map.triangles.size()
                  << ", maxResidual=" << std::scientific << std::setprecision(3) << pairMaxResidual
                  << std::defaultfloat << '\n';
    }
    std::cout << "   All pairs verified: volumeBoundaryVerified=true, overallMaxResidual="
              << std::scientific << std::setprecision(3) << overallMaxResidual << std::defaultfloat << '\n';
}

int main()
{
    // 创建公共日志对象与全流程周期网格生成模块实例（均由 *New 创建、*Delete 释放）。
    // Create the shared logger and periodic meshing pipeline modules (each created by *New and freed by *Delete).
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

    try
    {
        const auto outputDir = PathFromUtf8(OutDir);
        std::filesystem::create_directories(outputDir);
        Check(model && mesh && attr && edge && surf && surfDA && vol && opti, "Cannot create SDK objects.");

        // 1. 启动天枢 ACIS 会话并从 SAT 构建四区域非流形虚拟几何拓扑。
        // 1. Start the TianShu ACIS session and build the four-region non-manifold virtual topology from the SAT model.
        Check(EModelInitializationACIS(&logger) == 0, "ACIS session initialization failed.");
        acisInitialized = true;
        Check(EModelCreateNonManifoldModelFromEntityList(model, SatDir, SatName) == 0,
              "Cannot load periodic unit-cell SAT model.");

        std::map<int, EGFace *> faceMap;
        std::map<int, EGRegion *> regionMap;
        EModelGetEGFaceMap(model, faceMap);
        EModelGetEGRegionMap(model, regionMap);
        Check(regionMap.size() == 4 && !faceMap.empty(), "Unexpected periodic unit-cell virtual topology.");
        std::cout << "1. Model loaded: " << regionMap.size() << " regions, " << faceMap.size()
                  << " faces, bbox diagonal = " << EModelGetBBoxDiag(model) << '\n';

        // 2. 自动发现 X/Y 双向双层周期面，并演示外部面编号重映射与几何方案预解析。
        // 2. Discover multilayer X/Y periodic face pairs, remap external IDs, and pre-resolve the CAD periodic geometry plan.
        std::vector<PeriodicFaceMatch> externalRequests;
        std::map<int, int> externalToCurrentFaceIDs;
        DiscoverPeriodicFacePairs(model, PeriodicTolerance, externalRequests, externalToCurrentFaceIDs);
        Check(externalRequests.size() == 4, "Expected 4 periodic face pairs (2 layers x 2 axes).");

        // 调用 EModelRemapPeriodicFaces 将外部持久面编号映射为当前非流形模型中的 EGFace ID。
        // Remap persistent external face IDs into current non-manifold EGFace IDs via EModelRemapPeriodicFaces.
        std::vector<PeriodicFaceMatch> currentPairs;
        std::vector<PeriodicMeshError> resolveErrors;
        const int remapStatus = EModelRemapPeriodicFaces(model, externalRequests, externalToCurrentFaceIDs, currentPairs, resolveErrors);
        if (remapStatus != 0)
            throw std::runtime_error("EModelRemapPeriodicFaces failed: " + FormatPeriodicErrors(resolveErrors));

        // 显式预解析几何方案，提前验证裁剪几何、周期变换正交性与多对约束图一致性。
        // Pre-resolve the geometric plan to verify trimmed geometry, transform isometry, and multi-pair constraint compatibility.
        PeriodicGeometryPlan resolvedPlan;
        const int resolveStatus = EModelResolvePeriodicFaces(model, currentPairs, resolvedPlan, resolveErrors);
        if (resolveStatus != 0)
            throw std::runtime_error("EModelResolvePeriodicFaces failed: " + FormatPeriodicErrors(resolveErrors));
        std::cout << "2. Resolved periodic CAD plan: " << resolvedPlan.pairs.size() << " face pairs, "
                  << resolvedPlan.vertices.size() << " coupled vertices, "
                  << resolvedPlan.edges.size() << " coupled edges, "
                  << resolvedPlan.faces.size() << " coupled faces\n";

        // 示范在独立空网格上对不支持的非均匀尺寸模式进行快速拒绝和错误诊断捕获。
        // Demonstrate fail-fast rejection and structured error capture for unsupported non-uniform sizing on a scratch mesh.
        DemonstratePeriodicDiagnosticGuard(&logger, model, currentPairs);

        // 3. 在空 EMesh 上准备周期面配对约束并构建全局 Uniform 尺寸场与边采样。
        // 3. Prepare periodic face constraints on the empty EMesh and build global Uniform sizing with edge samples.
        MeshGenerationOptions genOpt;
        genOpt.periodicFaceMatches_ = currentPairs;
        genOpt.enableEdgeMeshGeneration_  = true;
        genOpt.enableSurfMeshGeneration_  = true;
        genOpt.enableVolumMeshGeneration_ = true;
        // 周期匹配要求全局 Uniform 尺寸模式且关闭面自适应尺寸场查询。
        // Periodic matching requires global Uniform sizing mode with adaptive surface sizing disabled.
        genOpt.meshSizingOptions_.sizingMode_            = MeshSizingMode::Uniform;
        genOpt.meshSizingOptions_.enableAdaptiveFaceMesh = 0;
        genOpt.meshSizingOptions_.enableAdaptiveVolMesh  = 0;
        genOpt.meshSizingOptions_.enableParallel         = 0;
        genOpt.meshSizingOptions_.SetTargetMeshSize(MeshSize);

        if (EMeshPreparePeriodicMatches(mesh, model, genOpt) != 0)
        {
            std::vector<PeriodicMeshError> prepErrors;
            EMeshGetPeriodicErrors(mesh, prepErrors);
            throw std::runtime_error("EMeshPreparePeriodicMatches failed: " + FormatPeriodicErrors(prepErrors));
        }
        Check(EMeshHasPeriodicMatches(mesh), "Periodic matches were not registered on EMesh.");

        // 使用与准备阶段完全一致的 Uniform 尺寸选项执行边采样和一维周期同步边离散。
        // Sample edges and generate the 1D periodic-synchronized edge mesh using the exact prepared Uniform sizing.
        EMeshAttributeCreatEndSamplePointForEGEdgeMap(attr, &logger, model, genOpt.meshSizingOptions_);
        EEdgeMeshGenerateGenerateEdgeMesh(edge, model, attr, mesh);
        Check(EMeshGetEdgeCount(mesh) > 0, "Periodic edge meshing failed.");
        std::cout << "3. Edge mesh: " << EMeshGetEdgeCount(mesh) << " edges\n";

        // 4. 生成二维周期匹配曲面网格（Delaunay 与 AFT 均原生支持周期主从复制），并在体剖分前执行周期同步面优化。
        // 4. Generate the 2D periodic surface mesh (both Delaunay and AFT support periodic master-to-slave copying) and run synchronized surface optimization before volume meshing.
        if (UseAdvancingFrontSurface)
        {
            ESurfMeshGenerateGenerateSurfMeshDA(surfDA, model, attr, mesh, genOpt.meshSizingOptions_);
        }
        else
        {
            ESurfMeshGenerateSetParameters(surf, genOpt.meshSizingOptions_);
            ESurfMeshGenerateGenerateSurfMesh(surf, model, attr, mesh);
        }
        Check(EMeshGetFaceCount(mesh) > 0, "Periodic surface meshing failed.");

        // 显式指定周期曲面支持的三种同步优化步骤：2-2 换边、Laplacian 光顺与数值光顺。
        // Explicitly select the three synchronized procedures supported on periodic surfaces: 2-2 edge swap, Laplacian smoothing, and numerical smoothing.
        SurfaceMeshOptimizationOptions surfOpti;
        surfOpti.optiProcedure_ = {
            MeshOptiProcedureType::TOPOLOGY_OPTIMIZATION,
            MeshOptiProcedureType::SMOOTH_LAPLACIAN,
            MeshOptiProcedureType::SMOOTH_OPTIMIZATION};
        EMeshOptimizationRunSurfaceOpti(opti, model, mesh, surfOpti);
        std::cout << "4. Periodic surface mesh (after synchronized optimization): "
                  << EMeshGetFaceCount(mesh) << " triangles\n";

        // 5. 生成四区域共形三维四面体体网格，并执行保护周期边界的体网格质量优化。
        // 5. Generate the four-region boundary-conforming 3D tetrahedral mesh and run periodic-preserving volume optimization.
        VolumMeshGenerationOptions volOpt;
        volOpt.useShellTrans_ = true;
        EVolumMeshGenerateSetOptiParameters(vol, volOpt);
        EVolumMeshGenerateGenerateVolumMesh(vol, model, attr, mesh);
        Check(EMeshGetRegionCount(mesh) > 0, "Periodic volume meshing failed.");

        EMeshVolumeQualitySummary quality;
        EMeshOptimizationRunVolumeOptiWithQualitySummary(opti, mesh, VolumeMeshOptimizationOptions{}, quality);
        Check(quality.available && quality.tetrahedra == EMeshGetRegionCount(mesh),
              "Missing volume quality summary after periodic volume optimization.");
        std::cout << "5. Periodic volume mesh (after optimization): " << quality.tetrahedra
                  << " tetrahedra, minimum mean ratio = " << quality.minimumMeanRatio << '\n';

        // 6. 显式执行包含体网格边界检查的最终周期校验，并在内存中独立交叉复核所有配对映射。
        // 6. Run explicit final periodic validation including volume boundary checks and independently cross-verify every pair in memory.
        if (EMeshValidatePeriodicMatches(mesh, model, true) != 0)
        {
            std::vector<PeriodicMeshError> valErrors;
            EMeshGetPeriodicErrors(mesh, valErrors);
            throw std::runtime_error("EMeshValidatePeriodicMatches failed: " + FormatPeriodicErrors(valErrors));
        }
        VerifyPeriodicMeshMapsInMemory(mesh, currentPairs.size());

        // 7. 使用统一导出接口 EMeshExportMesh 同时写出 Periodic.vtu 与带文件编号对照表的 Periodic.periodic.json。
        // 7. Use the unified EMeshExportMesh entry point to emit both Periodic.vtu and Periodic.periodic.json with file-index lookup tables.
        MeshIOOptions out;
        out.meshPath_           = PathToUtf8(outputDir);
        out.meshName_           = "Periodic";
        out.outVTK_             = true;
        out.vtkOptions_.xml_    = true;
        out.vtkOptions_.binary_ = false;
        // 同时导出 Vertex、Face、Region，确保周期侧车 files[] 中的节点、面与体编号对照表完整非空，且便于在 ParaView 或天枢网格独立桌面软件中查看。
        // Export Vertex, Face, and Region together so rawNodeToFile/rawTriangleToFile/rawTetToFile in the periodic sidecar are all populated, and for inspection in ParaView or TianShuMesh Standalone Desktop Software.
        out.vtkOptions_.meshEleOut_ = {
            EMEntityClassType::Vertex,
            EMEntityClassType::Face,
            EMEntityClassType::Region};
        out.vtkOptions_.meshAttrOut_ = {
            {FaceAttrNames[7], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Face},
            {RegionAttrNames[5], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Region},
            {RegionAttrNames[0], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Region}};
        Check(EMeshExportMesh(mesh, out, PeriodicRequestId) == 0,
              "Unified export of Periodic.vtu and Periodic.periodic.json failed.");

        // 另演示单文件原始索引周期 JSON 导出接口（不含外部格式编号对照表，适合自定义求解器直接读取）。
        // Also demonstrate standalone raw-index periodic JSON export (self-contained format without external-format numbering maps, for direct ingestion by a custom solver).
        const std::string rawPeriodicJson = PathToUtf8(outputDir / L"Periodic_raw.json");
        Check(EMeshExportPeriodicMesh(mesh, rawPeriodicJson) == 0,
              "Standalone periodic JSON export failed.");

        std::cout << "7. Exported:\n"
                  << "   - " << PathToUtf8(outputDir / L"Periodic.vtu") << '\n'
                  << "   - " << PathToUtf8(outputDir / L"Periodic.periodic.json") << " (requestId=" << PeriodicRequestId << ")\n"
                  << "   - " << rawPeriodicJson << '\n';
        result = 0;
    }
    catch (const PeriodicMeshException &e)
    {
        std::cerr << "Periodic Error: " << FormatPeriodicErrors({e.Error()}) << '\n';
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << '\n';
    }
    catch (...)
    {
        std::cerr << "Error: unknown SDK exception.\n";
    }

    // 8. 按逆序释放全部模块与网格对象，先清理并行队列并释放 model，最后终止天枢 ACIS 会话。
    // 8. Release all modules and mesh in reverse order, clean up the parallel queue, delete model, and terminate the TianShu ACIS session last.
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
