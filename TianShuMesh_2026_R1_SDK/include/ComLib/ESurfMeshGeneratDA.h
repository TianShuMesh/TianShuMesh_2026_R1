// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ESurfMeshGeneratDA.h
 * @brief 提供前沿推进曲面网格生成器的生命周期与三角网格生成接口。
 * Provide lifecycle management and triangular mesh generation interfaces for the advancing-front surface mesh generator.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMLIB_ESURFMESHGENERATDA_H_
#define TIANSHUMESH_COMLIB_ESURFMESHGENERATDA_H_

#ifdef ESURFMESHGENERATDA_EXPORTS
#define E_SURF_MESH_GENERAT_DA_API _declspec(dllexport)
#else
#define E_SURF_MESH_GENERAT_DA_API _declspec(dllimport)
#endif

#include "ComConstants.h"

class ESurfMeshGeneratDA;

class EMesh;
class EModel;
class EMeshAttribute;
class ComLogger;

// =============================== 1. 生命周期管理 ===============================
// =============================== 1. Lifecycle Management ===============================

/**
 * @brief 使用给定的日志记录器创建前沿推进曲面网格生成器。
 * Create an advancing-front surface mesh generator using the specified logger.
 * @param pLogger 曲面网格生成器使用的日志记录器。
 * Logger used by the surface mesh generator.
 * @return 新建的生成器，由调用方通过 ESurfMeshGeneratDADelete 释放。
 * Newly created generator, which the caller must release via ESurfMeshGeneratDADelete.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_SURF_MESH_GENERAT_DA_API ESurfMeshGeneratDA *ESurfMeshGeneratDANew(ComLogger *pLogger);

/**
 * @brief 释放前沿推进曲面网格生成器，并将调用方的指针置空。
 * Release the advancing-front surface mesh generator and reset the caller's pointer to null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_SURF_MESH_GENERAT_DA_API void ESurfMeshGeneratDADelete(ESurfMeshGeneratDA *&pESurfMeshGeneratDA);

// =============================== 2. 前沿推进二维曲面网格生成 ===============================
// =============================== 2. Advancing-Front 2D Surface Mesh Generation ===============================

/**
 * @brief 根据模型和尺寸场推进曲面前沿，将生成的三角形写入目标网格。
 * Advance the surface front based on the model and sizing field, writing generated triangles into the target mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_SURF_MESH_GENERAT_DA_API void ESurfMeshGenerateGenerateSurfMeshDA(ESurfMeshGeneratDA *pESurfMeshGeneratDA, EModel *pEModel, EMeshAttribute *pEMeshAttribute, EMesh *pEMesh,
                                                                    const MeshSizingOptions &meshSizingOptions);

#endif // TIANSHUMESH_COMLIB_ESURFMESHGENERATDA_H_
