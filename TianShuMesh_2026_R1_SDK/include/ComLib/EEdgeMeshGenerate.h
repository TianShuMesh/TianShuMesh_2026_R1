// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EEdgeMeshGenerate.h
 * @brief 一维网格生成。
 * 1D edge mesh generation.
 * @author 大型电磁工业软件教育部重点实验室
 */

// 错误信息码：-1。
// Error message code: -1.

#ifndef TIANSHUMESH_COMLIB_EEDGEMESHGENERATE_H_
#define TIANSHUMESH_COMLIB_EEDGEMESHGENERATE_H_

#ifdef EEDGEMESHGENERATE_EXPORTS
#define E_EDGE_MESH_GENERATE_API _declspec(dllexport)
#else
#define E_EDGE_MESH_GENERATE_API _declspec(dllimport)
#endif

class EEdgeMeshGenerate;

class EMesh;
class EModel;
class EMeshAttribute;
class ComLogger;

// =============================== 1. 生命周期管理 ===============================
// =============================== 1. Lifecycle Management ===============================

/**
 * @brief 创建边网格生成器，并将日志记录交给 pLogger。
 * Create an edge mesh generator and delegate logging to pLogger.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_EDGE_MESH_GENERATE_API EEdgeMeshGenerate *EEdgeMeshGenerateNew(ComLogger *pLogger);

/**
 * @brief 释放边网格生成器。
 * Release the edge mesh generator.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_EDGE_MESH_GENERATE_API void EEdgeMeshGenerateDelete(EEdgeMeshGenerate *&pEEdgeMeshGenerate);

// =============================== 2. 一维边网格生成 ===============================
// =============================== 2. 1D Edge Mesh Generation ===============================

/**
 * @brief 生成一维网格。
 * Generate a 1D edge mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_EDGE_MESH_GENERATE_API void EEdgeMeshGenerateGenerateEdgeMesh(EEdgeMeshGenerate *pEEdgeMeshGenerate, EModel *pEModel, EMeshAttribute *pEMeshAttribute, EMesh *pEMesh);

#endif // TIANSHUMESH_COMLIB_EEDGEMESHGENERATE_H_
