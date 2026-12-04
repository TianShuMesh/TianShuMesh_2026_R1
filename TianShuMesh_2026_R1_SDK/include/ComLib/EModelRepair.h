// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EModelRepair.h
 * @brief 模型修复。
 * Geometric model inspection and repair.
 * @details 分区目录：
 * Section Table of Contents:
 * - 1. 公共类型、回调与交付结果定义
 *   1. Public Types, Callbacks, and Delivery Results
 * - 2. 生命周期、配置与交付模型释放
 *   2. Lifecycle, Configuration, and Delivered Model Release
 * - 3. 统一模型检测与自动修复入口
 *   3. Unified Model Inspection and Automatic Repair Entry Points
 * - 4. 分类检测与修复接口（按修复域分组）
 *   4. Category-Specific Inspection and Repair APIs
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMLIB_EMODELREPAIR_H_
#define TIANSHUMESH_COMLIB_EMODELREPAIR_H_

#ifdef EMODELREPAIR_EXPORTS
#define E_Model_Repair_API _declspec(dllexport)
#else
#define E_Model_Repair_API _declspec(dllimport)
#endif

#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <vector>
#include "ComConstants.h"

class ENTITY;
class ENTITY_LIST;

namespace EMRPublic {
class EMRRepairer;

// =============================== 1. 公共类型、回调与交付结果定义 ===============================
// =============================== 1. Public Types, Callbacks, and Delivery Results ===============================

/**
 * @brief 判断未提供对应模块细分配置时，通用修复请求能否按功能名执行。
 * Determine whether a generic repair request can run by function name when no module-specific sub-configuration is provided.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline constexpr bool EMRSupportsNamedRepairFunction(EMRFunction function) noexcept
{
    switch (function)
    {
    case EMRFunction::EMRBoundaryStitch:
    case EMRFunction::EMRConnectivity:
    case EMRFunction::EMRTopologyCleanup:
    case EMRFunction::EMRTopologyRebuild:
    case EMRFunction::EMRTIntersection:
    case EMRFunction::EMRXIntersection:
    case EMRFunction::EMRSelfIntersection:
    case EMRFunction::EMRGeometryRebuild:
    case EMRFunction::EMRGeometrySimplify:
    case EMRFunction::EMRParameterRepair:
    case EMRFunction::EMRTolerization:
        return true;
    default:
        return false;
    }
}

enum class EMRStatus
{
    EMRCompleted,
    EMRPartial,
    EMRFailed,
    EMRCancelled
};

enum class EMRConclusion
{
    EMRNoAbnormalityFound,
    EMRAbnormalityFound,
    EMRUndetermined
};

struct EMRModelInput
{
    // 待检测或修复的模型根实体列表。
    // List of root model entities to inspect or repair.
    ENTITY_LIST &roots;
    // 本次处理的选区，空列表表示处理全部根实体。
    // Selection scope for this operation; an empty list processes all root entities.
    std::vector<ENTITY *> selection;
    // 每模型单位对应的毫米数。带交付的自动修复也接受 SAT 的未知单位 -1。
    // Millimetres per model unit. Automatic repair with delivery also accepts -1 for an unknown SAT unit.
    double millimetresPerModelUnit = 1.0;
};

struct EMRCallbacks
{
    // 返回 true 请求取消，在检测或修复的检查点读取。
    // Return true to request cancellation; polled at inspection or repair checkpoints.
    std::function<bool()> cancelled;
    // 检测时为检查项目数，修复时为实际执行步骤数。
    // Number of checked items during inspection, or number of executed steps during repair.
    std::function<void(std::size_t)> progress;
};

// 修复过程中同步发送文本诊断，包括步骤、预算停止及失败原因。诊断回调的异常会被隔离。
// Synchronously emits text diagnostics during repair, including steps, budget stops, and failure reasons. Exceptions thrown by the diagnostic callback are isolated.
using EMRDiagnosticCallback = std::function<void(const std::string &)>;

/**
 * @brief 配置指定功能的模型检测或修复请求。
 * Configure a model inspection or repair request for specified functions.
 * @details
 * - budgets 中的 detection、target、movement、entityTolerance 采用模型长度，parameter 采用源参数单位。
 * In budgets, detection, target, movement, and entityTolerance use model length units, while parameter uses source parameter units.
 * - 五项数值预算负值继承服务当前设置，0 表示明确的零预算。
 * Negative values for the five numeric budgets inherit the service's current settings, while 0 specifies an explicit zero budget.
 * - maximumAttempts 限制整次修复的模块尝试数，maximumSeconds 限制总秒数；未填写时继承服务设置与预设。
 * maximumAttempts caps total module attempts for the entire repair and maximumSeconds caps total elapsed seconds; when unset, service settings and presets are inherited.
 * - configuration 仅覆盖已填写的模块；未填写模块使用服务当前配置，服务也未配置时使用原有预设。
 * configuration overrides only populated modules; unpopulated modules use the service's current configuration, falling back to built-in presets if unconfigured.
 * - 从旧接口迁移时，将 options 中的连接请求改用 configuration.connectivity，使用配套的新头文件、导入库与 DLL 重新编译和链接。
 * When migrating from legacy APIs, move connectivity requests from options to configuration.connectivity and rebuild and relink against the matching new headers, import libraries, and DLLs.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRRequest
{
    // 功能选择；-1 模式为空时采用模式 3 的默认配置，分类接口为空时选择本分类可用功能。
    // Selected functions; in mode -1 an empty list uses mode 3 defaults, and in category APIs an empty list selects all available functions in that category.
    std::vector<EMRFunction> functions;
    // 算法数值预算，以及修复请求的总尝试数和总耗时限额。
    // Algorithmic numeric budgets, plus overall attempt and elapsed-time limits for the repair request.
    EMRBudgets budgets;
    // 本次请求的取消判断与进度回调。
    // Cancellation check and progress callback for this request.
    EMRCallbacks callbacks;
    // 当前统一配置中本次负责模块的操作及参数。
    // Operations and parameters for the active modules within the unified configuration.
    EMRRepairConfiguration configuration;
};

struct EMRAutomaticOptions
{
    // 当前模块配置快照，固定模式与自定义模式共用。
    // Snapshot of current module configurations, shared by both preset modes and custom mode.
    EMRRepairConfiguration configuration;
    // -1 自定义，1 稳定，2 增强，3 激进，默认 3。
    // -1 for custom, 1 for stable, 2 for enhanced, 3 for aggressive; defaults to 3.
    int mode = 3;
    // mode=-1 时使用其中的功能、模块配置和预算。
    // Functions, module configurations, and budgets used when mode == -1.
    EMRRequest custom;
    // mode=1、2、3 时提供预算覆盖项。
    // Budget overrides applied when mode is 1, 2, or 3.
    EMRBudgets budgets;
    // 自动修复使用此处回调，mode=-1 时也以此处为准。
    // Callbacks used by automatic repair; also authoritative when mode == -1.
    EMRCallbacks callbacks;
};

struct EMRCounts
{
    std::size_t vertices = 0, edges = 0, coedges = 0, faces = 0, shells = 0, bodies = 0;
};

struct EMRInspectionResult
{
    EMRStatus status = EMRStatus::EMRFailed;
    EMRConclusion conclusion = EMRConclusion::EMRUndetermined;
};

struct EMRRepairResult
{
    // 完成、部分完成、失败或取消。
    // Completed, partial, failed, or cancelled.
    EMRStatus status = EMRStatus::EMRFailed;
    // 是否已生成并交付输出模型。
    // Whether an output model has been produced and delivered.
    bool delivered = false;
    // 修复前后顶点、边、有向边、面、壳和体的数量。
    // Counts of vertices, edges, coedges, faces, shells, and bodies before and after repair.
    EMRCounts before, after;
};

enum class EMRReferenceStatus
{
    // 存在一个同类后继，且其他已登记源实体不共享该后继。
    // Exactly one successor of the same type exists and is not shared by any other registered source entity.
    EMRUnique,
    // 已接收变更中没有该源实体的存活后继。
    // No surviving successor of this source entity exists among accepted changes.
    EMRRemoved,
    // 后继分裂、合并、类型改变或超出交付范围。
    // Successor was split, merged, changed type, or lies outside the delivery scope.
    EMRAmbiguous
};

struct EMRDeliveredReference
{
    EMRReferenceStatus status = EMRReferenceStatus::EMRAmbiguous;
    // 仅 EMRUnique 有值，指针由交付模型持有。
    // Non-null only for EMRUnique; pointer is owned by the delivered model.
    ENTITY *entity = nullptr;
};

struct EMRRepairDelivery
{
    EMRRepairResult repair;
    // 仅在交付时与输入按位置对应。
    // Positionally aligned with input references only when a model is delivered.
    std::vector<EMRDeliveredReference> references;
    // 交付范围内有证据的净几何、拓扑、参数或容差变更记录数。
    // Count of evidenced net geometric, topological, parametric, or tolerance change records within the delivery scope.
    std::size_t acceptedChanges = 0;
    // 上述记录中有明确证据的非参数几何或拓扑变更数。
    // Count of clearly evidenced non-parametric geometric or topological changes among the records above.
    std::size_t acceptedNonParameterChanges = 0;
    bool workAllowanceStopped = false;
};

// =============================== 2. 生命周期、配置与交付模型释放 ===============================
// =============================== 2. Lifecycle, Configuration, and Delivered Model Release ===============================

/**
 * @brief 创建 EMR 检测与修复服务，关联当前已启动的 ACIS 会话。
 * Create an EMR inspection and repair service associated with the currently active ACIS session.
 * @details
 * - 创建的服务用于后续模型检测、指定功能修复及预设模式自动修复。
 * The created service is used for subsequent model inspection, targeted function repair, and preset-mode automatic repair.
 * - 配置说明：该接口创建服务实例，不读取修复模式；模式、功能和预算由后续请求传入。
 * Configuration note: this API creates the service instance without reading a repair mode; mode, functions, and budgets are supplied by subsequent requests.
 * @return EMR 服务指针；初始化失败返回 nullptr。
 * Pointer to the EMR service, or nullptr if initialization fails.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairer *EMRCreateRepairer();

/**
 * @brief 销毁 EMR 检测与修复服务，释放服务运行上下文，并将传入服务指针置空。
 * Destroy the EMR inspection and repair service, release its runtime context, and set the passed pointer to null.
 * @details 参数说明：传入 EMRCreateRepairer 创建的服务指针，销毁后置为 nullptr。
 * Parameter note: pass a service pointer created by EMRCreateRepairer; it is reset to nullptr after destruction.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API void EMRDestroyRepairer(EMRRepairer *&);

/**
 * @brief 在同一服务实例发起检测或修复前更新统一配置，供后续请求读取模块开关、数值和总预算。
 * Update the unified configuration on a service instance prior to issuing inspection or repair requests so subsequent calls read updated module switches, parameters, and global budgets.
 * @param settings 已解析的模型修复设置，函数返回前复制到服务实例。
 * Parsed model repair settings, copied into the service instance before the function returns.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API void EMRSetRepairConfiguration(EMRRepairer &, const ModelRepairOptions &settings);

/**
 * @brief 调用 ACIS 删除 model 列表中的模型实体，删除成功后清空实体列表。
 * Invoke ACIS to delete entities in the model list and clear the list upon success.
 * @details
 * - 空列表直接完成；删除失败时保留列表，供调用方继续处理。
 * An empty list completes immediately; on deletion failure, the list is preserved for the caller to handle.
 * - 参数说明：model 为待释放的模型实体列表，该接口不读取修复配置。
 * Parameter note: model is the list of model entities to release; this API does not read repair configurations.
 * @return EMRCompleted 表示释放完成，EMRFailed 表示内核删除失败。
 * Returns EMRCompleted on successful release, or EMRFailed if kernel deletion fails.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRStatus EMRReleaseModel(ENTITY_LIST &);

// =============================== 3. 统一模型检测与自动修复入口 ===============================
// =============================== 3. Unified Model Inspection and Automatic Repair Entry Points ===============================

/**
 * @brief 按照 request.functions 选择模型检查项目，并汇总执行状态与异常判定。
 * Select model inspection items according to request.functions and summarize execution status and abnormality conclusions.
 * @details
 * - 未提供 inspection 模块配置且 functions 为空时执行内核结构检查；检测范围由模型根实体与 selection 确定。
 * When no inspection module configuration is provided and functions is empty, kernel structural checks are executed; inspection scope is determined by root entities and selection.
 * - budgets 提供本次检测使用的预算参数，callbacks 接收检测进度并响应取消请求。
 * budgets provides budget parameters for this inspection, and callbacks receives progress updates and handles cancellation requests.
 * - 配置说明：configuration.inspection 选择检查项目、具体阈值与计算额度，未配置时由 functions 选择检查分类。
 * Configuration note: configuration.inspection selects inspection items, specific thresholds, and computation quotas; when unconfigured, functions selects inspection categories.
 * - maximumAttempts、maximumSeconds 用于修复调度；本检测入口使用 cancelled 与 progress 回调。
 * maximumAttempts and maximumSeconds apply to repair scheduling; this inspection entry point uses the cancelled and progress callbacks.
 * @return EMRInspectionResult，包含执行状态及发现异常、未发现异常或无法确定的结论。
 * EMRInspectionResult containing execution status and a conclusion of abnormality found, no abnormality found, or undetermined.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRInspectionResult EMRInspectModel(EMRRepairer &, const EMRModelInput &, const EMRRequest &);

/**
 * @brief 按照 request.functions 构建指定功能的统一修复配方，并执行对应修复步骤。
 * Build a unified repair recipe for the functions specified in request.functions and execute the corresponding repair steps.
 * @details
 * - budgets 控制修复预算，configuration 提供模块操作及数值参数，callbacks 接收进度并响应取消请求。
 * budgets controls repair budgets, configuration supplies module operations and numeric parameters, and callbacks receives progress and responds to cancellation requests.
 * - 修复模型写入 output，同时统计处理前后的顶点、边、有向边、面、壳和体数量。
 * The repaired model is written to output while recording vertex, edge, coedge, face, shell, and body counts before and after processing.
 * - 配置说明：request.functions 指定要执行的功能，执行顺序由统一调度确定。
 * Configuration note: request.functions specifies which functions to execute, while execution order is determined by the unified scheduler.
 * - request.budgets 包含五项算法预算和总尝试数、总秒数；各字段单位见 EMRRequest 说明。
 * request.budgets contains the five numeric algorithm budgets plus overall attempt and elapsed-time limits; see EMRRequest for field units.
 * - request.configuration 覆盖对应模块的操作列表；操作开关、算法分支和数值均按当前配置传入。
 * request.configuration overrides the operation list of matching modules; operation toggles, algorithm branches, and numeric values are passed per the current configuration.
 * @return EMRRepairResult，包含执行状态、模型交付标记及修复前后实体数量。
 * EMRRepairResult containing execution status, delivery flag, and entity counts before and after repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRRepairModel(EMRRepairer &, const EMRModelInput &, const EMRRequest &, ENTITY_LIST &output);

/**
 * @brief 按照 mode 选择自动修复流程：-1 使用 custom 请求，1、2、3 使用对应固定预设。
 * Select the automatic repair pipeline according to mode: -1 uses the custom request, while 1, 2, and 3 use their corresponding fixed presets.
 * @details
 * - 固定预设使用 budgets 中的预算覆盖项，callbacks 接收进度并响应取消请求。
 * Fixed presets apply budget overrides from budgets, and callbacks receives progress updates and handles cancellation requests.
 * - 修复模型写入 output，并返回模型交付状态和处理前后实体数量。
 * The repaired model is written to output, returning the delivery flag and entity counts before and after processing.
 * - 配置说明：options.mode=-1 使用 custom.functions、custom.configuration 与 custom.budgets。
 * Configuration note: options.mode == -1 uses custom.functions, custom.configuration, and custom.budgets.
 * - custom.functions 为空时采用模式 3 的实际默认配置，再应用对应模块配置。
 * When custom.functions is empty, the effective defaults of mode 3 are adopted before applying module configurations.
 * - mode=1、2、3 使用固定预设及 options.budgets，options.configuration 覆盖固定预设中对应模块的操作。
 * Modes 1, 2, and 3 use fixed presets with options.budgets, while options.configuration overrides matching module operations in the preset.
 * - options.callbacks 统一接收进度与取消请求；未覆盖的模块继续使用对应模式的预设。
 * options.callbacks uniformly receives progress and cancellation requests; non-overridden modules retain their mode presets.
 * - 未设置 maximumAttempts 时，模式 1、2 的默认尝试上限分别为 256、1024，模式 3 默认不设该上限。
 * When maximumAttempts is unset, default attempt limits are 256 for mode 1, 1024 for mode 2, and unlimited for mode 3.
 * - maximumSeconds 未设置时使用预设耗时策略；显式填写的时间与尝试限额覆盖对应预设值。
 * When maximumSeconds is unset, the preset time policy applies; explicitly specified time and attempt limits override preset values.
 * @return EMRRepairResult，包含执行状态、模型交付标记及修复前后实体数量。
 * EMRRepairResult containing execution status, delivery flag, and entity counts before and after repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRAutoRepairModel(EMRRepairer &, const EMRModelInput &, const EMRAutomaticOptions &, ENTITY_LIST &output);

/**
 * @brief 执行自动模型修复并通过回调输出诊断信息。
 * Perform automatic model repair and emit diagnostic messages via callback.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRAutoRepairModelWithDiagnostics(
    EMRRepairer &, const EMRModelInput &, const EMRAutomaticOptions &, ENTITY_LIST &output,
    const EMRDiagnosticCallback &diagnostic);

/**
 * @brief 读取 UTF-8 路径指定的 SAT 文件执行自动修复，并将修复结果写出到指定输出 SAT 文件。
 * Read a SAT file at the given UTF-8 path, perform automatic repair, and write the repaired model to the output SAT path.
 * @details
 * - 须在已初始化建模器会话（如先调用 EModelInitializationACIS 或初始化外部自有 ACIS）的同一线程中执行。
 * Must execute on the same thread as an active modeller session (for example, after calling EModelInitializationACIS or initializing an external ACIS session).
 * - 输出路径不得与输入路径指向同一文件；缺失的输出父目录自动创建，失败时不覆盖已有输出文件。
 * The output path must not point to the same file as the input; missing parent directories are created automatically, and existing output files are untouched on failure.
 * @param repairer EMR 检测与修复服务实例。
 * EMR inspection and repair service instance.
 * @param inputSatPath 输入 SAT 文件路径（UTF-8），带或不带 `.sat` 扩展名均可。
 * UTF-8 path to the input SAT file, with or without the `.sat` extension.
 * @param options 自动修复选项（模式、模块配置、预算与回调）。
 * Automatic repair options (mode, module configuration, budgets, and callbacks).
 * @param outputSatPath 输出修复后 SAT 文件路径（UTF-8），带或不带 `.sat` 扩展名均可。
 * UTF-8 path to the output repaired SAT file, with or without the `.sat` extension.
 * @param diagnostic 可选文本诊断回调。
 * Optional text diagnostic callback.
 * @return EMRRepairResult，包含执行状态、模型交付标记及修复前后实体数量；读入或写出失败时 delivered 为 false、status 为 EMRFailed。
 * EMRRepairResult containing execution status, delivery flag, and entity counts before and after repair; on read or write failure, delivered is false and status is EMRFailed.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRAutoRepairSatFile(
    EMRRepairer &repairer, const std::string &inputSatPath, const EMRAutomaticOptions &options,
    const std::string &outputSatPath, const EMRDiagnosticCallback &diagnostic = {});

/**
 * @brief 执行完整自动修复，并交付当前 ACIS 会话可使用的实体对应关系。SAT 单位未知时可传入 -1，长度使用模型原单位。
 * Perform full automatic repair and deliver entity correspondences usable in the current ACIS session. Pass -1 when the SAT unit is unknown; lengths use the original model units.
 * @param references 观察原模型中的根、BODY、FACE、EDGE 或 VERTEX，其登记独立于修复选区。需要检测整个模型中同类后继来源冲突时，应登记原模型中该类别的所有实体。
 * Observed roots, BODY, FACE, EDGE, or VERTEX entities from the source model, registered independently of the repair selection. To detect same-type successor source conflicts across the entire model, register all source entities of that category.
 * @param output 空的模型列表。交付后由调用方持有，并通过 EMRReleaseModel 释放。
 * An empty entity list. After delivery, ownership transfers to the caller, who must release it via EMRReleaseModel.
 * @return 修复状态和每个登记实体的后继判定。调用方须核验后继的几何、方向及业务语义。
 * Repair status and successor determinations for each registered entity. The caller must verify successor geometry, orientation, and domain semantics.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairDelivery EMRAutoRepairModelWithDelivery(
    EMRRepairer &, const EMRModelInput &, const EMRAutomaticOptions &, const std::vector<ENTITY *> &references,
    ENTITY_LIST &output, const EMRDiagnosticCallback &diagnostic = {});

// =============================== 4. 分类检测与修复接口（按修复域分组） ===============================
// =============================== 4. Category-Specific Inspection and Repair APIs ===============================

/**
 * @brief 选择边界缝合或连接性分类，对选定模型执行闭合性与边端点检查。
 * Select the boundary-stitch or connectivity category and perform closure and edge-endpoint inspection on the selected model.
 * @details
 * - request.functions 可选择 EMRBoundaryStitch、EMRConnectivity，空列表使用该分类全部选项。
 * request.functions may specify EMRBoundaryStitch or EMRConnectivity; an empty list selects all options in this category.
 * - 配置说明：使用 request.budgets 的数值预算及检测回调；selection 为空时检查全部根实体。
 * Configuration note: uses numeric budgets and inspection callbacks from request.budgets and request.callbacks; when selection is empty, all root entities are inspected.
 * @return EMRInspectionResult，包含检查执行状态及连接性异常判定。
 * EMRInspectionResult containing inspection execution status and connectivity abnormality determination.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRInspectionResult EMRInspectConnectivity(EMRRepairer &, const EMRModelInput &, const EMRRequest &);

/**
 * @brief 选择边界缝合或连接性修复，执行所配置的连接操作。
 * Select boundary-stitch or connectivity repair and execute the configured connectivity operations.
 * @details
 * - request.functions 可选择 EMRBoundaryStitch、EMRConnectivity；预算沿统一修复请求传入。
 * request.functions may select EMRBoundaryStitch or EMRConnectivity; budgets are passed via the unified repair request.
 * - 配置说明：configuration.connectivity 选择原生缝合、单轮连接、指定连接方法或跨壳检查。
 * Configuration note: configuration.connectivity selects native stitching, single-round connection, a registered connection method, or cross-shell checks.
 * - round.currentTolerance 和 registeredMethod.currentTolerance 使用模型长度；各自只供对应 action 消费。
 * round.currentTolerance and registeredMethod.currentTolerance use model length units and are each consumed only by their corresponding action.
 * - 未配置该模块时启用原有跨壳顶点处理与自动缝合；budgets 提供算法预算及总尝试数、总秒数。
 * When this module is unconfigured, default cross-shell vertex handling and automatic stitching are enabled; budgets provides algorithmic budgets plus overall attempt and time limits.
 * @return EMRRepairResult，修复模型通过输出实体列表返回。
 * EMRRepairResult; the repaired model is returned via the output entity list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRRepairConnectivity(EMRRepairer &, const EMRModelInput &, const EMRRequest &, ENTITY_LIST &);

/**
 * @brief 对选定模型执行内核拓扑结构与闭合性检查，汇总结构错误和开放边界情况。
 * Perform kernel topology structure and closure inspection on the selected model, summarizing structural errors and open boundaries.
 * @details
 * - request.functions 可选择 EMRTopologyCleanup、EMRTopologyRebuild，空列表使用该分类全部选项。
 * request.functions may select EMRTopologyCleanup or EMRTopologyRebuild; an empty list selects all options in this category.
 * - 配置说明：使用 request.budgets 的数值预算及检测回调，检查范围由 model.selection 确定。
 * Configuration note: uses numeric budgets and inspection callbacks from request.budgets and request.callbacks; inspection scope is determined by model.selection.
 * @return EMRInspectionResult，包含检查执行状态及拓扑异常判定。
 * EMRInspectionResult containing inspection execution status and topology abnormality determination.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRInspectionResult EMRInspectTopology(EMRRepairer &, const EMRModelInput &, const EMRRequest &);

/**
 * @brief 按 request.functions 启用拓扑清理或拓扑构造，执行统一调度中的对应步骤。
 * Enable topology cleanup or topology reconstruction per request.functions and execute the corresponding steps in the unified scheduler.
 * @details
 * - 清理包含初始与末段清理、范围重置及实体方向整理，构造启用自动面构造流程。
 * Cleanup includes initial and final cleanup, box/range reset, and entity orientation normalization; reconstruction enables automatic face construction.
 * - 配置说明：functions 可选 EMRTopologyCleanup、EMRTopologyRebuild，空列表选择两项。
 * Configuration note: functions may select EMRTopologyCleanup and/or EMRTopologyRebuild; an empty list selects both.
 * - request.budgets 控制算法预算及总尝试数、总秒数，request.callbacks 控制进度和取消。
 * request.budgets controls algorithmic budgets as well as total attempt and time limits, while request.callbacks controls progress and cancellation.
 * @return EMRRepairResult，修复模型通过输出实体列表返回。
 * EMRRepairResult; the repaired model is returned via the output entity list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRRepairTopology(EMRRepairer &, const EMRModelInput &, const EMRRequest &, ENTITY_LIST &);

/**
 * @brief 将 EMRFeatureRebuild 分类请求送入统一模型检测入口。
 * Route an EMRFeatureRebuild category request into the unified model inspection entry point.
 * @details
 * - 配置说明：configuration.inspection 指定窄面、曲面片、G2 或其它所需检查及数值参数。
 * Configuration note: configuration.inspection specifies sliver-face, surface-patch, G2, or other required checks and numeric parameters.
 * - functions 使用 EMRFeatureRebuild，检查范围来自 model.selection；具体检查按所配项目执行。
 * functions uses EMRFeatureRebuild and inspection scope comes from model.selection; specific checks run according to configured items.
 * @return EMRInspectionResult，包含该分类请求的实际检测状态和结论。
 * EMRInspectionResult containing the actual inspection status and conclusion for this category request.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRInspectionResult EMRInspectFeatures(EMRRepairer &, const EMRModelInput &, const EMRRequest &);

/**
 * @brief 将 EMRFeatureRebuild 分类请求送入统一指定功能修复入口。
 * Route an EMRFeatureRebuild category request into the unified targeted-function repair entry point.
 * @details
 * - 配置说明：configuration.featureRebuild 选择特征组、尖角、重混合或注册细分分支及对应参数。
 * Configuration note: configuration.featureRebuild selects feature groups, sharp corners, reblending, or registered sub-branches and their parameters.
 * - functions 使用 EMRFeatureRebuild；需要前置质量查询的分支通过 configuration.inspection 配置对应检查。
 * functions uses EMRFeatureRebuild; branches requiring prerequisite quality queries configure the corresponding checks via configuration.inspection.
 * - budgets 与 callbacks 沿统一修复请求传递。
 * budgets and callbacks are forwarded through the unified repair request.
 * @return EMRRepairResult，包含该分类请求的实际执行状态和交付标记。
 * EMRRepairResult containing the actual execution status and delivery flag for this category request.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRRebuildFeatures(EMRRepairer &, const EMRModelInput &, const EMRRequest &, ENTITY_LIST &);

/**
 * @brief 按照 request.functions 选择相交分类检测，其中自相交绑定曲线、参数曲线、曲面和体检查。
 * Select intersection-category inspections per request.functions, where self-intersection binds curve, pcurve, surface, and body checks.
 * @details
 * - 当前 T 相交、X 相交及重叠的独立检测项尚待绑定，已绑定检查通过统一检测入口执行。
 * Standalone inspection items for T-intersections, X-intersections, and overlaps are pending binding; currently bound checks execute through the unified inspection entry point.
 * - 配置说明：functions 可选 EMRTIntersection、EMRXIntersection、EMRSelfIntersection、EMROverlap。
 * Configuration note: functions may select EMRTIntersection, EMRXIntersection, EMRSelfIntersection, or EMROverlap.
 * - 未提供检查配置且 functions 为空时选择已有自相交检查；configuration.inspection 可明确选择检查及参数。
 * When no inspection configuration is supplied and functions is empty, existing self-intersection checks are selected; configuration.inspection can explicitly specify checks and parameters.
 * @return EMRInspectionResult，包含所选检查的执行状态及相交异常判定。
 * EMRInspectionResult containing execution status and intersection abnormality determination for the selected checks.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRInspectionResult EMRInspectIntersections(EMRRepairer &, const EMRModelInput &, const EMRRequest &);

/**
 * @brief 按照 request.functions 选择 T 相交、X 相交、自相交或重叠分类，并转交统一修复入口。
 * Select T-intersection, X-intersection, self-intersection, or overlap categories per request.functions and forward to the unified repair entry point.
 * @details
 * - 未指定相交配置时，T、X 与自相交分别启用自动 T、自动 X 以及曲线自相交与受支持的区域修复。
 * When no intersection configuration is specified, T-, X-, and self-intersection enable automatic T-repair, automatic X-repair, and curve self-intersection plus supported region repair respectively.
 * - configuration.intersection 用于选择具体相交操作、几何对象、周期域及数值参数，重叠操作也由此配置。
 * configuration.intersection selects specific intersection operations, geometric targets, periodic domains, and numeric parameters; overlap operations are also configured here.
 * - 配置说明：functions 可选 EMRTIntersection、EMRXIntersection、EMRSelfIntersection、EMROverlap。
 * Configuration note: functions may select EMRTIntersection, EMRXIntersection, EMRSelfIntersection, or EMROverlap.
 * - request.budgets 设置相应算法预算和请求总限额；functions 为空时选择本分类已绑定的功能。
 * request.budgets sets the corresponding algorithmic budgets and overall request limits; an empty functions list selects all bound functions in this category.
 * @return EMRRepairResult，修复模型通过输出实体列表返回。
 * EMRRepairResult; the repaired model is returned via the output entity list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRRepairIntersections(EMRRepairer &, const EMRModelInput &, const EMRRequest &, ENTITY_LIST &);

/**
 * @brief 按照 request.functions 检查几何端点、曲线与支持面的关系或参数曲线残差。
 * Inspect geometric endpoints, curve-to-supporting-surface relationships, or pcurve residuals according to request.functions.
 * @details
 * - EMRGeometryRebuild 绑定端点与支持检查，EMRParameterRepair 绑定参数曲线检查。
 * EMRGeometryRebuild binds endpoint and support checks, while EMRParameterRepair binds pcurve checks.
 * - EMRGeometrySimplify 对应的独立检测项尚待绑定。
 * The standalone inspection item corresponding to EMRGeometrySimplify is pending binding.
 * - 配置说明：functions 在 EMRGeometryRebuild、EMRGeometrySimplify、EMRParameterRepair 中选择。
 * Configuration note: choose functions from EMRGeometryRebuild, EMRGeometrySimplify, and EMRParameterRepair.
 * - 空列表选择本分类全部选项；仅选择已绑定检查项时执行对应检测，budgets.parameter 沿源参数单位。
 * An empty list selects all options in this category; checks run for bound items, and budgets.parameter uses source parameter units.
 * @return EMRInspectionResult，包含检查执行状态及几何异常判定。
 * EMRInspectionResult containing inspection execution status and geometric abnormality determination.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRInspectionResult EMRInspectGeometry(EMRRepairer &, const EMRModelInput &, const EMRRequest &);

/**
 * @brief 按请求组合几何重建、曲线简化和参数曲线恢复，执行统一修复配方中的对应步骤。
 * Combine geometry rebuild, curve simplification, and pcurve recovery per the request, executing the corresponding steps in the unified repair recipe.
 * @details
 * - request.functions 可选择 EMRGeometryRebuild、EMRGeometrySimplify、EMRParameterRepair。
 * request.functions may select EMRGeometryRebuild, EMRGeometrySimplify, and EMRParameterRepair.
 * - 配置说明：functions 为空选择本分类三项；budgets 提供算法预算、总限额，callbacks 控制进度和取消。
 * Configuration note: an empty functions list selects all three items in this category; budgets provides algorithmic budgets and global limits, and callbacks controls progress and cancellation.
 * @return EMRRepairResult，修复模型通过输出实体列表返回。
 * EMRRepairResult; the repaired model is returned via the output entity list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRRepairGeometry(EMRRepairer &, const EMRModelInput &, const EMRRequest &, ENTITY_LIST &);

/**
 * @brief 对选定模型执行实体容差检查，按本次检测配置形成容差检查结果与异常判定。
 * Perform entity tolerance inspection on the selected model, producing tolerance check results and abnormality determinations per the current configuration.
 * @details
 * - request.functions 使用 EMRTolerization，检测范围和预算沿统一模型检测入口传递。
 * request.functions uses EMRTolerization, passing inspection scope and budgets through the unified model inspection entry point.
 * - 配置说明：budgets.entityTolerance 为实体容差预算，长度沿模型单位；selection 为空检查全部根实体。
 * Configuration note: budgets.entityTolerance specifies the entity tolerance budget in model length units; an empty selection inspects all root entities.
 * @return EMRInspectionResult，包含检查执行状态及实体容差异常判定。
 * EMRInspectionResult containing inspection execution status and entity tolerance abnormality determination.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRInspectionResult EMRInspectTolerances(EMRRepairer &, const EMRModelInput &, const EMRRequest &);

/**
 * @brief 启用 EMRTolerization 分类，执行统一修复流程中的容差边维护及体容差化步骤。
 * Enable the EMRTolerization category and execute tolerant-edge maintenance and body tolerization steps in the unified repair pipeline.
 * @details
 * - 实体容差预算和其它修复预算由 request.budgets 传入，处理模型写入输出实体列表。
 * The entity tolerance budget and other repair budgets are passed via request.budgets, and the processed model is written to the output entity list.
 * - 配置说明：budgets.entityTolerance 设置实体容差预算，其它数值预算与总限额同时沿请求传递。
 * Configuration note: budgets.entityTolerance sets the entity tolerance budget, while other numeric budgets and overall limits are forwarded with the request.
 * @return EMRRepairResult，包含执行状态、模型交付标记及修复前后实体数量。
 * EMRRepairResult containing execution status, delivery flag, and entity counts before and after repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Model_Repair_API EMRRepairResult EMRRepairTolerances(EMRRepairer &, const EMRModelInput &, const EMRRequest &, ENTITY_LIST &);

} // namespace EMRPublic

#endif // TIANSHUMESH_COMLIB_EMODELREPAIR_H_
