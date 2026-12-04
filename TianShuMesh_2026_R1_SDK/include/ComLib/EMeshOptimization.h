// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EMeshOptimization.h
 * @brief 网格质量优化。
 * Mesh quality optimization.
 * @details 分区目录：
 * Section Table of Contents:
 * - 1. 公共质量汇总结构体
 *   1. Public Quality Summary Structure
 * - 2. 生命周期管理
 *   2. Lifecycle Management
 * - 3. 曲面与体网格质量优化
 *   3. Surface and Volume Mesh Quality Optimization
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMLIB_EMESHOPTIMIZATION_H_
#define TIANSHUMESH_COMLIB_EMESHOPTIMIZATION_H_

#ifdef EMESHOPTIMIZATION_EXPORTS
#define E_Mesh_Optimization_API _declspec(dllexport)
#else
#define E_Mesh_Optimization_API _declspec(dllimport)
#endif

#include "ComConstants.h"

#include <cstddef>
#include <vector>

class EMeshOptimization;

class EMesh;
class EModel;
class ComLogger;

// =============================== 1. 公共质量汇总结构体 ===============================
// =============================== 1. Public Quality Summary Structure ===============================

// 本次成功优化返回时的几何质量值。后续修改网格前必须丢弃，不能作为缓存校验凭据。
// Geometric quality summary returned by this successful optimization pass. It must be discarded before any subsequent mesh modification and cannot serve as a cached validation credential.
struct EMeshVolumeQualitySummary
{
    std::size_t tetrahedra = 0;
    double minimumMeanRatio = 1.0;
    std::size_t extremeThin = 0;
    bool available = false;
};

// =============================== 2. 生命周期管理 ===============================
// =============================== 2. Lifecycle Management ===============================

/**
 * @brief 创建网格优化对象，并绑定日志记录器。
 * Create a mesh optimization object and bind the logger.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Mesh_Optimization_API EMeshOptimization *EMeshOptimizationNew(ComLogger *pLogger);

/**
 * @brief 释放网格优化对象。
 * Release the mesh optimization object.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Mesh_Optimization_API void EMeshOptimizationDelete(EMeshOptimization *&pEMeshOptimization);

// =============================== 3. 曲面与体网格质量优化 ===============================
// =============================== 3. Surface and Volume Mesh Quality Optimization ===============================

/**
 * @brief 进行曲面网格质量优化。
 * Perform surface mesh quality optimization.
 * @details 周期曲面在生成体网格前支持同步 2–2 换边、Laplacian 光顺和数值光顺。CAD 边、角点及多参数域接缝上的节点保持固定。整段优化成功后统一提交并重新发布映射，失败时保留原网格。
 * Periodic surfaces support synchronized 2-2 edge swapping, Laplacian smoothing, and numerical smoothing prior to volume mesh generation. Nodes on CAD edges, corner vertices, and multi-parameter-domain seams remain fixed. Changes are committed atomically with republished mappings only after the entire optimization succeeds; the original mesh is preserved on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Mesh_Optimization_API void EMeshOptimizationRunSurfaceOpti(EMeshOptimization *pEMeshOptimization, EModel *pEModel, EMesh *pEMesh,
                                                             const SurfaceMeshOptimizationOptions &surfaceMeshOptimizationOptions,
                                                             const bool &logMeshQuality = true);

/**
 * @brief 进行体网格质量优化。
 * Perform volume mesh quality optimization.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Mesh_Optimization_API void EMeshOptimizationRunVolumeOpti(EMeshOptimization *pEMeshOptimization, EMesh *pEMesh,
                                                            const VolumeMeshOptimizationOptions &volumeMeshOptimizationOptions,
                                                            const bool &logMeshQuality = true);

/**
 * @brief 与原入口执行相同优化，成功时将最后一次残留薄元扫描的汇总传给同次调用者。
 * Perform the same optimization as the standard entry point and return the summary of the final residual sliver-element scan to the same caller on success.
 * @details 失败时 available 保持 false，tetrahedra 必须与优化压缩后的 raw region 数一致才可用。
 * On failure, available remains false; the summary is usable only when tetrahedra matches the raw region count after optimization compaction.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_Mesh_Optimization_API void EMeshOptimizationRunVolumeOptiWithQualitySummary(EMeshOptimization *pEMeshOptimization, EMesh *pEMesh,
                                                            const VolumeMeshOptimizationOptions &volumeMeshOptimizationOptions,
                                                            EMeshVolumeQualitySummary &summary, const bool &logMeshQuality = true);

#endif // TIANSHUMESH_COMLIB_EMESHOPTIMIZATION_H_
