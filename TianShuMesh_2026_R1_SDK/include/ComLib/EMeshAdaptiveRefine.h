// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EMeshAdaptiveRefine.h
 * @brief 网格细化。
 * Adaptive mesh refinement.
 * @details 分区目录：
 * Section Table of Contents:
 * - 1. 公共类型、状态码与细化选项定义
 *   1. Public Types, Status Codes, and Refinement Options
 * - 2. 生命周期管理
 *   2. Lifecycle Management
 * - 3. 参数配置与网格导入
 *   3. Parameter Configuration and Mesh Import
 * - 4. 目标尺寸场设置（求解器后验误差接口）
 *   4. Target Size Field Configuration (Posterior Error APIs)
 * - 5. 执行曲面与体网格自适应细化
 *   5. Execute Surface and Volume Adaptive Refinement
 * - 6. 细化请求与执行结果查询
 *   6. Refinement Request and Execution Result Queries
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMLIB_EMESHADAPTIVEREFINE_H_
#define TIANSHUMESH_COMLIB_EMESHADAPTIVEREFINE_H_

#include <array>
#include <map>
#include <string>
#include <vector>

#ifdef EMESHADAPTIVEREFINE_EXPORTS
#define E_MESH_ADAPTIVE_REFINE_API _declspec(dllexport)
#else
#define E_MESH_ADAPTIVE_REFINE_API _declspec(dllimport)
#endif

class EMesh;
class EModel;
class EMeshAttribute;
class EGVertex;
class EGEdge;
class EGFace;
class EGRegion;

class EMeshAdaptiveRefine;

class ComLogger;

// =============================== 1. 公共类型、状态码与细化选项定义 ===============================
// =============================== 1. Public Types, Status Codes, and Refinement Options ===============================

enum class EMeshAdaptiveRefineTargetSizeStatus
{
    Ok,
    InvalidHandle,
    MeshNotImported,
    InvalidCount,
    NullArray,
    UnsupportedSizeField,
    InvalidVertexId,
    DuplicateVertexId,
    InvalidTargetSize,
    AllocationFailed,
    InvalidRegionId,
    DuplicateRegionId
};

enum class EMeshAdaptiveRefineBodyRunStatus
{
    Ok,
    InvalidInput,
    Unsupported,
    Failed
};

enum class EMeshAdaptiveRefineBodyCompletion
{
    NotEvaluated,
    Satisfied,
    Partial,
    GeometryBlocked
};

enum class EMeshAdaptiveRefineBodyStopReason
{
    None,
    InvalidInput,
    UnsupportedDimension,
    NoCandidate,
    RatioBelowStop,
    AllCandidatesInvalid,
    BudgetExceeded,
    SteinerLimitReached,
    ElementLimitReached,
    SchedulerStepLimitReached,
    MaxIterationReached,
    FatalError
};

struct EMeshAdaptiveRefineBodyRunSummary
{
    EMeshAdaptiveRefineBodyRunStatus status = EMeshAdaptiveRefineBodyRunStatus::Failed;
    EMeshAdaptiveRefineBodyCompletion completion = EMeshAdaptiveRefineBodyCompletion::NotEvaluated;
    EMeshAdaptiveRefineBodyStopReason stopReason = EMeshAdaptiveRefineBodyStopReason::None;
    bool validationPassed = false;
    bool topologyChanged = false;
    int remainingOverTargetSegments = 0;
    int remainingOverTargetSubfaces = 0;
    int remainingOverTargetTets = 0;
    // 实际完成网格或原地 Size 提交（含幂等写回），与 completion/topologyChanged 独立。
    // Indicates whether mesh or in-place Size commit actually completed (including idempotent write-back), independent of completion and topologyChanged.
    bool outputCommitted = false;
};

