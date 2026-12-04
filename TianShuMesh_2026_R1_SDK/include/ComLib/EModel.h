// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EModel.h
 * @brief ACIS 几何模型与中间几何层相关操作接口。
 * ACIS geometric model and intermediate geometry layer operation APIs.
 * @details 分区目录：
 * Section Table of Contents:
 * - 1. 公共不透明几何实体句柄
 *   1. Public Opaque Geometry Entity Handles
 * - 2. 生命周期与 ACIS 会话管理
 *   2. Lifecycle and ACIS Session Management
 * - 3. 模型加载、非流形构建与保存
 *   3. Model Loading, Non-Manifold Build, and Save
 * - 4. 模型级拓扑映射、计数与全局尺度
 *   4. Model-Level Topology Maps, Counts, and Global Dimensions
 * - 5. ACIS 与中间几何层双向映射及属性迁移
 *   5. ACIS <-> EG Bidirectional Mapping and Attribute Transfer
 * - 6. EG 实体句柄转换与整数属性读写
 *   6. EG Entity Casting and Integer Attributes
 * - 7. EG 拓扑邻接、分类与环/半边查询
 *   7. EG Topology Adjacency, Classification, and Loop/Coedge Queries
 * - 8. 几何求值、曲率、投影与空间判定
 *   8. Geometry Evaluation, Curvature, Projection, and Containment
 * - 9. 周期面匹配专项接口
 *   9. Periodic Face Matching APIs
 * - 10. 高级引擎配合与内部接口区
 *   10. Advanced Engine Hooks and Internal APIs
 * @author 大型电磁工业软件教育部重点实验室
 */

// 错误码说明：-1 表示模型删除失败；-2 表示非正则布尔操作失败；-3 表示面索引关系获取失败；-4 表示体索引关系获取失败；-5 表示模型写出失败；-6 表示 ID 编号失败。
// Error codes: -1 = model deletion failed; -2 = non-regularized Boolean operation failed; -3 = failed to retrieve face index mapping; -4 = failed to retrieve body/region index mapping; -5 = model export failed; -6 = ID assignment failed.

#ifndef TIANSHUMESH_COMLIB_EMODEL_H_
#define TIANSHUMESH_COMLIB_EMODEL_H_

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <string>
#include <vector>
#include <map>
#include <set>

#include "ComConstants.h"
#include "ComPeriodicPlan.h"
#include "ComPoint.h"
#include "ComTensor.h"
#include "ComToTensor.h"
#include "ComVtr.h"

#ifdef EMODEL_EXPORTS
#define E_MODEL_API _declspec(dllexport)
#else
#define E_MODEL_API _declspec(dllimport)
#endif

class EModel;

class ENTITY_LIST;
class FACE;
class BODY;
class EDGE;
class ENTITY;
class CELL3D;
class ComLogger;
class outcome;
class CFACE;
class CELL;
class SPAposition;

// =============================== 1. 公共不透明几何实体句柄 ===============================
// =============================== 1. Public Opaque Geometry Entity Handles ===============================

