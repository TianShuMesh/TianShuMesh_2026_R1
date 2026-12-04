// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ESurfMeshGenerate.h
 * @brief 二维网格生成。
 * 2D surface mesh generation.
 * @author 大型电磁工业软件教育部重点实验室
 */

// 错误信息码：-1。
// Error message code: -1.

#ifndef TIANSHUMESH_COMLIB_ESURFMESHGENERATE_H_
#define TIANSHUMESH_COMLIB_ESURFMESHGENERATE_H_

#ifdef ESURFMESHGENERATE_EXPORTS
#define E_SURF_MESH_GENERATE_API _declspec(dllexport)
#else
#define E_SURF_MESH_GENERATE_API _declspec(dllimport)
#endif

#include "ComConstants.h"

class ESurfMeshGenerate;

class EMesh;
class EModel;
class EMeshAttribute;
class ComLogger;

// =============================== 1. 生命周期管理 ===============================
// =============================== 1. Lifecycle Management ===============================

/**
 * @brief 创建曲面网格生成器，并绑定日志记录器。
 * Create a surface mesh generator and bind the logger.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_SURF_MESH_GENERATE_API ESurfMeshGenerate *ESurfMeshGenerateNew(ComLogger *pLogger);

/**
 * @brief 释放曲面网格生成器。
 * Release the surface mesh generator.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_SURF_MESH_GENERATE_API void ESurfMeshGenerateDelete(ESurfMeshGenerate *&pESurfMeshGenerate);

// =============================== 2. 参数配置与二维曲面网格生成 ===============================
// =============================== 2. Parameter Configuration and 2D Surface Mesh Generation ===============================

/**
 * @brief 使用完整自适应配置设置二维网格生成参数。
 * Set 2D surface mesh generation parameters using full adaptive sizing options.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_SURF_MESH_GENERATE_API void ESurfMeshGenerateSetParameters(ESurfMeshGenerate *pESurfMeshGenerate,
                                                             const MeshSizingOptions &meshSizingOptions);

/**
 * @brief 生成二维网格。
 * Generate a 2D surface mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_SURF_MESH_GENERATE_API void ESurfMeshGenerateGenerateSurfMesh(ESurfMeshGenerate *pESurfMeshGenerate, EModel *pEModel, EMeshAttribute *pEMeshAttribute, EMesh *pEMesh);

#endif // TIANSHUMESH_COMLIB_ESURFMESHGENERATE_H_