// V1 为独立查询合同，保持既有 BodyRunSummary 的布局与通用候选计数语义。
// V1 is a standalone query contract that preserves the layout and generic candidate-count semantics of BodyRunSummary.
struct EMeshAdaptiveRefineDelaunayCompletionV1
{
    unsigned int schemaVersion = 1;
    bool evaluated = false;
    bool sizeSatisfied = false;
    bool recoverySatisfied = false;
    int remainingSizeSegments = 0;
    int remainingSizeSubfaces = 0;
    int remainingSizeTets = 0;
    int qualityOnlySubfaces = 0;
    int qualityOnlyTets = 0;
    int blockedCandidateTets = 0;
    int unresolvedSizeTets = 0;
    int remainingRecovery = 0;
    int remainingRecoverySegments = 0;
    int remainingRecoverySubfaces = 0;
    int remainingDelaunayViolations = 0;
    int remainingReconciliation = 0;
    int remainingSameFacetRecovery = 0;
    int metricColdMismatches = 0;
    int supportTetAttempts = 0;
    int supportTetAccepted = 0;
    int firstSizeTet = -1;
    double maxSizeRatio = 0.0;
};

struct EMeshAdaptiveRefineOptions
{
    enum class SizeFieldMode
    {
        Auto,
        Attribute,
        Analytic,
        // 仅体细化：显式节点 h，或专用 FEM 红绿单元目标入口。
        // Volume refinement only: explicit vertex h, or dedicated FEM red-green element target entry.
        Vertex
    };

    enum class AnalyticSourceType
    {
        Face,
        Point,
        Line,
        Box,
        Circle,
        Sphere
    };

    enum class BodyRefineMethod
    {
        Delaunay = 0,
        RedGreen = 1,
        // 保留旧枚举名称和数值，实际执行红绿细化。
        // Retains the legacy enumerator name and value while executing red-green refinement.
        Bisection = RedGreen
    };

    enum class SurfaceRefineMethod
    {
        EdgeBisection,
        LongestEdgeBisection
    };

    struct AnalyticSource
    {
        bool enabled = true;
        AnalyticSourceType type = AnalyticSourceType::Point;

        int faceID = -1;

        std::array<double, 3> point = {0.0, 0.0, 0.0};
        std::array<double, 3> start = {0.0, 0.0, 0.0};
        std::array<double, 3> end = {0.0, 0.0, 0.0};
        std::array<double, 3> boxMin = {0.0, 0.0, 0.0};
        std::array<double, 3> boxMax = {0.0, 0.0, 0.0};

        double refineSize = 0.0;
        double innerRadius = 0.0;
        double outerRadius = 0.0;
        double radius = 0.0;
        double transitionWidth = 0.0;
        bool smoothTransition = true;
    };

    EMeshAttribute *pEMeshAttribute = nullptr;
    SizeFieldMode sizeFieldMode = SizeFieldMode::Analytic;
    BodyRefineMethod bodyRefineMethod = BodyRefineMethod::RedGreen;
    SurfaceRefineMethod surfaceRefineMethod = SurfaceRefineMethod::EdgeBisection;

    double analyticFallbackSize = 1.0;
    bool syncTargetSizeToEMVertex = true;
    std::vector<AnalyticSource> analyticSources;

