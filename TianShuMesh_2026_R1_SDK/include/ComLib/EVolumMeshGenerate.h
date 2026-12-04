// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EVolumMeshGenerate.h
 * @brief 三维网格生成。
 * 3D volume mesh generation.
 * @details 分区目录：
 * Section Table of Contents:
 * - 1. 生命周期管理
 *   1. Lifecycle Management
 * - 2. 参数配置与三维体网格生成
 *   2. Parameter Configuration and 3D Volume Mesh Generation
 * - 3. 体网格尺寸契约审计与稳健几何谓词
 *   3. Volume Sizing Contract Audit and Robust Geometric Predicate
 * @author 大型电磁工业软件教育部重点实验室
 */

// 错误信息码：-1。
// Error message code: -1.

#ifndef TIANSHUMESH_COMLIB_EVOLUMMESHGENERATE_H_
#define TIANSHUMESH_COMLIB_EVOLUMMESHGENERATE_H_

#ifdef EVOLUMMESHGENERATE_EXPORTS
#define E_VOLUM_MESH_GENERATE_API _declspec(dllexport)
#else
#define E_VOLUM_MESH_GENERATE_API _declspec(dllimport)
#endif

#include "ComConstants.h"

#include <map>
#include <vector>
#include <unordered_set>
#include <unordered_map>

class EVolumMeshGenerate;

class EMesh;
class EModel;
class EMeshAttribute;
class ComLogger;

// =============================== 1. 生命周期管理 ===============================
// =============================== 1. Lifecycle Management ===============================

/**
 * @brief 创建体网格生成器，并绑定日志记录器。
 * Create a volume mesh generator and bind the logger.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_VOLUM_MESH_GENERATE_API EVolumMeshGenerate *EVolumMeshGenerateNew(ComLogger *pLogger);

/**
 * @brief 释放体网格生成器。
 * Release the volume mesh generator.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_VOLUM_MESH_GENERATE_API void EVolumMeshGenerateDelete(EVolumMeshGenerate *&pEVolumMeshGenerate);

// =============================== 2. 参数配置与三维体网格生成 ===============================
// =============================== 2. Parameter Configuration and 3D Volume Mesh Generation ===============================

/**
 * @brief 设置三维网格生成参数。
 * Set 3D volume mesh generation parameters.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_VOLUM_MESH_GENERATE_API void EVolumMeshGenerateSetOptiParameters(EVolumMeshGenerate *pEVolumMeshGenerate,
                                                                   const VolumMeshGenerationOptions &volumMeshGenerationOptions);

/**
 * @brief 生成三维网格。
 * Generate a 3D volume mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_VOLUM_MESH_GENERATE_API void EVolumMeshGenerateGenerateVolumMesh(EVolumMeshGenerate *pEVolumMeshGenerate, EModel *pEModel, EMeshAttribute *pEMeshAttribute, EMesh *pEMesh);

/**
 * @brief 生成三维网格，仅使用 EMesh 的面网格，不与 EModel 关联。
 * Generate a 3D volume mesh using only the surface mesh in EMesh, without associating with an EModel.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_VOLUM_MESH_GENERATE_API void EVolumMeshGenerateGenerateVolumMeshWithNoModel(EVolumMeshGenerate *pEVolumMeshGenerate, EMeshAttribute *pEMeshAttribute, EMesh *pEMesh);

// =============================== 3. 体网格尺寸契约审计与稳健几何谓词 ===============================
// =============================== 3. Volume Sizing Contract Audit and Robust Geometric Predicate ===============================

/**
 * @brief 审计最终导出所使用 EMesh 中的体源尺寸约束并记录背景查询契约。
 * Audit volume-source sizing constraints in the EMesh used for final export and record the background query contract.
 * @return EMesh 的顶点和体心采样无未满足项且查询无失败时返回 true；VTU 写出复用该 EMesh，任意 CAD 相交仍不作严格证明。
 * Returns true when vertex and cell-centroid samples of EMesh have no unsatisfied constraints and no query failures occur; VTU export reuses this EMesh, while arbitrary CAD intersections are still not strictly proved.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_VOLUM_MESH_GENERATE_API bool EVolumMeshGenerateValidateFormalVolumeContract(EMeshAttribute *pEMeshAttribute, EMesh *pEMesh);

/**
 * @brief 复用最终体网格的稳健方向谓词计算有向六倍体积，按未除以 6 的结果判正。
 * Compute the signed sixfold tetrahedral volume using the final volume mesh's robust orientation predicate, evaluating positivity before dividing by 6.
 * @return 有向六倍体积；非有限坐标或不可表示的数值结果返回 NaN。
 * Signed sixfold volume; returns NaN for non-finite coordinates or unrepresentable numerical results.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_VOLUM_MESH_GENERATE_API double EVolumMeshGenerateSignedTetraVolume6(const double coordinates[4][3]);

#endif // TIANSHUMESH_COMLIB_EVOLUMMESHGENERATE_H_