#ifndef TISINTERNAL
/**
 * @brief 外部调用方不透明几何实体基类桩，仅用于支持派生实体指针向 EGEntity 指针的隐式转换。
 * Opaque geometry entity base stub for external callers, used only to support implicit upcasting from derived entity pointers to EGEntity pointers.
 * @details 禁止外部构造、拷贝、移动或销毁该类型及其派生类实例；仅允许传递由 EModel 接口返回的借用指针，禁止对其执行 sizeof、指针算术或 dynamic_cast。
 * External construction, copying, moving, and destruction of this type and its derived types are prohibited; only borrowed pointers returned by EModel APIs may be passed, and sizeof, pointer arithmetic, and dynamic_cast are forbidden.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EGEntity
{
public:
    EGEntity() = delete;
    ~EGEntity() = delete;
    EGEntity(const EGEntity &) = delete;
    EGEntity &operator=(const EGEntity &) = delete;
    EGEntity(EGEntity &&) = delete;
    EGEntity &operator=(EGEntity &&) = delete;
};

/**
 * @brief 外部调用方不透明几何点类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque geometry vertex stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EGVertex : public EGEntity
{
public:
    EGVertex() = delete;
    ~EGVertex() = delete;
    EGVertex(const EGVertex &) = delete;
    EGVertex &operator=(const EGVertex &) = delete;
    EGVertex(EGVertex &&) = delete;
    EGVertex &operator=(EGVertex &&) = delete;
};

/**
 * @brief 外部调用方不透明几何边类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque geometry edge stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EGEdge : public EGEntity
{
public:
    EGEdge() = delete;
    ~EGEdge() = delete;
    EGEdge(const EGEdge &) = delete;
    EGEdge &operator=(const EGEdge &) = delete;
    EGEdge(EGEdge &&) = delete;
    EGEdge &operator=(EGEdge &&) = delete;
};

/**
 * @brief 外部调用方不透明几何面类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque geometry face stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EGFace : public EGEntity
{
public:
    EGFace() = delete;
    ~EGFace() = delete;
    EGFace(const EGFace &) = delete;
    EGFace &operator=(const EGFace &) = delete;
    EGFace(EGFace &&) = delete;
    EGFace &operator=(EGFace &&) = delete;
};

/**
 * @brief 外部调用方不透明几何体类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque geometry region stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EGRegion : public EGEntity
{
public:
    EGRegion() = delete;
    ~EGRegion() = delete;
    EGRegion(const EGRegion &) = delete;
    EGRegion &operator=(const EGRegion &) = delete;
    EGRegion(EGRegion &&) = delete;
    EGRegion &operator=(EGRegion &&) = delete;
};

/**
 * @brief 外部调用方不透明几何环类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque geometry loop stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EGLoop : public EGEntity
{
public:
    EGLoop() = delete;
    ~EGLoop() = delete;
    EGLoop(const EGLoop &) = delete;
    EGLoop &operator=(const EGLoop &) = delete;
    EGLoop(EGLoop &&) = delete;
    EGLoop &operator=(EGLoop &&) = delete;
};

/**
 * @brief 外部调用方不透明几何半边类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque geometry coedge stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EGCoedge : public EGEntity
{
public:
    EGCoedge() = delete;
    ~EGCoedge() = delete;
    EGCoedge(const EGCoedge &) = delete;
    EGCoedge &operator=(const EGCoedge &) = delete;
    EGCoedge(EGCoedge &&) = delete;
    EGCoedge &operator=(EGCoedge &&) = delete;
};
#endif // TISINTERNAL

class EGVertex;

class EGEdge;

class EGFace;

class EGRegion;

class EGEntity;

class EGLoop;

class EGCoedge;

// =============================== 2. 生命周期与 ACIS 会话管理 ===============================
// =============================== 2. Lifecycle and ACIS Session Management ===============================

/**
 * @brief 使用天枢网格内置授权解锁并初始化当前线程的 ACIS 建模器与通用属性会话。
 * Unlock ACIS using TianShuMesh built-in authorization and initialize the current thread's ACIS modeller and generic attributes session.
 * @details
 * - 仅在使用天枢网格随附的 ACIS 授权时调用；按需动态加载 CommercialAuthorization.dll（Debug 下优先加载 CommercialAuthorizationd.dll）。
 *   Call only when using TianShuMesh's bundled ACIS license; loads CommercialAuthorization.dll on demand (preferring CommercialAuthorizationd.dll in Debug builds).
 * - 若调用方使用自有 ACIS 库与授权，请勿调用本接口，直接按自有流程初始化 ACIS 后调用 EModelNew 即可。
 *   If using your own ACIS library and license, skip this API and call EModelNew after initializing your own ACIS session.
 * - 与 EModelTerminationACIS 须在同一线程配对调用（支持同线程嵌套计数）。
 *   Must be paired with EModelTerminationACIS on the same thread (supports thread-local nested reference counting).
 * @param pLogger 可选日志记录器，为空时仅在失败时输出标准错误提示。
 * Optional logger; when null, failures fall back to stderr diagnostics.
 * @return 成功返回 0，日期授权失效、动态加载授权库失败或 ACIS 启动失败返回 -1。
 * Returns 0 on success, or -1 if license validation, dynamic authorization loading, or ACIS startup fails.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelInitializationACIS(ComLogger *pLogger = nullptr);

/**
 * @brief 终止当前线程通过 EModelInitializationACIS 启动的 ACIS 通用属性与建模器会话。
 * Terminate the current thread's ACIS generic attributes and modeller session started by EModelInitializationACIS.
 * @details
 * - 须在当前线程所有已加载 SAT 几何的 EModel 完成 EModelReleaseMemory 或 EModelDelete 之后调用。
 *   Must be called after all EModel instances holding SAT geometry on the current thread have called EModelReleaseMemory or EModelDelete.
 * - 若当前线程未调用过 EModelInitializationACIS（例如使用用户自有 ACIS 会话），本接口安全空操作并返回 0，不会干扰外部 ACIS 会话。
 *   If EModelInitializationACIS was not called on the current thread (for example, under a user-managed ACIS session), this API is a safe no-op returning 0 without affecting the external ACIS session.
 * @param pLogger 可选日志记录器。
 * Optional logger.
 * @return 成功或当前线程无天枢 ACIS 会话返回 0，存在未释放的 SAT 几何或 ACIS 停止失败返回 -1。
 * Returns 0 on success or when no TianShu ACIS session is active on this thread; returns -1 if live SAT geometry remains or ACIS shutdown fails.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelTerminationACIS(ComLogger *pLogger = nullptr);

/**
 * @brief 创建几何模型对象，并绑定日志记录器（天枢 ACIS 与用户自有 ACIS 通用）。
 * Create a geometric model object and bind a logger (common to both TianShu-managed and user-managed ACIS sessions).
 * @details 本接口不初始化也不依赖任何 ACIS 授权库，仅分配模型实例。
 * This API neither initializes nor depends on any ACIS authorization library; it only allocates the model instance.
 * @param pLogger 可选日志记录器指针。
 * Optional logger pointer.
 * @return 新建几何模型对象的指针。
 * Pointer to the newly created geometric model object.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API EModel *EModelNew(ComLogger *pLogger = nullptr);

/**
 * @brief 释放模型持有的中间几何拓扑与 SAT 实体内存，但不销毁模型对象也不关闭 ACIS 会话。
 * Release intermediate EG topology and owned SAT entities held by the model without destroying the model object or stopping ACIS.
 * @details 释放后可继续复用同一 EModel 指针重新加载模型；须在当前线程 ACIS 会话终止前调用。
 * The same EModel handle may be reused to load another model after release; must be called while the thread's ACIS session is still active.
 * @param pEModel 待释放内存的模型实例，不可为空。
 * Target model instance (must not be null).
 * @return 成功返回 0，模型为空、ACIS 已提前停止或实体释放失败返回 -1。
 * Returns 0 on success, or -1 if the handle is null, ACIS has already stopped, or entity deletion fails.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelReleaseMemory(EModel *pEModel);

/**
 * @brief 释放模型内存并销毁模型实例，不关闭任何 ACIS 会话（天枢 ACIS 与用户自有 ACIS 通用）。
 * Release model memory and destroy the model instance without stopping any ACIS session (common to both TianShu-managed and user-managed ACIS).
 * @details
 * - 无论使用天枢 ACIS 还是用户自有 ACIS，均须在停止 ACIS 建模器之前调用本接口。
 *   Whether using TianShu ACIS or user-managed ACIS, call this API before stopping the ACIS modeller.
 * - 若释放模型几何失败，将保留原句柄不变以便排查或重试。
 *   If releasing model geometry fails, the handle is preserved unchanged for diagnostics or retry.
 * @param pEModel 释放成功后置空，失败时保留原句柄。
 * Reset to nullptr on success; retained unchanged on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EModelDelete(EModel *&pEModel);

// =============================== 3. 模型加载、非流形构建与保存 ===============================
// =============================== 3. Model Loading, Non-Manifold Build, and Save ===============================

/**
 * @brief 读取 SAT 并替换模型拓扑，按 SAT 27.0 标记周期面和接缝边。
 * Read a SAT file and replace model topology, tagging periodic faces and seam edges per SAT 27.0.
 * @param pEModel 已有可用 ACIS 会话的模型，重新读取会使此前借出的几何指针失效。
 * Model with an active ACIS session; reloading invalidates previously borrowed geometric pointers.
 * @param projectPath SAT 所在目录（UTF-8），末尾有无 `\` 或 `/` 均可；为空时直接按 `satName` 解析。
 * UTF-8 directory containing the SAT file, with or without a trailing `\` or `/`; when empty, `satName` is resolved directly.
 * @param satName UTF-8 文件名或相对路径，带或不带 `.sat` 扩展名（不区分大小写）均可。
 * UTF-8 filename or relative path, with or without the `.sat` extension (case-insensitive).
 * @return 成功返回 0，文件读取或建模失败返回 -1。
 * Returns 0 on success, or -1 if file loading or modelling fails.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelCreateNonManifoldModelFromEntityList(EModel *pEModel, const std::string &projectPath, const std::string &satName);

/**
 * @brief 从 ACIS 实体列表生成非流形模型。
 * Build a non-manifold geometric model from an ACIS entity list.
 * @param pEModel 已有可用 ACIS 会话的模型实例。
 * Model instance with an active ACIS session.
 * @param originalModel 调用方提供的原始 ACIS 实体列表，构建过程中会原地切分其中的周期面。
 * Caller-provided original ACIS entity list; periodic faces are split in place during construction.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelCreateNonManifoldModelFromEntityList(EModel *pEModel, ENTITY_LIST &originalModel);

/**
 * @brief 非流形模型保存输出为 SAT 文件（默认按 ACIS 27.0 保存）。
 * Export and save the non-manifold geometric model as a SAT file (defaults to ACIS 27.0).
 * @param pEModel 模型实例句柄。
 * Model instance handle.
 * @param projectPath 输出目录（UTF-8），末尾有无 `\` 或 `/` 均可；父目录不存在时自动创建。
 * UTF-8 output directory, with or without a trailing `\` or `/`; missing parent directories are created automatically.
 * @param satName 输出文件名（UTF-8），带或不带 `.sat` 扩展名（不区分大小写）均可，不会重复拼接扩展名。
 * UTF-8 output filename, with or without the `.sat` extension (case-insensitive); duplicate extensions are never appended.
 * @param majorVersion SAT 保存主版本号，默认 27。
 * SAT save major version, defaulting to 27.
 * @param minorVersion SAT 保存次版本号，默认 0。
 * SAT save minor version, defaulting to 0.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelSaveModelsForNoReguUniBody(EModel *pEModel, const std::string &projectPath, const std::string &satName, const int &majorVersion = 27, const int &minorVersion = 0);

// =============================== 4. 模型级拓扑映射、计数与全局尺度 ===============================
// =============================== 4. Model-Level Topology Maps, Counts, and Global Dimensions ===============================

/**
 * @brief 获取中间几何层的点拓扑信息映射表。
 * Retrieve the vertex topology map of the intermediate geometry layer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EModelGetEGVertexMap(EModel *pEModel, std::map<int, EGVertex *> &pEGVertexMap);

/**
 * @brief 获取中间几何层的边拓扑信息映射表。
 * Retrieve the edge topology map of the intermediate geometry layer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EModelGetEGEdgeMap(EModel *pEModel, std::map<int, EGEdge *> &pEGEdgeMap);

/**
 * @brief 获取中间几何层的面拓扑信息映射表。
 * Retrieve the face topology map of the intermediate geometry layer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EModelGetEGFaceMap(EModel *pEModel, std::map<int, EGFace *> &pEGFaceMap);

/**
 * @brief 获取中间几何层的体拓扑信息映射表。
 * Retrieve the region topology map of the intermediate geometry layer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EModelGetEGRegionMap(EModel *pEModel, std::map<int, EGRegion *> &pEGRegionMap);

/**
 * @brief 返回中间几何层点实体数量。
 * Return the number of vertex entities in the intermediate geometry layer.
 * @return 点实体数量。
 * Number of geometric vertex entities.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetEGVertexCount(EModel *pEModel);

/**
 * @brief 返回中间几何层边实体数量。
 * Return the number of edge entities in the intermediate geometry layer.
 * @return 边实体数量。
 * Number of geometric edge entities.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetEGEdgeCount(EModel *pEModel);

/**
 * @brief 返回中间几何层面实体数量。
 * Return the number of face entities in the intermediate geometry layer.
 * @return 面实体数量。
 * Number of geometric face entities.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetEGFaceCount(EModel *pEModel);

/**
 * @brief 返回中间几何层体实体数量。
 * Return the number of region entities in the intermediate geometry layer.
 * @return 体实体数量。
 * Number of geometric region entities.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetEGRegionCount(EModel *pEModel);

/**
 * @brief 计算模型包围盒对角线长度 L（用于 P1/P2 实验协议中的 β 因子缩放）。
 * Compute the model bounding-box diagonal length L (used for beta-factor scaling in P1/P2 experimental protocols).
 * @return 包围盒对角线长度（> 0）；若模型为空则返回 0.0。
 * Bounding-box diagonal length (> 0), or 0.0 if the model is empty.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API double EModelGetBBoxDiag(EModel *pEModel);

/**
 * @brief 获取几何模型的包围盒（Bounding Box）三轴尺寸。
 * Retrieve the bounding-box dimensions (X, Y, Z lengths) of the geometric model.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEModelBox(EModel *pEModel, double &xLength, double &yLength, double &zLength);

/**
 * @brief 计算模型最短几何边长度。
 * Compute the shortest geometric edge length in the model.
 * @return 最短边长度（> 0）；若模型不存在有效边则返回 0.0。
 * Shortest edge length (> 0), or 0.0 if no valid edge exists.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API double EModelGetShortestEGEdgeLength(EModel *pEModel);

// =============================== 5. ACIS 与中间几何层双向映射及属性迁移 ===============================
// =============================== 5. ACIS <-> EG Bidirectional Mapping and Attribute Transfer ===============================

/**
 * @brief 按索引从模型读入的 SAT 实体列表取得原始体。
 * Retrieve an original ACIS body by index from the SAT entity list loaded by the model.
 * @param pEModel 模型实例。
 * Model instance.
 * @param bBody 实体列表中的零基索引。
 * Zero-based index in the entity list.
 * @return 返回借用的 ACIS 体指针，索引无效或实体类型不符时返回 nullptr。
 * Returns a borrowed ACIS BODY pointer, or nullptr if the index is invalid or the entity type mismatches.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API BODY *EModelGetBodyByIndex(EModel *pEModel, const unsigned int &bBody);

/**
 * @brief 按索引从调用方的实体列表取得原始体。
 * Retrieve an original ACIS body by index from a caller-owned entity list.
 * @param pEModel 模型实例。
 * Model instance.
 * @param bBody 实体列表中的零基索引。
 * Zero-based index in the entity list.
 * @param entList 调用方持有的原始实体列表。
 * Original entity list owned by the caller.
 * @return 返回借用的 ACIS 体指针，索引无效或实体类型不符时返回 nullptr。
 * Returns a borrowed ACIS BODY pointer, or nullptr if the index is invalid or the entity type mismatches.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API BODY *EModelGetBodyByIndex(EModel *pEModel, const unsigned int &bBody, const ENTITY_LIST &entList);

/**
 * @brief 按 SAT 原始未切分拓扑的块、壳和面索引取得原始面。
 * Retrieve an original ACIS face by lump, shell, and face indices from the unsplit SAT topology loaded by the model.
 * @param pEModel 模型实例。
 * Model instance.
 * @param bFace 体、块、壳和面的零基索引。
 * Zero-based body, lump, shell, and face indices.
 * @return 返回借用的 ACIS 面指针，索引无效或实体类型不符时返回 nullptr。
 * Returns a borrowed ACIS FACE pointer, or nullptr if indices are invalid or the entity type mismatches.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API FACE *EModelGetFaceByIndex(EModel *pEModel, const EModelFaceIndex &bFace);

/**
 * @brief 按索引从调用方的实体列表取得原始面。
 * Retrieve an original ACIS face by index from a caller-owned entity list.
 * @param pEModel 模型实例。
 * Model instance.
 * @param bFace 体、块、壳和面的零基索引。
 * Zero-based body, lump, shell, and face indices.
 * @param entList 调用方持有的原始实体列表。
 * Original entity list owned by the caller.
 * @return 返回借用的 ACIS 面指针，索引无效或实体类型不符时返回 nullptr。
 * Returns a borrowed ACIS FACE pointer, or nullptr if indices are invalid or the entity type mismatches.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API FACE *EModelGetFaceByIndex(EModel *pEModel, const EModelFaceIndex &bFace, const ENTITY_LIST &entList);

/**
 * @brief 按原始体的体积标签查找非流形模型中对应的全部区域。
 * Find all non-manifold model regions matching the volume tag of an original ACIS body.
 * @param pEModel 已构建非流形拓扑的模型。
 * Model with built non-manifold topology.
 * @param pAcisBody 建模时的原始 ACIS 体。
 * Original ACIS body used during modelling.
 * @param pEGRegionMap 按区域编号追加匹配项，区域指针由模型持有。
 * Output map receiving matched regions keyed by region ID; pointers are owned by the model.
 * @return 成功返回 0，薄片或无匹配时没有新增项，参数或归属查询错误返回 -1。
 * Returns 0 on success (no entries added for sheets or unmatched bodies), or -1 on invalid arguments or lookup error.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetEGRegionFromAcisBody(EModel *pEModel, BODY *pAcisBody, std::map<int, EGRegion *> &pEGRegionMap);

/**
 * @brief 返回中间几何层中与原始 ACIS 面相对应的面映射表。
 * Retrieve the map of intermediate geometry faces (EGFace) corresponding to a given original ACIS face.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetEGFaceFromAcisFace(EModel *pEModel, FACE *pAcisFace, std::map<int, EGFace *> &pEGFaceMap);

/**
 * @brief 返回原始模型中与中间几何层体相对应的 ACIS 体列表。
 * Retrieve the list of original ACIS bodies corresponding to a given intermediate geometry region (EGRegion).
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetAcisBodyFromEGRegion(EModel *pEModel, EGRegion *inputRegion, ENTITY_LIST &bodyList);

/**
 * @brief 返回原始模型中与中间几何层体相对应的 ACIS 体列表（以 std::vector 输出）。
 * Retrieve the list of original ACIS bodies corresponding to a given intermediate geometry region (EGRegion) into a std::vector.
 * @param pEModel 已构建非流形拓扑的模型实例。
 * Model instance with built non-manifold topology.
 * @param inputRegion 中间几何层区域指针。
 * Pointer to the intermediate geometry region.
 * @param bodyList 追加写入匹配的原始 ACIS 体指针列表，指针由原始模型或本实例持有。
 * Output vector to which matched original ACIS body pointers are appended; pointers remain owned by the original model or this instance.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetAcisBodyFromEGRegion(EModel *pEModel, EGRegion *inputRegion, std::vector<ENTITY *> &bodyList);

/**
 * @brief 返回原始模型中与中间几何层面相对应的 ACIS 面列表。
 * Retrieve the list of original ACIS faces corresponding to a given intermediate geometry face (EGFace).
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetAcisFaceFromEGFace(EModel *pEModel, EGFace *pEGFace, ENTITY_LIST &faceList);

/**
 * @brief 返回原始模型中与中间几何层面相对应的 ACIS 面列表（以 std::vector 输出）。
 * Retrieve the list of original ACIS faces corresponding to a given intermediate geometry face (EGFace) into a std::vector.
 * @param pEModel 已构建非流形拓扑的模型实例。
 * Model instance with built non-manifold topology.
 * @param pEGFace 中间几何层面指针。
 * Pointer to the intermediate geometry face.
 * @param faceList 追加写入匹配的原始 ACIS 面指针列表，指针由原始模型或本实例持有。
 * Output vector to which matched original ACIS face pointers are appended; pointers remain owned by the original model or this instance.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelGetAcisFaceFromEGFace(EModel *pEModel, EGFace *pEGFace, std::vector<ENTITY *> &faceList);

/**
 * @brief 将原始 ACIS 实体的材料属性传递到对应的中间几何模型实体。
 * Transfer material attributes from original ACIS entities to the corresponding intermediate geometry (EG) entities.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelTransferMaterialAttributesFromAcisToEG(EModel *pEModel, const ENTITY_LIST &originalModel);

/**
 * @brief 按属性名称将 ACIS 属性传递到模型面，缺省属性使用 defaultValue。
 * Transfer named ACIS attributes to geometric faces, applying defaultValue where missing.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelTransferAttributesFromAcisToEGFaces(EModel *pEModel, const ENTITY_LIST &originalModel, const std::string &attributeName, int defaultValue = 0);

/**
 * @brief 从 ACIS 面设置边界属性到 EG 面（API 函数）。
 * Assign boundary condition attributes from ACIS faces to intermediate geometry (EG) faces.
 * @return 0 表示成功，-1 表示失败。
 * Returns 0 on success, -1 on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelSetAttributesFromAcisToEGFaces(EModel *pEModel, const ENTITY_LIST &originalModel, FACE **boundaryFaceByAcis, int *boundaryFaceByAcisIndex, int bcCnt);

/**
 * @brief 为尚未设置边界属性的 EG 面设置默认边界属性（默认值为 defaultBoundaryValue）。
 * Assign a default boundary attribute (defaultBoundaryValue) to intermediate geometry (EG) faces lacking boundary attributes.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelSetDefineAttributesFromAcisToEGFaces(EModel *pEModel, int defaultBoundaryValue = 300);

/**
 * @brief 从 ACIS 体设置材料属性到 EG 区域（API 函数）。
 * Assign material attributes from ACIS bodies to intermediate geometry (EG) regions.
 * @return 0 表示成功，-1 表示失败。
 * Returns 0 on success, -1 on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelSetAttributesFromAcisToEGRegion(EModel *pEModel,
                                                      const ENTITY_LIST &originalModel,
                                                      BODY **materialBodyByAcis,
                                                      int *materialBodyByAcisIndex,
                                                      int materialCnt);

// =============================== 6. EG 实体句柄转换与整数属性读写 ===============================
// =============================== 6. EG Entity Casting and Integer Attributes ===============================

/**
 * @brief 将几何点指针转换为属性接口使用的 EGEntity 借用指针。
 * Cast an EGVertex pointer to a borrowed EGEntity pointer for attribute APIs.
 * @details 空指针返回 nullptr；实体被删除、替换或所属模型释放后，借用指针失效。
 * Returns nullptr if input is null; the borrowed pointer is invalidated when the entity is deleted/replaced or its owning model is freed.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API EGEntity *EGVertexAsEntity(EGVertex *pEGVertex) noexcept;

/**
 * @brief 将几何边指针 @c pEGEdge 转换为属性接口使用的 EGEntity 借用指针。
 * Cast the EGEdge pointer @c pEGEdge to a borrowed EGEntity pointer for attribute APIs.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API EGEntity *EGEdgeAsEntity(EGEdge *pEGEdge) noexcept;

/**
 * @brief 将几何面指针 @c pEGFace 转换为属性接口使用的 EGEntity 借用指针。
 * Cast the EGFace pointer @c pEGFace to a borrowed EGEntity pointer for attribute APIs.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API EGEntity *EGFaceAsEntity(EGFace *pEGFace) noexcept;

/**
 * @brief 将几何体指针 @c pEGRegion 转换为属性接口使用的 EGEntity 借用指针。
 * Cast the EGRegion pointer @c pEGRegion to a borrowed EGEntity pointer for attribute APIs.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API EGEntity *EGRegionAsEntity(EGRegion *pEGRegion) noexcept;

/**
 * @brief 在中间几何层拓扑实体上设置 int 型属性数据。
 * Set an integer attribute on an intermediate geometry topology entity.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EGEntitySetEntityIntAtrribut(EGEntity *pEGEntity, const std::string &attributFlag, const int &intAtrribut);

/**
 * @brief 获取中间几何层拓扑实体上的 int 型属性数据。
 * Retrieve integer attributes from an intermediate geometry topology entity.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EGEntityGetEntityIntAtrribut(EGEntity *pEGEntity, const std::string &attributFlag, std::vector<int> &intAtrribut);

/**
 * @brief 获取中间几何层拓扑实体上的 int 型属性数据个数。
 * Retrieve the number of integer attribute values on an intermediate geometry topology entity.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EGEntityGetEntityIntAtrributNUm(EGEntity *pEGEntity, const std::string &attributFlag, int &intAtrributNUm);

/**
 * @brief 移除中间几何层拓扑实体上的 int 型属性数据。
 * Remove integer attributes from an intermediate geometry topology entity.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EGEntityRemoveEntityIntAtrribut(EGEntity *pEGEntity, const std::string &attributFlag);

// =============================== 7. EG 拓扑邻接、分类与环/半边查询 ===============================
// =============================== 7. EG Topology Adjacency, Classification, and Loop/Coedge Queries ===============================

// ---- 7.1 拓扑上下行邻接查询（点 / 边 / 面 / 体）
// ---- 7.1 Topology Adjacency Queries (Vertex / Edge / Face / Region)

/**
 * @brief 获取几何边包含的几何点指针列表。
 * Retrieve the list of geometric vertex pointers belonging to a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEG(EModel *pEModel, EGEdge *pEGEdge, std::vector<EGVertex *> &listEGVertex);

/**
 * @brief 获取几何边包含的几何点 ID 列表。
 * Retrieve the list of geometric vertex IDs belonging to a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEG(EGEdge *pEGEdge, std::vector<int> &vertexIDFromEG);

/**
 * @brief 获取几何面包含的几何点指针列表。
 * Retrieve the list of geometric vertex pointers belonging to a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEG(EModel *pEModel, EGFace *pEGFace, std::vector<EGVertex *> &listEGVertex);

/**
 * @brief 获取几何面包含的几何点 ID 列表。
 * Retrieve the list of geometric vertex IDs belonging to a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEG(EGFace *pEGFace, std::vector<int> &vertexIDFromEG);

/**
 * @brief 获取几何体包含的几何点指针列表。
 * Retrieve the list of geometric vertex pointers belonging to a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEG(EModel *pEModel, EGRegion *pEGRegion, std::vector<EGVertex *> &listEGVertex);

/**
 * @brief 获取几何体包含的几何点 ID 列表。
 * Retrieve the list of geometric vertex IDs belonging to a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEG(EGRegion *pEGRegion, std::vector<int> &vertexIDFromEG);

/**
 * @brief 获取几何面包含的几何边指针列表。
 * Retrieve the list of geometric edge pointers belonging to a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGeEdgeFromEG(EModel *pEModel, EGFace *pEGFace, std::vector<EGEdge *> &listEGEdge);

/**
 * @brief 获取几何体包含的几何边指针列表。
 * Retrieve the list of geometric edge pointers belonging to a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGeEdgeFromEG(EModel *pEModel, EGRegion *pEGRegion, std::vector<EGEdge *> &listEGEdge);

/**
 * @brief 获取几何面包含的几何边 ID 列表。
 * Retrieve the list of geometric edge IDs belonging to a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGeEdgeFromEG(EGFace *pEGFace, std::vector<int> &edgeIDFromEG);

/**
 * @brief 获取几何体包含的几何边 ID 列表。
 * Retrieve the list of geometric edge IDs belonging to a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGeEdgeFromEG(EGRegion *pEGRegion, std::vector<int> &edgeIDFromEG);

/**
 * @brief 获取几何体包含的几何面指针列表。
 * Retrieve the list of geometric face pointers belonging to a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetFaceFromEG(EModel *pEModel, EGRegion *pEGRegion, std::vector<EGFace *> &listEGFace);

/**
 * @brief 获取几何体包含的几何面 ID 列表。
 * Retrieve the list of geometric face IDs belonging to a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetFaceFromEG(EGRegion *pEGRegion, std::vector<int> &faceIDFromEG);

/**
 * @brief 获取共用指定几何面的几何体指针列表。
 * Retrieve the list of geometric region pointers sharing a given geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetRegionFromEG(EModel *pEModel, EGFace *pEGFace, std::vector<EGRegion *> &listEGRegion);

/**
 * @brief 获取共用指定几何面的几何体 ID 列表。
 * Retrieve the list of geometric region IDs sharing a given geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetRegionFromEG(EGFace *pEGFace, std::vector<int> &regionIDFromEG);

// ---- 7.2 面/边分类与周期属性
// ---- 7.2 Face/Edge Classification and Periodicity Flags

/**
 * @brief 获取几何面的类型（边界、内部、连接）。
 * Retrieve the classification type of a geometric face (boundary, internal, or interface/connecting).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceType(EGFace *pEGFace, TianShuMeshEGFaceType &pTianShuMeshEGFaceType);

/**
 * @brief 读取几何面的拓扑朝向（sense）。
 * Retrieve the topological orientation sense of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceSense(EGFace *pEGFace, int &sense);

/**
 * @brief 获取几何面的周期类型。
 * Retrieve the periodicity type of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFacePeriodType(EGFace *pEGFace, TianShuMeshEGPeriodType &pPeriodType);

/**
 * @brief 获取几何面的非封闭类型。
 * Retrieve the non-closed periodicity type of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceNoClosedType(EGFace *pEGFace, TianShuMeshEGNoClosedType &pNoClosedType);

/**
 * @brief 获取几何面上各几何边的缝合边（Seam）周期类型。
 * Retrieve the seam periodicity types of edges on a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeSeamTypeFromFace(EGFace *pEGFace, std::map<int, TianShuMeshEGPeriodType> &pSeamType);

/**
 * @brief 获取几何面上各几何边的非封闭类型。
 * Retrieve the non-closed types of edges on a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeNoClosedTypeFromFace(EGFace *pEGFace, std::map<int, TianShuMeshEGNoClosedType> &pSNoClosedType);

// ---- 7.3 环（EGLoop）与半边（EGCoedge）查询与构建
// ---- 7.3 Loop (EGLoop) and Coedge (EGCoedge) Queries and Construction

/**
 * @brief 建立几何面的环拓扑结构。
 * Build the loop topology structure for a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityCreateEGLoopToEGFace(EGFace *pEGFace);

/**
 * @brief 建立几何面的环拓扑结构（考虑 FACE 朝向）。
 * Build the loop topology structure for a geometric face while accounting for FACE orientation.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityCreateEGLoopToEGFaceActually(EGFace *pEGFace);

/**
 * @brief 清除几何面已构建的环拓扑结构。
 * Release and clear the loop topology structure of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityReleaseEGLoop(EGFace *pEGFace);

/**
 * @brief 获取几何面的完整环（EGLoop）指针列表。
 * Retrieve the complete list of loop (EGLoop) pointers of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetLoopFromEG(EGFace *pEGFace, std::vector<EGLoop *> &faceLoopFromEG);

/**
 * @brief 获取几何面的完整环有向边属性列表。
 * Retrieve the complete loop coedge attribute lists of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetLoopFromEG(EGFace *pEGFace, std::vector<std::vector<LoopCoedge>> &completeLoop);

/**
 * @brief 获取一个几何环的类型（外环、内环、连接环）。
 * Retrieve the classification type of a geometric loop (outer loop, inner loop, or connecting loop).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetLoopTypeFromEG(EGLoop *pEGLoop, TianShuMeshEGLoopType &loopType);

/**
 * @brief 获取一个几何环包含的所有有向边（EGCoedge）。
 * Retrieve all oriented coedges (EGCoedge) belonging to a geometric loop.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetCoedgeFromEG(EGLoop *pEGLoop, std::vector<EGCoedge *> &coedgeFromEG);

/**
 * @brief 获取一个有向边（EGCoedge）的所有属性。
 * Retrieve all attributes of an oriented coedge (EGCoedge).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGCoedgeAttribute(EGCoedge *pEGCoedge, LoopCoedge &attribute);

/**
 * @brief 根据几何有向边计算离散顶点的参数坐标及起止端点的黎曼度量张量。
 * Compute parametric coordinates along a geometric coedge together with the start and end Riemannian metric tensors.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetParamCoordsFromEGCoedge(EGFace *pEGFace, EGCoedge *pEGCoedge, const std::vector<std::pair<double, double>> &tParamVertices, const std::vector<ComboToInt> &realEdges,
                                                    std::vector<std::pair<ComToPoint, double>> &vertexParamCoords, ComToTensor &startRiemannianMetric, ComToTensor &endRiemannianMetric);

/**
 * @brief 根据几何有向边与已知三维离散点计算参数坐标及起止端点的黎曼度量张量。
 * Compute parametric coordinates along a geometric coedge from given 3D points together with the start and end Riemannian metric tensors.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetParamCoordsFromEGCoedge(EGFace *pEGFace, EGCoedge *pEGCoedge, const std::vector<ComPoint> &tParamVerticesPoint, const std::vector<std::pair<double, double>> &tParamVertices, const std::vector<ComboToInt> &realEdges,
                                                    std::vector<std::pair<ComToPoint, double>> &vertexParamCoords, ComToTensor &startRiemannianMetric, ComToTensor &endRiemannianMetric);

/**
 * @brief 根据几何有向边与已知三维离散点读取参数坐标。
 * Retrieve parametric coordinates along a geometric coedge from given 3D discrete vertices.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetParamCoordsFromEGCoedge(EGFace *pEGFace, EGCoedge *pEGCoedge, const std::vector<ComPoint> &tParamVerticesPoint, const std::vector<std::pair<double, double>> &tParamVertices, const std::vector<ComboToInt> &realEdges,
                                                    std::vector<std::pair<ComToPoint, double>> &vertexParamCoords);

// =============================== 8. 几何求值、曲率、投影与空间判定 ===============================
// =============================== 8. Geometry Evaluation, Curvature, Projection, and Containment ===============================

// ---- 8.1 几何边（EGEdge）求值、弧长、曲率与投影
// ---- 8.1 Geometric Edge (EGEdge) Evaluation, Arc Length, Curvature, and Projection

/**
 * @brief 获取几何边的参数范围（通过边指针）。
 * Retrieve the parameter range of a geometric edge by edge pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeParamRang(EGEdge *pEGEdge, double &minParamRang, double &maxParamRang);

/**
 * @brief 获取几何边的参数范围（通过模型与边 ID）。
 * Retrieve the parameter range of a geometric edge by model and edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeParamRang(EModel *pEModel, const int &edgeID, double &minParamRang, double &maxParamRang);

/**
 * @brief 查找几何边在指定几何面对应有向边上的起始与终止参数坐标。
 * Retrieve the start and end parameter coordinates of a geometric edge along its coedge on a specified geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeParamRangeInEGFace(EGFace *pEGFace, EGEdge *pEGEdge, double &startParamPosition, double &endParamPosition);

/**
 * @brief 获取几何边上指定参数位置对应的三维空间坐标（通过边指针）。
 * Evaluate the 3D position at a given parameter on a geometric edge by edge pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdge3DPosition(EGEdge *pEGEdge, const double &paramPosition, double &xPosition, double &yPosition, double &zPosition);

/**
 * @brief 获取几何边上指定参数位置对应的三维空间坐标（通过模型与边 ID）。
 * Evaluate the 3D position at a given parameter on a geometric edge by model and edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdge3DPosition(EModel *pEModel, const int &edgeID, const double &paramPosition, double &xPosition, double &yPosition, double &zPosition);

/**
 * @brief 获取几何边上指定参数位置的一阶导数幅值（通过边指针）。
 * Evaluate the magnitude of the first-order derivative at a given parameter on a geometric edge by edge pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeDerivateMagnitude(EGEdge *pEGEdge, const double &paramPosition, double &derivateMagnitude);

/**
 * @brief 获取几何边上指定参数位置的一阶导数幅值（通过模型与边 ID）。
 * Evaluate the magnitude of the first-order derivative at a given parameter on a geometric edge by model and edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeDerivateMagnitude(EModel *pEModel, const int &edgeID, const double &paramPosition, double &derivateMagnitude);

/**
 * @brief 获取几何边上两个参数位置之间的曲线代数长度（通过边指针）。
 * Compute the signed (algebraic) arc length between two parameter positions on a geometric edge by edge pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeLength(EGEdge *pEGEdge, const double &paramPosition1, const double &paramPosition2, double &edgeLength);

/**
 * @brief 获取几何边上两个参数位置之间的曲线代数长度（通过模型与边 ID）。
 * Compute the signed (algebraic) arc length between two parameter positions on a geometric edge by model and edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeLength(EModel *pEModel, const int &edgeID, const double &paramPosition1, const double &paramPosition2, double &edgeLength);

/**
 * @brief 获取几何边上指定参数坐标处的曲率（通过边指针）。
 * Compute the curvature at a given parameter coordinate on a geometric edge by edge pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeCurvature(EGEdge *pEGEdge, const double &paramPosition, double &maxCurvature);

/**
 * @brief 获取几何边上指定参数坐标处的曲率（通过模型与边 ID）。
 * Compute the curvature at a given parameter coordinate on a geometric edge by model and edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeCurvature(EModel *pEModel, const int &edgeID, const double &paramPosition, double &maxCurvature);

/**
 * @brief 获取几何边上指定空间坐标处的曲率（通过边指针）。
 * Compute the curvature at a given 3D position on a geometric edge by edge pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeCurvature(EGEdge *pEGEdge, const double &xPosition, const double &yPosition, const double &zPosition, double &maxCurvature);

/**
 * @brief 获取几何边上指定空间坐标处的曲率（通过模型与边 ID）。
 * Compute the curvature at a given 3D position on a geometric edge by model and edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeCurvature(EModel *pEModel, const int &edgeID, const double &xPosition, const double &yPosition, const double &zPosition, double &maxCurvature);

/**
 * @brief 获取几何边上三维空间坐标对应的参数坐标（通过边指针）。
 * Compute the parameter coordinate corresponding to a 3D position on a geometric edge by edge pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeParamPosition(EGEdge *pEGEdge, double &paramPosition, const double &xPosition, const double &yPosition, const double &zPosition);

/**
 * @brief 获取几何边上三维空间坐标对应的参数坐标（通过模型与边 ID）。
 * Compute the parameter coordinate corresponding to a 3D position on a geometric edge by model and edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGEdgeParamPosition(EModel *pEModel, const int &edgeID, double &paramPosition, const double &xPosition, const double &yPosition, const double &zPosition);

/**
 * @brief 将空间点投影至裁剪几何边。
 * Project a 3D point onto a trimmed geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API bool EGEntityProjectPointToTrimmedEdge(EGEdge *pEGEdge,
                                                    const ComPoint &inputPoint,
                                                    EModelTrimmedEdgeProjectionResult &result);

// ---- 8.2 几何面（EGFace）包围盒、面积、求值、法向、曲率与投影
// ---- 8.2 Geometric Face (EGFace) Bounds, Area, Evaluation, Normal, Curvature, and Projection

/**
 * @brief 获取包含几何面的包围盒最小与最大端点坐标。
 * Retrieve the minimum and maximum corner points of the bounding box enclosing a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceBoxPoints(EGFace *pEGFace, ComPoint &minPoint, ComPoint &maxPoint);

/**
 * @brief 计算几何面的面积。
 * Compute the surface area of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceArea(EGFace *face, double &area);

/**
 * @brief 获取几何面的 UV 参数范围（通过面指针）。
 * Retrieve the UV parameter range of a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceParamRang(EGFace *pEGFace, double &uMinParamRang, double &uMaxParamRang, double &vMinParamRang, double &vMaxParamRang);

/**
 * @brief 获取几何面的 UV 参数范围（通过模型与面 ID）。
 * Retrieve the UV parameter range of a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceParamRang(EModel *pEModel, const int &faceID, double &uMinParamRang, double &uMaxParamRang, double &vMinParamRang, double &vMaxParamRang);

/**
 * @brief 获取几何面在 U、V 方向上的参数周期。
 * Retrieve the U and V parameter periods of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceParamPeriod(EGFace *pEGFace, double &uPeriod, double &vPeriod);

/**
 * @brief 获取几何面上指定参数位置对应的三维空间坐标（通过面指针）。
 * Evaluate the 3D position at a given UV parameter on a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFace3DPosition(EGFace *pEGFace, const double &paramUPosition, const double &paramVPosition, double &xPosition, double &yPosition, double &zPosition);

/**
 * @brief 获取几何面上指定参数位置对应的三维空间坐标（通过模型与面 ID）。
 * Evaluate the 3D position at a given UV parameter on a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFace3DPosition(EModel *pEModel, const int &faceID, const double &paramUPosition, const double &paramVPosition, double &xPosition, double &yPosition, double &zPosition);

/**
 * @brief 获取几何面上指定参数位置的三维空间坐标与一阶偏导数。
 * Evaluate the 3D position and first-order partial derivatives at a given UV parameter on a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFace3DPositionAndDerivate(EGFace *pEGFace, const double &paramUPosition, const double &paramVPosition,
                                                        double &xPosition, double &yPosition, double &zPosition,
                                                        double &xuDerivate, double &xvDerivate,
                                                        double &yuDerivate, double &yvDerivate,
                                                        double &zuDerivate, double &zvDerivate);

/**
 * @brief 获取几何面上指定参数位置的一阶偏导数（通过面指针）。
 * Evaluate the first-order partial derivatives at a given UV parameter on a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceDerivate(EGFace *pEGFace, const double &paramUPosition, const double &paramVPosition, double &xuDerivate, double &xvDerivate, double &yuDerivate, double &yvDerivate, double &zuDerivate, double &zvDerivate);

/**
 * @brief 获取几何面上指定参数位置的一阶偏导数（通过模型与面 ID）。
 * Evaluate the first-order partial derivatives at a given UV parameter on a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceDerivate(EModel *pEModel, const int &faceID, const double &paramUPosition, const double &paramVPosition, double &xuDerivate, double &xvDerivate, double &yuDerivate, double &yvDerivate, double &zuDerivate, double &zvDerivate);

/**
 * @brief 线程安全地获取几何面上指定参数位置的一阶偏导数。
 * Thread-safely evaluate the first-order partial derivatives at a given UV parameter on a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityParallelGetEGFaceDerivate(EGFace *pEGFace, const double &paramUPosition, const double &paramVPosition, double &xuDerivate, double &xvDerivate, double &yuDerivate, double &yvDerivate, double &zuDerivate, double &zvDerivate);

/**
 * @brief 计算给定参数坐标点在几何面上的原始黎曼度量张量。
 * Compute the original Riemannian metric tensor at a given UV parametric position on a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void CalculateRiemannianMetric(EGFace *pEGFace, const double &paramUPosition, const double &paramVPosition, ComToTensor &riemannianMetric);

/**
 * @brief 获取几何面上指定空间点处的法向量（通过面指针）。
 * Compute the surface normal vector at a 3D point on a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFacePointNormal(EGFace *pEGFace, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xNormal, double &yNormal, double &zNormal);

/**
 * @brief 获取几何面上指定空间点处的法向量（通过模型与面 ID）。
 * Compute the surface normal vector at a 3D point on a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFacePointNormal(EModel *pEModel, const int &faceID, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xNormal, double &yNormal, double &zNormal);

/**
 * @brief 获取包含 FACE 朝向（sense）的几何面拓扑法向量。
 * Compute the topological normal vector on a geometric face incorporating its FACE sense.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceOrientedPointNormal(EGFace *pEGFace, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xNormal, double &yNormal, double &zNormal);

/**
 * @brief 查询将参数域正向三角形导出为 FACE 拓扑方向时是否需要交换角点 1 与角点 2。
 * Query whether corner vertices 1 and 2 need to be swapped when exporting a positively oriented parametric triangle to match the FACE topological orientation.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceExportWindingSwap(EGFace *pEGFace, bool &shouldSwap);

/**
 * @brief 计算几何面上指定空间坐标处的最大曲率（传入面指针）。
 * Compute the maximum curvature at a 3D position on a geometric face given the face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvature(EGFace *pEGFace, const double &xPosition, const double &yPosition,
                                            const double &zPosition, double &maxCurvature);

/**
 * @brief 计算几何面上指定参数坐标处的最大曲率（传入面指针）。
 * Compute the maximum curvature at a UV parameter on a geometric face given the face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvature(EGFace *pEGFace, const double &uParam, const double &vParam,
                                            double &maxCurvature);

/**
 * @brief 计算几何面上指定参数坐标处的最大曲率（传入模型与面 ID）。
 * Compute the maximum curvature at a UV parameter on a geometric face given the model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvature(EModel *pEModel, const int &faceID, const double &uParam,
                                            const double &vParam, double &maxCurvature);

/**
 * @brief 计算几何面上指定空间坐标处的最大曲率（传入模型与面 ID）。
 * Compute the maximum curvature at a 3D position on a geometric face given the model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvature(EModel *pEModel, const int &faceID, const double &xPosition,
                                            const double &yPosition, const double &zPosition, double &maxCurvature);

/**
 * @brief 获取几何面上指定参数坐标处的两个主曲率及对应主方向（通过面指针）。
 * Compute the two principal curvatures and principal directions at a UV parameter on a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvatures(EGFace *pEGFace, const double &uParam, const double &vParam, double &curvature1, ComVtr &direction1, double &curvature2, ComVtr &direction2);

/**
 * @brief 获取几何面上指定空间坐标处的两个主曲率及对应主方向（通过面指针）。
 * Compute the two principal curvatures and principal directions at a 3D position on a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvatures(EGFace *pEGFace, const double &xPosition, const double &yPosition, const double &zPosition, double &curvature1, ComVtr &direction1, double &curvature2, ComVtr &direction2);

/**
 * @brief 获取几何面上指定参数坐标处的两个主曲率及对应主方向（通过模型与面 ID）。
 * Compute the two principal curvatures and principal directions at a UV parameter on a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvatures(EModel *pEModel, const int &faceID, const double &uParam, const double &vParam, double &curvature1, ComVtr &direction1, double &curvature2, ComVtr &direction2);

/**
 * @brief 获取几何面上指定空间坐标处的两个主曲率及对应主方向（通过模型与面 ID）。
 * Compute the two principal curvatures and principal directions at a 3D position on a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceCurvatures(EModel *pEModel, const int &faceID, const double &xPosition, const double &yPosition, const double &zPosition, double &curvature1, ComVtr &direction1, double &curvature2, ComVtr &direction2);

/**
 * @brief 获取几何面上三维空间坐标对应的 UV 参数坐标（通过面指针）。
 * Compute the UV parameter coordinates corresponding to a 3D position on a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceParamPosition(EGFace *pEGFace, double &paramUPosition, double &paramVPosition, const double &xPosition, const double &yPosition, const double &zPosition);

/**
 * @brief 获取几何面上三维空间坐标对应的 UV 参数坐标（通过模型与面 ID）。
 * Compute the UV parameter coordinates corresponding to a 3D position on a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceParamPosition(EModel *pEModel, const int &faceID, double &paramUPosition, double &paramVPosition, const double &xPosition, const double &yPosition, const double &zPosition);

/**
 * @brief 获取几何面上最接近空间测试点的投影点坐标及法向量（通过面指针）。
 * Compute the closest projected point and surface normal on a geometric face from a 3D test point by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceClosePoint(EGFace *pEGFace, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xPositionClose, double &yPositionClose, double &zPositionClose, double &xNormal, double &yNormal, double &zNormal);

/**
 * @brief 获取几何面上最接近空间测试点的投影点坐标（通过面指针）。
 * Compute the closest projected point on a geometric face from a 3D test point by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceClosePoint(EGFace *pEGFace, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xPositionClose, double &yPositionClose, double &zPositionClose);

/**
 * @brief 获取几何面上最接近空间测试点的投影点坐标及法向量（通过模型与面 ID）。
 * Compute the closest projected point and surface normal on a geometric face from a 3D test point by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceClosePoint(EModel *pEModel, const int &faceID, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xPositionClose, double &yPositionClose, double &zPositionClose, double &xNormal, double &yNormal, double &zNormal);

/**
 * @brief 获取几何面上最接近空间测试点的投影点坐标（通过模型与面 ID）。
 * Compute the closest projected point on a geometric face from a 3D test point by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEGFaceClosePoint(EModel *pEModel, const int &faceID, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xPositionClose, double &yPositionClose, double &zPositionClose);

/**
 * @brief 将空间点投影至裁剪几何面。
 * Project a 3D point onto a trimmed geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API bool EGEntityProjectPointToTrimmedFace(EGFace *pEGFace,
                                                    const ComPoint &inputPoint,
                                                    EModelTrimmedFaceProjectionResult &result);

/**
 * @brief 仅计算空间点到裁剪面的精确最短距离，跳过未使用的法向与内部包含查询。
 * Compute only the exact shortest distance from a 3D point to a trimmed face, skipping unused normal and containment queries.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API bool EGEntityDistanceToTrimmedFace(EGFace *pEGFace,
                                               const ComPoint &inputPoint,
                                               double &distance);

/**
 * @brief 利用已知参数坐标核验三维点是否严格落在裁剪面内部（免除全局反求与边界边投影）。
 * Verify whether a 3D point lies strictly inside a trimmed face using known parametric coordinates without global inversion or boundary projection.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API bool EGEntityIsPointStrictlyInsideFace(EGFace *pEGFace, const ComPoint &point,
                                                   double u, double v);

/**
 * @brief 判断空间一点是否位于几何面上（通过面指针）。
 * Determine whether a 3D point lies on a geometric face by face pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityPointAndEGFaceRelationship(EGFace *pEGFace, const double &xPosition, const double &yPosition, const double &zPosition, bool &flagRelationship);

/**
 * @brief 判断空间一点是否位于几何面上（通过模型与面 ID）。
 * Determine whether a 3D point lies on a geometric face by model and face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityPointAndEGFaceRelationship(EModel *pEModel, const int &faceID, const double &xPosition, const double &yPosition, const double &zPosition, bool &flagRelationship);

// ---- 8.3 几何体（EGRegion）空间判定与辅助几何投影
// ---- 8.3 Geometric Region (EGRegion) Containment and Helper Projections

/**
 * @brief 判定空间点在几何体内的包含关系。
 * Classify the containment relationship of a 3D point with respect to a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API EModelRegionPointContainment EGEntityClassifyPointInRegion(EGRegion *pEGRegion,
                                                                        const ComPoint &point);

/**
 * @brief 返回材料相对底层曲面法向所在的一侧，以 +1 或 -1 表示。
 * Determine which side of the underlying surface normal contains the region material, indicated by +1 or -1.
 * @details 底层曲面须为精确平面，所属实体的变换须为恒等变换，且仅有一个 CELL3D 使用该面；失败时将 materialSide 置零。
 * Requires an exact planar underlying surface, an identity entity transform, and a single CELL3D using the face; sets materialSide to 0 on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API bool EGEntityGetPlanarFaceRegionMaterialSide(EGFace *face,
                                                        EGRegion *region,
                                                        int &materialSide);

/**
 * @brief 将空间一点投影到指定平面上（底层依赖 geom_utl.hxx）。
 * Project a 3D point onto a plane (implemented via geom_utl.hxx).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void GeomCalculatGetPointProToPlane(const double &xRoot, const double &yRoot, const double &zRoot, const double &xNormal, const double &yNormal, const double &zNormal, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xPositionClose, double &yPositionClose, double &zPositionClose);

/**
 * @brief 将空间一点投影到指定空间直线上（底层依赖 geom_utl.hxx）。
 * Project a 3D point onto a 3D line (implemented via geom_utl.hxx).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void GeomCalculatGetPointProToLine(const double &xRoot, const double &yRoot, const double &zRoot, const double &xDirection, const double &yDirection, const double &zDirection, const double &xPositionTest, const double &yPositionTest, const double &zPositionTest, double &xPositionClose, double &yPositionClose, double &zPositionClose);

// =============================== 9. 周期面匹配专项接口 ===============================
// =============================== 9. Periodic Face Matching APIs ===============================

/**
 * @brief 按映射表重编号周期面；每个被引用的外部编号都须有对应项，未引用的表项会被忽略。
 * Remap periodic face requests using an ID mapping table; every referenced external ID must have an entry, while unreferenced entries are ignored.
 * @details 外部编号须非负，映射目标须为当前模型中的 EGFace。几何校验由准备或解析接口完成。成功返回 0，失败返回 -1 并给出结构化错误。成功后才替换输出，允许输入和输出引用同一容器。CAD 修复或拓扑改变后须重建映射。
 * External IDs must be non-negative and mapped targets must be valid EGFaces in the current model. Geometric validation is performed by the prepare or resolve APIs. Returns 0 on success, or -1 with structured errors on failure. Output is replaced only on success, and input/output may alias the same container. The mapping must be rebuilt after CAD repair or topology changes.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelRemapPeriodicFaces(EModel *model, const std::vector<PeriodicFaceMatch> &requests,
                                        const std::map<int, int> &externalToCurrentFaceIDs,
                                        std::vector<PeriodicFaceMatch> &output, std::vector<PeriodicMeshError> &errors);

/**
 * @brief 按修复后的当前 EGFace 编号解析周期面；仅在全部请求、裁剪几何和约束环均通过检查后替换输出。
 * Resolve periodic faces using current repaired EGFace IDs; replaces output only after all requests, trimmed geometry, and constraint loops pass validation.
 * @details 面编号必须来自当前已修复或已构建非流形拓扑的模型。
 * Face IDs must originate from the current repaired model or a model with built non-manifold topology.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API int EModelResolvePeriodicFaces(EModel *model, const std::vector<PeriodicFaceMatch> &requests,
                                          PeriodicGeometryPlan &output, std::vector<PeriodicMeshError> &errors);

/**
 * @brief 为平面、直边且未使用容差拓扑的快速路径提取精确 CAD 数据指纹，供同一进程内复核。
 * Extract an exact CAD fingerprint stamp for the fast path (planar faces, straight edges, no tolerant topology) for in-process verification.
 * @details 其他几何、容差拓扑和参数曲线须使用完整解析流程。重新生成的 EGLoop、EGCoedge 包装对象以及网格挂接表均不能作为 CAD 身份标识。
 * Other geometries, tolerant topologies, and parametric curves must use the full resolution pipeline. Regenerated EGLoop/EGCoedge wrappers and mesh-attachment tables cannot serve as CAD identity tokens.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API bool EModelGetPeriodicPlanStamp(EModel *model, std::vector<std::uint64_t> &stamp);

// =============================== 10. 高级引擎配合与内部接口区 ===============================
// =============================== 10. Advanced Engine Hooks and Internal APIs ===============================

// ---- 10.1 网格实体反挂接表（供网格生成器回写）
// ---- 10.1 Mesh Entity Back-Link Tables (for Mesh Generator Writeback)

/**
 * @brief 设置几何点直接对应的单个网格点 ID。
 * Associate a single mesh vertex ID directly with a geometric vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGVertex *pEGVertex, const int &vertexIDFromEM);

/**
 * @brief 设置几何点直接对应的网格点 ID 列表。
 * Associate a list of mesh vertex IDs directly with a geometric vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGVertex *pEGVertex, const std::vector<int> &vertexIDFromEM);

/**
 * @brief 获取几何点直接对应的网格点 ID 列表。
 * Retrieve the mesh vertex IDs directly associated with a geometric vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEM(EGVertex *pEGVertex, std::vector<int> &vertexIDFromEM);

/**
 * @brief 清空几何点直接对应的网格点关联。
 * Clear mesh vertex associations of a geometric vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearVertexFromEM(EGVertex *pEGVertex);

/**
 * @brief 设置几何边包含的单个网格点 ID。
 * Associate a single mesh vertex ID with a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGEdge *pEGEdge, const int &vertexIDFromEM);

/**
 * @brief 设置几何边包含的网格点 ID 列表。
 * Associate a list of mesh vertex IDs with a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGEdge *pEGEdge, const std::vector<int> &vertexIDFromEM);

/**
 * @brief 获取几何边包含的网格点 ID 列表。
 * Retrieve the mesh vertex IDs associated with a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEM(EGEdge *pEGEdge, std::vector<int> &vertexIDFromEM);

/**
 * @brief 清空几何边包含的网格点关联。
 * Clear mesh vertex associations of a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearVertexFromEM(EGEdge *pEGEdge);

/**
 * @brief 设置几何边包含的单个网格边 ID。
 * Associate a single mesh edge ID with a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetEdgeFromEM(EGEdge *pEGEdge, const int &edgeIDFromEM);

/**
 * @brief 设置几何边包含的网格边 ID 列表。
 * Associate a list of mesh edge IDs with a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetEdgeFromEM(EGEdge *pEGEdge, const std::vector<int> &edgeIDFromEM);

/**
 * @brief 获取几何边包含的网格边 ID 列表。
 * Retrieve the mesh edge IDs associated with a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEdgeFromEM(EGEdge *pEGEdge, std::vector<int> &edgeIDFromEM);

/**
 * @brief 清空几何边包含的网格边关联。
 * Clear mesh edge associations of a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearEdgeFromEM(EGEdge *pEGEdge);

/**
 * @brief 设置几何面包含的单个网格点 ID。
 * Associate a single mesh vertex ID with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGFace *pEGFace, const int &vertexIDFromEM);

/**
 * @brief 设置几何面包含的网格点 ID 列表。
 * Associate a list of mesh vertex IDs with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGFace *pEGFace, const std::vector<int> &vertexIDFromEM);

/**
 * @brief 获取几何面包含的网格点 ID 列表。
 * Retrieve the mesh vertex IDs associated with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEM(EGFace *pEGFace, std::vector<int> &vertexIDFromEM);

/**
 * @brief 清空几何面包含的网格点关联。
 * Clear mesh vertex associations of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearVertexFromEM(EGFace *pEGFace);

/**
 * @brief 设置几何面包含的单个网格边 ID。
 * Associate a single mesh edge ID with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetEdgeFromEM(EGFace *pEGFace, const int &edgeIDFromEM);

/**
 * @brief 设置几何面包含的网格边 ID 列表。
 * Associate a list of mesh edge IDs with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetEdgeFromEM(EGFace *pEGFace, const std::vector<int> &edgeIDFromEM);

/**
 * @brief 获取几何面包含的网格边 ID 列表。
 * Retrieve the mesh edge IDs associated with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEdgeFromEM(EGFace *pEGFace, std::vector<int> &edgeIDFromEM);

/**
 * @brief 清空几何面包含的网格边关联。
 * Clear mesh edge associations of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearEdgeFromEM(EGFace *pEGFace);

/**
 * @brief 设置几何面包含的单个网格面 ID。
 * Associate a single mesh face ID with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetFaceFromEM(EGFace *pEGFace, const int &faceIDFromEM);

/**
 * @brief 设置几何面包含的网格面 ID 列表。
 * Associate a list of mesh face IDs with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetFaceFromEM(EGFace *pEGFace, const std::vector<int> &faceIDFromEM);

/**
 * @brief 获取几何面包含的网格面 ID 列表。
 * Retrieve the mesh face IDs associated with a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetFaceFromEM(EGFace *pEGFace, std::vector<int> &faceIDFromEM);

/**
 * @brief 清空几何面包含的网格面关联。
 * Clear mesh face associations of a geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearFaceFromEM(EGFace *pEGFace);

/**
 * @brief 设置几何体包含的单个网格点 ID。
 * Associate a single mesh vertex ID with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGRegion *pEGRegion, const int &vertexIDFromEM);

/**
 * @brief 设置几何体包含的网格点 ID 列表。
 * Associate a list of mesh vertex IDs with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetVertexFromEM(EGRegion *pEGRegion, const std::vector<int> &vertexIDFromEM);

/**
 * @brief 获取几何体包含的网格点 ID 列表。
 * Retrieve the mesh vertex IDs associated with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetVertexFromEM(EGRegion *pEGRegion, std::vector<int> &vertexIDFromEM);

/**
 * @brief 清空几何体包含的网格点关联。
 * Clear mesh vertex associations of a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearVertexFromEM(EGRegion *pEGRegion);

/**
 * @brief 设置几何体包含的单个网格边 ID。
 * Associate a single mesh edge ID with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetEdgeFromEM(EGRegion *pEGRegion, const int &edgeIDFromEM);

/**
 * @brief 设置几何体包含的网格边 ID 列表。
 * Associate a list of mesh edge IDs with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetEdgeFromEM(EGRegion *pEGRegion, const std::vector<int> &edgeIDFromEM);

/**
 * @brief 获取几何体包含的网格边 ID 列表。
 * Retrieve the mesh edge IDs associated with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetEdgeFromEM(EGRegion *pEGRegion, std::vector<int> &edgeIDFromEM);

/**
 * @brief 清空几何体包含的网格边关联。
 * Clear mesh edge associations of a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearEdgeFromEM(EGRegion *pEGRegion);

/**
 * @brief 设置几何体包含的单个网格面 ID。
 * Associate a single mesh face ID with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetFaceFromEM(EGRegion *pEGRegion, const int &faceIDFromEM);

/**
 * @brief 设置几何体包含的网格面 ID 列表。
 * Associate a list of mesh face IDs with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetFaceFromEM(EGRegion *pEGRegion, const std::vector<int> &faceIDFromEM);

/**
 * @brief 获取几何体包含的网格面 ID 列表。
 * Retrieve the mesh face IDs associated with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetFaceFromEM(EGRegion *pEGRegion, std::vector<int> &faceIDFromEM);

/**
 * @brief 清空几何体包含的网格面关联。
 * Clear mesh face associations of a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearFaceFromEM(EGRegion *pEGRegion);

/**
 * @brief 设置几何体包含的单个网格体 ID。
 * Associate a single mesh region ID with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetRegionFromEM(EGRegion *pEGRegion, const int &regionIDFromEM);

/**
 * @brief 设置几何体包含的网格体 ID 列表。
 * Associate a list of mesh region IDs with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntitySetRegionFromEM(EGRegion *pEGRegion, const std::vector<int> &regionIDFromEM);

/**
 * @brief 获取几何体包含的网格体 ID 列表。
 * Retrieve the mesh region IDs associated with a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityGetRegionFromEM(EGRegion *pEGRegion, std::vector<int> &regionIDFromEM);

/**
 * @brief 清空几何体包含的网格体关联。
 * Clear mesh region associations of a geometric region.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityClearRegionFromEM(EGRegion *pEGRegion);

// ---- 10.2 单面调试导出与测试接口
// ---- 10.2 Single-Face Diagnostic Export and Test APIs

/**
 * @brief 写出单独的几何面（处理后的几何面）；目录末尾有无分隔符、文件名有无 `.sat` 均可。
 * Export a single processed geometric face to a SAT file; tolerates optional trailing directory separators and optional `.sat` extension.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityWriteEGFace(EGFace *pEGFace, const std::string &projectPath, const std::string &satName);

/**
 * @brief 写出单独的几何面（处理前的原始几何面）；目录末尾有无分隔符、文件名有无 `.sat` 均可。
 * Export a single unprocessed geometric face to a SAT file; tolerates optional trailing directory separators and optional `.sat` extension.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityWriteEGFace(EModel *pEModel, EGFace *pEGFace, const std::string &projectPath, const std::string &satName);

/**
 * @brief 输出原始模型中指定编号范围内的所有面；目录末尾有无分隔符、文件名有无 `.sat` 均可。
 * Export all faces within a specified ID range from the original ACIS model; tolerates optional trailing directory separators and optional `.sat` extension.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityWriteOrigialEGFace(ENTITY_LIST &originalModel, const int &startOrigialFaceID, const int &endOrigialFaceID, const std::string &projectPath, const std::string &satName);

/**
 * @brief 几何边相关内部测试接口。
 * Internal geometry test helper for a geometric edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API void EGEntityTest(EGEdge *pEGEdge);

// ---- 10.3 引擎内部接口（TISINTERNAL）
// ---- 10.3 Engine-Internal APIs (TISINTERNAL)

#ifdef TISINTERNAL
/**
 * @brief 验证当前 CAD 直边的完整支撑直线位于当前面的轴对齐支撑平面上。
 * Verify that the complete supporting line of a straight CAD edge lies on the axis-aligned supporting plane of a planar face.
 * @details 仅接受解析直线、解析平面和恒等实体变换；直接比较原生定义，容差缝隙无法通过此检查。
 * Accepts only analytic lines, analytic planes, and identity entity transforms; compares native definitions directly so tolerant gaps will not pass this check.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MODEL_API bool EGEntityIsStraightEdgeOnPlanarFace(EGEdge *edge, EGFace *face);
#endif

#endif // TIANSHUMESH_COMLIB_EMODEL_H_