    // 预算统一为 -1 不限、0 零预算、正数有限；不以最大整数代替不限。
    // Budgets uniformly use -1 for unlimited, 0 for zero budget, and positive values for finite limits; do not use maximum integer values to represent unlimited.
    int maxIterations = -1;
    // 曲面按新增 face、体按新增 vertex 扣费，保留现有计量。
    // Charged per newly added face for surface refinement and per newly added vertex for volume refinement, preserving existing accounting.
    int maxNewElements = -1;
    int maxSplitsPerIteration = -1;
    int cdtrefine = 7;
    int nobisect = 0;
    // -1 表示不限制，0 表示禁止新增点，正数表示剩余新增点预算。
    // -1 means unlimited, 0 forbids inserting new vertices, and positive values specify the remaining new-vertex budget.
    int steinerleft = -1;
    // 正数限制 live tet 总数；0 表示不使用显式上限。
    // Positive values cap the total number of live tetrahedra; 0 disables any explicit upper limit.
    int elemLimit = 0;
    // 额外增长比例；1.35 表示最多增长 135%，最终约为初始值的 235%。
    // Additional growth ratio limit; 1.35 allows up to 135% growth, yielding approximately 235% of the initial count.
    double elementGrowthRatioLimit = 0.0;
    double subfaceMinRatio = 2.0;
    double bodyTetRadiusEdgeRatioLimit = 2.0;
    double bodyTetMinDihedralDeg = 3.5;
    double splitRatio = 1.25;
    double stopRatio = 1.0;
    bool allowBoundarySplit = true;
    bool restrictToSelectedRegion = true;
    int activeRing = 1;
    bool enableClosure = true;
    bool enableFlip = false;
    // 已废弃并被忽略；仅保留用于 ABI 兼容占位。
    // Deprecated and ignored; retained only as an ABI compatibility slot.
    bool strictTetGenRecovery = false;
    bool enableSmoothing = false;
    bool enableDiagnostics = true;

    std::map<int, EGVertex *> pEGVertexMap;
    std::map<int, EGEdge *> pEGEdgeMap;
    std::map<int, EGFace *> pEGFaceMap;
    std::map<int, EGRegion *> pEGRegionMap;
};

// =============================== 2. 生命周期管理 ===============================
// =============================== 2. Lifecycle Management ===============================

/**
 * @brief 创建后验自适应细化对象，并绑定日志记录器。
 * Create an a posteriori adaptive mesh refinement object and bind the logger.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API EMeshAdaptiveRefine *EMeshAdaptiveRefineNew(ComLogger *pLogger);

/**
 * @brief 释放自适应网格细化器。
 * Release the adaptive mesh refiner.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineDelete(EMeshAdaptiveRefine *&pEMeshAdaptiveRefine);

// =============================== 3. 参数配置与网格导入 ===============================
// =============================== 3. Parameter Configuration and Mesh Import ===============================

/**
 * @brief 设置自适应参数。
 * Set adaptive refinement parameters.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineSetParameters(EMeshAdaptiveRefine *pEMeshAdaptiveRefine, const EMeshAdaptiveRefineOptions &options);

/**
 * @brief 导入 EMesh。
 * Import an EMesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineImportEMesh(EMeshAdaptiveRefine *pEMeshAdaptiveRefine, EMesh *pEMesh);

// =============================== 4. 目标尺寸场设置（求解器后验误差接口） ===============================
// =============================== 4. Target Size Field Configuration (Posterior Error APIs) ===============================

/**
 * @brief 按本轮原始节点容器的零基索引，全量设置节点目标尺寸。
 * Set target sizes for all vertices by zero-based indices into the current round's raw vertex container.
 * @details
 * - 输入：vertexIds[i] 对应 targetSizes[i]；不是 UserID 或完整实体快照编号。
 * Input: vertexIds[i] corresponds to targetSizes[i]; these are neither UserIDs nor full entity snapshot indices.
 * - h 必须有限且大于零，单位与网格坐标一致；不换算、不截断、不接受零占位。
 * Each target size h must be finite and strictly positive in the same units as mesh coordinates; no unit conversion, clamping, or zero placeholder is accepted.
 * - 非空批次的两个数组均须至少含 count 个可读元素，接口无法检测实际分配长度。
 * For a non-empty batch, both arrays must have at least count readable elements; the API cannot detect actual allocated lengths.
 * - 数组在调用期间有效且不可并发修改，返回后可释放；接口不保存数组指针。
 * The arrays must remain valid and free of concurrent modification during the call and may be freed after return; the API does not retain array pointers.
 * - 前提：先导入网格、设置参数，再写尺寸、运行细化。网格须存活，相关操作须串行。
 * Precondition: import the mesh and set parameters before writing sizes and running refinement. The mesh must remain alive and related operations must be serialized.
 * - setter 仅提交数据，不切换尺寸模式；体细化须显式设置 sizeFieldMode = Vertex。
 * This setter only submits data and does not switch the size field mode; volume refinement requires explicitly setting sizeFieldMode = Vertex.
 * - Vertex 仅使用节点 Size 及插值，不混入属性场、解析源、fallback 或解析选区。
 * Vertex mode uses only vertex Size values and interpolation, without mixing attribute fields, analytic sources, fallback sizes, or analytic selections.
 * - Vertex 每次运行严格验证全部 Size；未成功全量提交或存在无效值时报错，不兜底。
 * Each Vertex-mode run strictly validates all Size values; if a full batch was not committed or any invalid value exists, an error is reported with no fallback.
 * - 设置参数保留已提交状态；重新导入、其他模式体细化成功提交或运行其他模式曲面细化后须重交。
 * Setting parameters preserves the committed state; resubmission is required after re-importing, after a successful commit of volume refinement in another mode, or after running surface refinement in another mode.
 * - Vertex 成功细化后的新节点尺寸可用于下轮；曲面入口不支持 Vertex，拒绝执行并记录日志。
 * Target sizes of newly created vertices after a successful Vertex refinement remain usable for the next round; surface entry points do not support Vertex mode, refusing execution and logging an error.
 * - 不提供连续外部尺寸场，不保证精确达到 h，不执行粗化。
 * No continuous external sizing field is provided, exact attainment of h is not guaranteed, and coarsening is not performed.
 * @return 先检查对象、导入状态和数量；非零 count 必须等于原始节点总数，否则返回 InvalidCount。
 * Checks handle, import state, and count first; any non-zero count must equal the total raw vertex count, otherwise returns InvalidCount.
 * - count==0 为成功空操作，允许空数组，不检查尺寸模式，不使旧运行结果失效。
 * count == 0 is a successful no-op that allows null arrays, does not check the sizing mode, and does not invalidate previous run results.
 * - 非空批次空指针返回 NullArray；旧 UnsupportedSizeField 枚举值保留，不再用于此接口。
 * A null array pointer in a non-empty batch returns NullArray; the legacy UnsupportedSizeField enumerator is retained for compatibility and no longer returned here.
 * - 越界、重复 ID（即使 h 相同）、无效 h 分别返回对应错误；准备分配失败返回 AllocationFailed。整批验证后才写入，坐标、拓扑及已有快照不变。
 * Out-of-range IDs, duplicate IDs (even with identical h), and invalid h return their respective error codes; preparation allocation failure returns AllocationFailed. Writes happen only after full-batch validation, leaving coordinates, topology, and existing snapshots unchanged.
 * - 失败保留原尺寸及旧体细化结果；非空成功使旧结果失效，即使 h 与原值相同。
 * Failures preserve previous sizes and prior volume refinement results; any non-empty success invalidates prior results even if all h values are unchanged.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API EMeshAdaptiveRefineTargetSizeStatus EMeshAdaptiveRefineSetVertexTargetSizes(
    EMeshAdaptiveRefine *refiner,
    const int *vertexIds,
    const double *targetSizes,
    int count);

/**
 * @brief 为 FEM 红绿体细化全量提交本轮完整节点目标场 H。
 * Submit the complete round vertex target field H for FEM red-green volume refinement.
 * @details
 * - 仅接受 Vertex 尺寸模式和 RedGreen 方法，count 必须为正且等于当前节点数。
 * Accepts only Vertex sizing mode with the RedGreen method; count must be positive and equal to the current vertex count.
 * - H 已由调用方合并本轮背景和请求，须有限且为正；按原始节点零基索引提交。
 * H merges background and requested sizes from the caller, must be finite and positive, and is indexed by zero-based raw vertex IDs.
 * - 整批校验后写入节点 Size，失败保留先前尺寸、模式标记及运行结果；本轮冻结输入场。
 * Writes vertex sizes only after full-batch validation, preserving prior state on failure and freezing the input field for the round.
 * - 实际四面体六边均长严格大于该场重心目标时主动请求细化；CAD 投影后保留原场及材料侧查询语义。
 * Actively refines tetrahedra whose mean six-edge length strictly exceeds the centroid target; retains field and material-side semantics after CAD projection.
 * - 不改变通用节点 setter 或 Delaunay 合同；成功体细化提交后须为下一轮 FEM 重新提交。
 * Does not alter the generic vertex setter or Delaunay contract; resubmit for the next FEM round after a successful commit.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API EMeshAdaptiveRefineTargetSizeStatus EMeshAdaptiveRefineSetRedGreenFEMVertexSizes(
    EMeshAdaptiveRefine *refiner, const int *vertexIds, const double *targetSizes, int count);

/**
 * @brief 为 FEM 红绿体细化提交本轮稀疏体单元标记及其目标尺寸。
 * Submit sparse volume element tags and target sizes for the current FEM red-green refinement round.
 * @details
 * - 仅接受 Vertex 尺寸模式和 RedGreen 方法；regionIds 使用当前原始体容器的零基索引。
 * Accepts only Vertex sizing mode with the RedGreen method; regionIds use zero-based indices into the raw region container.
 * - 每个目标须有限且大于零，体单元须有效且索引不可重复；未列出的体单元不主动细化。
 * Each target must be finite and strictly positive with valid unique region IDs; unlisted regions are not actively refined.
 * - 显式标记单元先红分裂一次，其红后代再以该单元目标比较实际六边均长；未标记单元仅参与必要共形闭包。
 * Explicitly tagged elements undergo an initial red split and their red descendants compare mean edge length against the target; untagged elements only participate in conformal closure.
 * - 跨轮绿家族保留逻辑父关系；任一绿子收到本轮标记时整父转红，以家族当前正请求最小值作为父目标。
 * Green families retain logical parent links across rounds; tagging any green child promotes the parent to red using the minimum positive family request.
 * - count==0 提交全未标记的新批次，允许空数组；接口复制输入数组，失败保留旧批次、模式及运行结果。
 * count == 0 submits an empty untagged batch (null arrays allowed); inputs are copied and failures preserve prior batch, mode, and results.
 * - 成功体事务提交即消费该批次，下一轮须重新提交；数组在调用期间有效且不可并发修改。
 * A committed volume transaction consumes the batch so the next round must resubmit; arrays must remain valid and unmodified during the call.
 * @return 体索引越界或无效返回 InvalidRegionId，重复返回 DuplicateRegionId。
 * Returns InvalidRegionId for out-of-range or invalid region IDs, and DuplicateRegionId for duplicates.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API EMeshAdaptiveRefineTargetSizeStatus EMeshAdaptiveRefineSetRedGreenFEMElementSizes(
    EMeshAdaptiveRefine *refiner, const int *regionIds, const double *targets, int count);

/**
 * @brief 为 Delaunay 体细化提交各原始节点的背景尺寸与 FEM 请求。
 * Submit per-vertex background sizes and FEM refinement requests for Delaunay volume refinement.
 * @details
 * - 背景尺寸须有限且为正，请求须有限且非负（0 表示该节点不产生细化请求）；要求 Vertex 模式与 Delaunay 方法。
 * Background sizes must be finite and positive, requests finite and non-negative (0 means no request); requires Vertex mode and Delaunay method.
 * - 整批按原始节点零基索引提交且 count 等于当前原始节点数；失败保留先前输入与运行结果，事务验证通过后才写入。
 * Submitted as a full zero-based raw-vertex batch where count equals the current raw vertex count; failures preserve prior state and writes occur only after transaction validation.
 * - 本轮完整目标为 min(背景, 正请求)，输入在整轮内冻结且不沿边传播或与上轮合并；仅由尺寸超标及必要恢复驱动加点。
 * Effective round target is min(background, positive request), frozen for the round without edge propagation or cross-round merging; insertion is driven only by size violations and required recovery.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API EMeshAdaptiveRefineTargetSizeStatus EMeshAdaptiveRefineSetDelaunayFEMVertexSizes(
    EMeshAdaptiveRefine *refiner, const int *vertexIds, const double *backgroundSizes,
    const double *requests, int count);

/**
 * @brief 为 Delaunay 体细化全量提交背景尺寸和本轮后验加密请求。
 * Submit full-mesh background sizes and a posteriori refinement requests for Delaunay volume refinement.
 * @details
 * - 先导入网格再设置 Delaunay 与 Vertex 模式；数组按 vertexIds 零基节点索引对应，单位与网格一致。
 * Import the mesh and configure Delaunay and Vertex mode first; arrays correspond to zero-based vertexIds in mesh coordinate units.
 * - backgroundSizes 须有限且大于零，requestedSizes 须有限且非负（零表示无加密请求），非空批次须覆盖所有原始顶点。
 * backgroundSizes must be finite and positive, requestedSizes finite and non-negative (0 means no request), and non-empty batches must cover all raw vertices.
 * - 空批次为成功空操作，失败保留原状态；续算可沿用当前批次，完成后下一轮须重新提交。
 * An empty batch is a successful no-op and failures preserve prior state; continuation reuses the batch while the next round requires resubmission.
 * @author 大型电磁工业软件教育部重点实验室
 */
extern "C" E_MESH_ADAPTIVE_REFINE_API EMeshAdaptiveRefineTargetSizeStatus EMeshAdaptiveRefineSetPosteriorVertexTargets(
    EMeshAdaptiveRefine *refiner,
    const int *vertexIds,
    const double *backgroundSizes,
    const double *requestedSizes,
    int count);

// =============================== 5. 执行曲面与体网格自适应细化 ===============================
// =============================== 5. Execute Surface and Volume Adaptive Refinement ===============================

/**
 * @brief 执行曲面自适应细化。
 * Execute adaptive surface mesh refinement.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineRunSurface(EMeshAdaptiveRefine *pEMeshAdaptiveRefine);

/**
 * @brief 执行体自适应细化。
 * Execute adaptive volume mesh refinement.
 * @details
 * - 合同：失败保留 Run 开始时的原始拓扑与 Size（包括此前 setter 写入的尺寸）。
 * Contract: on failure, the original topology and Size values present at the start of Run (including sizes previously written via the setter) are preserved.
 * - Ok + Partial/GeometryBlocked 在输出验证通过后也提交，不表示目标满足。
 * Ok with Partial or GeometryBlocked is also committed once output validation passes and does not imply that sizing targets are fully satisfied.
 * - topologyChanged=true 时旧完整实体快照失效，调用方须重新 BuildAllMeshEntities。
 * When topologyChanged is true, prior full-entity snapshots become invalid and the caller must call BuildAllMeshEntities again.
 * - 无净网格变化时仅原地写回 Size，保留容器、完整实体指针、专用索引与用户 ID。
 * When there is no net mesh change, only Size values are written back in place, preserving containers, full-entity pointers, specialized indices, and user IDs.
 * - 网格变化时保证顶点连接、体邻接和显式边/面的体归属；专用索引清空待重建。
 * When the mesh changes, vertex connectivity, volume adjacency, and volume ownership of explicit edges/faces are guaranteed; specialized indices are cleared for rebuilding.
 * - 三个体细化入口均遵循此合同；网格和 refiner 操作须串行。
 * All three volume refinement entry points follow this contract; operations on the mesh and refiner must be serialized.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineRunBody(EMeshAdaptiveRefine *pEMeshAdaptiveRefine);

/**
 * @brief 执行 Delaunay 体自适应细化。
 * Execute Delaunay adaptive volume mesh refinement.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineRunBodyDelaunay(EMeshAdaptiveRefine *pEMeshAdaptiveRefine);

/**
 * @brief 执行由尺寸场驱动的红绿体自适应细化。
 * Execute size-field-driven red-green adaptive volume mesh refinement.
 * @details 四面体平均边长超过目标尺寸时标记为红细化。
 * Tetrahedra whose average edge length exceeds the target size are marked for red refinement.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineRunBodyRedGreen(EMeshAdaptiveRefine *pEMeshAdaptiveRefine);

/**
 * @brief 兼容旧版二分入口，执行红绿体自适应细化。
 * Legacy bisection entry point kept for compatibility; executes red-green adaptive volume mesh refinement.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API void EMeshAdaptiveRefineRunBodyBisection(EMeshAdaptiveRefine *pEMeshAdaptiveRefine);

// =============================== 6. 细化请求与执行结果查询 ===============================
// =============================== 6. Refinement Request and Execution Result Queries ===============================

/**
 * @brief 读取最近一次已提交的 Delaunay 后验请求，按输出网格原始节点的零基索引排列。
 * Read the most recently submitted Delaunay a posteriori requests ordered by zero-based raw vertex indices of the output mesh.
 * @details
 * - 输出保留存活原始节点的请求，新节点的请求为 0；有效的部分细化也提供该结果，支持 FEM 或后验入口提交的批次。
 * Retains requests of surviving original vertices with 0 for new vertices; available for valid partial refinement from either FEM or posterior entry points.
 * - 失败时返回 false 并保留调用方的 requests。
 * Returns false on failure while preserving the caller's requests vector.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API bool EMeshAdaptiveRefineGetLastDelaunayFEMVertexRequests(
    EMeshAdaptiveRefine *refiner, std::vector<double> &requests);

/**
 * @brief 查询最近一次体自适应细化结果。
 * Query the result of the most recent adaptive volume mesh refinement run.
 * @return 存在最近一次体细化调用的结果时返回 true，包括失败结果。
 * Returns true if a result from the most recent volume refinement call exists, including failed runs.
 * @details
 * - status 判断执行，completion 判断目标，outputCommitted 判断实际写回。
 * status indicates execution outcome, completion indicates target satisfaction, and outputCommitted indicates whether output was actually committed.
 * - 提交前异常记录 Failed/FatalError，极端内存不足时 message 可能为空。
 * Exceptions prior to commit are recorded as Failed/FatalError; under extreme out-of-memory conditions, message may be empty.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API bool EMeshAdaptiveRefineGetLastBodyRunResult(
    EMeshAdaptiveRefine *pEMeshAdaptiveRefine,
    EMeshAdaptiveRefineBodyRunSummary &summary,
    std::string &message);

/**
 * @brief 查询最近一次节点尺寸 Delaunay 体细化的独立尺寸、质量与恢复审计。
 * Query the standalone size, quality, and recovery audit of the most recent vertex-sized Delaunay volume refinement run.
 * @details 仅 Vertex 节点尺寸/后验请求模式提供本明细；解析及属性场仍使用原通用 summary。既有 summary 的 remainingOverTargetTets 仍保留通用尺寸/质量候选语义。
 * Provided only for Vertex sizing / posterior request modes; analytic and attribute fields continue using the generic summary, and remainingOverTargetTets keeps its generic candidate semantics.
 * @param detailBytes 须等于 sizeof(EMeshAdaptiveRefineDelaunayCompletionV1)，不匹配时不写 details。
 * Must equal sizeof(EMeshAdaptiveRefineDelaunayCompletionV1); details is left untouched on mismatch.
 * @param blockers 返回尺寸残差对应的体编号、四顶点、尺寸比例及阻塞原因。
 * Returns region IDs, four vertices, size ratios, and blocking reasons for remaining size residuals.
 * @return 成功取得已评估审计时为 true；本轮失败或未评估时为 false 并清空明细。
 * Returns true when an evaluated audit is retrieved; returns false and clears details when failed or not evaluated.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_ADAPTIVE_REFINE_API bool EMeshAdaptiveRefineGetLastDelaunayCompletionV1(
    EMeshAdaptiveRefine *refiner, EMeshAdaptiveRefineDelaunayCompletionV1 &details,
    unsigned int detailBytes, std::string &blockers);

#endif // TIANSHUMESH_COMLIB_EMESHADAPTIVEREFINE_H_
