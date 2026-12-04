// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EMesh.h
 * @brief 提供网格对象的创建、实体访问和网格数据操作接口。
 * Mesh object lifecycle, entity access, and mesh data operation APIs.
 * @details 分区目录：
 * Section Table of Contents:
 * - 1. 生命周期管理
 *   1. Lifecycle Management
 * - 2. 网格文件导入与导出
 *   2. Mesh File Import and Export
 * - 3. 网格拓扑构建与表面尺寸统计
 *   3. Mesh Topology Construction and Surface Size Statistics
 * - 4. 网格容器实体批量读写（点 / 边 / 面 / 体）
 *   4. Mesh Container Entity Storage (Vertex / Edge / Face / Region)
 * - 5. 网格实体基类转换、编号与自定义属性
 *   5. Entity Base Casting, IDs, and Dynamic Attributes
 * - 6. 单个网格实体几何与邻接读写（点 / 边 / 面 / 体）
 *   6. Per-Entity Geometry and Adjacency Access (Vertex / Edge / Face / Region)
 * - 7. 周期面匹配专项接口
 *   7. Periodic Face Matching APIs
 * - 8. 网格几何质量审计
 *   8. Mesh Geometry Quality Audit
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMLIB_EMESH_H_
#define TIANSHUMESH_COMLIB_EMESH_H_

#ifdef EMESH_EXPORTS
#define E_MESH_API _declspec(dllexport)
#else
#define E_MESH_API _declspec(dllimport)
#endif

#ifdef TISINTERNAL
#include "EMEntity.h"
#include "EMVertex.h"
#include "EMEdge.h"
#include "EMFace.h"
#include "EMRegion.h"
#endif // TISINTERNAL

#include "ComConstants.h"
#include "ComPeriodicPlan.h"

#include <cstddef>
#include <vector>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <variant>

class EMesh;
class EModel;

#ifndef TISINTERNAL
/**
 * @brief 外部调用方不透明网格实体基类桩，仅用于支持派生实体指针向 EMEntity 指针的隐式转换。
 * Opaque mesh entity base stub for external callers, used only to support implicit upcasting from derived entity pointers to EMEntity pointers.
 * @details 禁止外部构造、拷贝、移动或销毁该类型及其派生类实例；仅允许传递由 EMesh 接口返回的借用指针，禁止对其执行 sizeof、指针算术或 dynamic_cast。
 * External construction, copying, moving, and destruction of this type and its derived types are prohibited; only borrowed pointers returned by EMesh APIs may be passed, and sizeof, pointer arithmetic, and dynamic_cast are forbidden.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EMEntity
{
public:
    EMEntity() = delete;
    ~EMEntity() = delete;
    EMEntity(const EMEntity &) = delete;
    EMEntity &operator=(const EMEntity &) = delete;
    EMEntity(EMEntity &&) = delete;
    EMEntity &operator=(EMEntity &&) = delete;
};

/**
 * @brief 外部调用方不透明网格点类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque mesh vertex stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EMVertex : public EMEntity
{
public:
    EMVertex() = delete;
    ~EMVertex() = delete;
    EMVertex(const EMVertex &) = delete;
    EMVertex &operator=(const EMVertex &) = delete;
    EMVertex(EMVertex &&) = delete;
    EMVertex &operator=(EMVertex &&) = delete;
};

/**
 * @brief 外部调用方不透明网格边类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque mesh edge stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EMEdge : public EMEntity
{
public:
    EMEdge() = delete;
    ~EMEdge() = delete;
    EMEdge(const EMEdge &) = delete;
    EMEdge &operator=(const EMEdge &) = delete;
    EMEdge(EMEdge &&) = delete;
    EMEdge &operator=(EMEdge &&) = delete;
};

/**
 * @brief 外部调用方不透明网格面类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque mesh face stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EMFace : public EMEntity
{
public:
    EMFace() = delete;
    ~EMFace() = delete;
    EMFace(const EMFace &) = delete;
    EMFace &operator=(const EMFace &) = delete;
    EMFace(EMFace &&) = delete;
    EMFace &operator=(EMFace &&) = delete;
};

/**
 * @brief 外部调用方不透明网格体类型桩，禁止构造、拷贝、移动或销毁。
 * Opaque mesh region stub for external callers; construction, copying, moving, and destruction are deleted.
 * @author 大型电磁工业软件教育部重点实验室
 */
class EMRegion : public EMEntity
{
public:
    EMRegion() = delete;
    ~EMRegion() = delete;
    EMRegion(const EMRegion &) = delete;
    EMRegion &operator=(const EMRegion &) = delete;
    EMRegion(EMRegion &&) = delete;
    EMRegion &operator=(EMRegion &&) = delete;
};
#endif // TISINTERNAL

class EMEntity;
class EMVertex;
class EMEdge;
class EMFace;
class EMRegion;
class ComLogger;

// =============================== 1. 生命周期管理 ===============================
// =============================== 1. Lifecycle Management ===============================

/**
 * @brief 创建网格对象，并使用给定的日志记录器。
 * Create a mesh object bound to the specified logger.
 * @param pLogger 网格对象使用的日志记录器。
 * Logger instance used by the mesh object.
 * @return 新建的网格对象，由调用方通过 EMeshDelete 释放。
 * Newly created mesh object; caller must release it via EMeshDelete.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API EMesh *EMeshNew(ComLogger *pLogger);

/**
 * @brief 释放网格对象，并将调用方的指针置空。
 * Destroy the mesh object and reset the caller's pointer to null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshDelete(EMesh *&pEMesh);

// =============================== 2. 网格文件导入与导出 ===============================
// =============================== 2. Mesh File Import and Export ===============================
// 路径规范：本节全部目录参数（folder / filePath_ / meshPath_）末尾有无 `\` 或 `/` 均可，
// Path convention: all directory parameters (folder / filePath_ / meshPath_) accept paths with or without a trailing `\` or `/`,
// 文件名参数（filename / fileName_ / meshName_）带或不带对应扩展名（不区分大小写）均可，不会重复拼接扩展名。
// and filename parameters (filename / fileName_ / meshName_) accept names with or without matching extensions (case-insensitive) without duplicating extensions.

// ---- 2.1 统一配置式导入与导出入口（推荐）
// ---- 2.1 Unified Configuration-Based Import and Export (Recommended)

/**
 * @brief 按输入配置导入网格。
 * Import a mesh according to the provided input file options.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportMesh(EMesh *pEMesh, const InFileOptions &IOopt);

/**
 * @brief 按输出配置导出网格。
 * Export the mesh according to the provided mesh I/O options.
 * @return 0 表示全部导出成功；1 表示部分导出成功；-1 表示未导出或全部失败。
 * Returns 0 if all exports succeeded, 1 if partially succeeded, or -1 if nothing was exported or all exports failed.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportMesh(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 导出网格，并将非空的任务标识写入周期配对结果的顶层字段。
 * Export the mesh and write a non-empty task identifier into the top-level field of the periodic matching output.
 * @param periodicRequestId 调用方提供的周期任务标识，空字符串时省略该字段。
 * Caller-provided periodic task identifier; omitted when empty.
 * @return 0 表示全部成功，1 表示部分成功，-1 表示导出失败。
 * Returns 0 if all exports succeeded, 1 if partially succeeded, or -1 if export failed.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportMesh(EMesh *pEMesh, const MeshIOOptions &IOopt, const std::string &periodicRequestId);

// ---- 2.2 VTK / VTU 格式导入导出
// ---- 2.2 VTK / VTU Format Import and Export

/**
 * @brief 从 VTK 文件导入网格及其附加属性。
 * Import a mesh together with attributes from a VTK file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportMeshFromVTKWithAttribute(EMesh *pEMesh, const InFileOptions &IOopt);

/**
 * @brief 将网格及其附加属性导出为 VTK 文件。
 * Export a mesh together with attributes to a VTK file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportMeshToVTKWithAttribute(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 从 XML 格式的 .vtu 文件读取面网格和体网格。
 * Import surface face and volume region meshes from an XML .vtu file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportMeshFromVTU(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 从 ASCII 格式的 .vtk 文件读取面网格和体网格。
 * Import surface face and volume region meshes from an ASCII .vtk file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportMeshFromVTK(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 从 ASCII 格式的 .vtk 文件或 XML 格式的 .vtu 文件读取体网格及其属性。
 * Import a volume region mesh and its attributes from an ASCII .vtk or XML .vtu file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportRegionMeshFromVTKWithAttribute(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 将边网格导出为 VTK 格式。
 * Export the edge mesh to VTK format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportEdgeMeshToVTK(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 将面网格导出为 VTK 格式。
 * Export the surface face mesh to VTK format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToVTK(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 将面网格及其属性（如网格质量）导出为 VTK 格式。
 * Export the surface face mesh with attributes (such as mesh quality) to VTK format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToVTKWithAttribute(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 将体网格导出为 VTK 格式。
 * Export the volume region mesh to VTK format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportRegionMeshToVTK(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 输出体网格到 .vtu 格式或 .vtk 格式并附加默认属性。
 * Export the volume region mesh with default attributes to .vtu or .vtk format.
 * @details xml 表示是否写出 .vtu XML 文件格式（否则写出 .vtk 格式）；binary 表示是否写出二进制文件（否则写出 ASCII 文件）。
 * xml selects XML .vtu output when true (otherwise legacy .vtk); binary selects binary encoding when true (otherwise ASCII).
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportRegionMeshToVTKWithAttribute(EMesh *pEMesh, const std::string &folder, const std::string &filename, const bool &xml = true, const bool &binary = false);

/**
 * @brief 输出体网格到 .vtu 格式或 .vtk 格式并附加指定属性列表。
 * Export the volume region mesh with a specified attribute list to .vtu or .vtk format.
 * @details xml 表示是否写出 .vtu XML 文件格式（否则写出 .vtk 格式）；binary 表示是否写出二进制文件（否则写出 ASCII 文件）。
 * xml selects XML .vtu output when true (otherwise legacy .vtk); binary selects binary encoding when true (otherwise ASCII).
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportRegionMeshToVTKWithAttribute(EMesh *pEMesh, const std::string &folder, const std::string &filename, const MeshAttrList &attrs, const bool &xml = true, const bool &binary = true);

// ---- 2.3 通用曲面格式导入导出（OBJ / STL / PLY / OFF）
// ---- 2.3 Common Surface Formats (OBJ / STL / PLY / OFF)

/**
 * @brief 从 OBJ 文件导入面网格。
 * Import a surface face mesh from an OBJ file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportFaceMeshFromOBJ(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将面网格导出为 OBJ 文件。
 * Export the surface face mesh to an OBJ file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToOBJ(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 从 STL 文件导入面网格。
 * Import a surface face mesh from an STL file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportFaceMeshFromSTL(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将面网格导出为 STL 文件。
 * Export the surface face mesh to an STL file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToSTL(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 从 PLY 文件导入面网格。
 * Import a surface face mesh from a PLY file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportFaceMeshFromPLY(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将面网格导出为 PLY 文件。
 * Export the surface face mesh to a PLY file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToPLY(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 从 OFF 文件导入面网格。
 * Import a surface face mesh from an OFF file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportFaceMeshFromOFF(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将面网格导出为 OFF 文件。
 * Export the surface face mesh to an OFF file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToOFF(EMesh *pEMesh, const MeshIOOptions &IOopt);

// ---- 2.4 Gmsh（MSH）与 TetView 格式导入导出
// ---- 2.4 Gmsh (MSH) and TetView Format Import and Export

/**
 * @brief 从 MSH 文件导入面网格和体网格。
 * Import surface face and volume region meshes from an MSH file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportMeshFromMSH(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将面网格导出为 MSH 文件。
 * Export the surface face mesh to an MSH file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToMSH(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将体网格导出为 MSH 文件。
 * Export the volume region mesh to an MSH file.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportRegionMeshToMSH(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将线、面、体网格导出为 TetView 格式。
 * Export edge, face, and volume meshes to TetView format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportMeshToTetView(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将线网格导出为 TetView 格式。
 * Export the edge mesh to TetView format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportEdgeMeshToTetView(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将面网格导出为 TetView 格式。
 * Export the surface face mesh to TetView format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToTetView(EMesh *pEMesh, const MeshIOOptions &IOopt);

/**
 * @brief 将体网格导出为 TetView 格式。
 * Export the volume region mesh to TetView format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportRegionMeshToTetView(EMesh *pEMesh, const MeshIOOptions &IOopt);

// ---- 2.5 传统二进制与旧版专用格式导入导出
// ---- 2.5 Legacy Binary and Specialized Format Import and Export

/**
 * @brief 从本接口支持的历史 BIN（.bin）文件导入表面网格。
 * Import a surface mesh from the legacy binary (.bin) format supported by this interface.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportFaceMeshFromBin(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 从本接口支持的历史 BIN（.bin）文件导入体网格。
 * Import a volume region mesh from the legacy binary (.bin) format supported by this interface.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportRegionMeshFromBin(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 将面网格导出为 Bin 格式。
 * Export the surface face mesh to binary (.bin) format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int WriteFacebin(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 将面网格导出为 SuMesh 读入格式。
 * Export the surface face mesh to SuMesh input format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportFaceMeshToSuMesh(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 将体网格导出为 opti 模块格式。
 * Export the volume region mesh for the opti optimization module.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportRegionMeshToOpti(EMesh *pEMesh, const std::string &folder, const std::string &filename);

/**
 * @brief 从旧式文本格式导入体网格。
 * Import a volume region mesh from the legacy text format.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshImportRegionMesh(EMesh *pEMesh, const std::string &folder, const std::string &filename);

// =============================== 3. 网格拓扑构建与表面尺寸统计 ===============================
// =============================== 3. Mesh Topology Construction and Surface Size Statistics ===============================

/**
 * @brief 建立三角形面网格邻接关系。
 * Build adjacency topology for triangular face meshes.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshBuildFaceMeshTopology(EMesh *pEMesh);

/**
 * @brief 在保留已验证同面严格内边邻接的前提下补建其余三角形网格邻接关系并完成非流形检测。
 * Rebuild remaining triangular mesh adjacency and run non-manifold checks while preserving verified strict interior-edge adjacency on the same face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshBuildFaceMeshTopologyPreserveInterior(EMesh *pEMesh);

/**
 * @brief 同步边界面网格的区域 ID 到面网格属性中。
 * Synchronize boundary face mesh region IDs into face mesh properties.
 * @details 根据四面体重建工作网格的面邻接关系。独立薄片允许空的体邻接。体约束面缺失、面重复或邻体超过两个时抛出异常。此操作不会刷新快照。
 * Rebuilds face-region adjacency on the working mesh from tetrahedra. Standalone sheets allow empty region adjacency. Throws an exception if constrained volume faces are missing, duplicate faces exist, or a face has more than two adjacent regions. Does not refresh full-entity snapshots.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshSyncBoundaryFaceRegionID(EMesh *pEMesh);

/**
 * @brief 建立四面体体网格邻接关系。
 * Build adjacency topology for tetrahedral volume meshes.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshBuildRegionMeshTopology(EMesh *pEMesh);

/**
 * @brief 构建全部点、边、面、体实体的独立快照，并建立各维实体之间的双向索引。
 * Build an independent snapshot of all vertex, edge, face, and region entities with bidirectional cross-dimensional indices.
 * @return 0 表示成功，-1 表示输入拓扑无效；失败时不修改原网格和最近一次成功快照。
 * Returns 0 on success, -1 if input topology is invalid; leaves the mesh and last successful snapshot unchanged on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshBuildAllMeshEntities(EMesh *pEMesh);

/**
 * @brief 构建全部点、边、面、体实体的独立快照，建立各维实体之间的双向索引，并重建 EModel 到完整实体快照的索引。
 * Build an independent snapshot of all mesh entities with bidirectional indices and rebuild the EModel-to-snapshot mapping.
 * @return 0 表示成功，-1 表示输入无效、拓扑无效或模型索引构建失败。
 * Returns 0 on success, -1 if input or topology is invalid or model index construction fails.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshBuildAllMeshEntities(EMesh *pEMesh, EModel *pEModel);

/**
 * @brief 设置严格水密检查的启用项配置（指定哪些统计参与通过判定）；默认全部启用即严格模式，对自有面网格生成器输入可关闭法向一致性等单项检查。
 * Configure enabled checks for strict watertight surface validation (which metrics gate pass/fail); defaults to strict mode with all checks enabled, while individual checks such as normal consistency may be disabled for internal surface mesher outputs.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshSetStrictWatertightChecks(const StrictWatertightChecks &checks);

/**
 * @brief 严格检查水密表面，通过后构建表面边网格并输出边长统计。
 * Perform strict watertight surface validation, then build the surface edge mesh and output edge-length statistics upon passing.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshBuildSurfaceEdgeMeshFromFaces(EMesh *pEMesh,
                                                  StrictWatertightSurfaceStats &watertightStats,
                                                  SurfaceEdgeLengthStats &edgeLengthStats,
                                                  std::unordered_map<ComboToInt, double> *pEdgeLengthMap = nullptr);

/**
 * @brief 尝试复用导入表面网格中的正数顶点尺寸属性，并同步生成密度统计信息。
 * Try reusing positive vertex size attributes from an imported surface mesh and generate corresponding density statistics.
 * @return true 表示可复用导入尺寸，false 表示需要回退到其他密度规则。
 * Returns true if imported sizes can be reused, or false to fall back to another density rule.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMeshTryCollectImportedSurfaceVertexSizeStats(EMesh *pEMesh, SurfaceDensityStats &stats);

/**
 * @brief 按统一尺寸设置所有表面顶点密度。
 * Assign a uniform mesh size to all surface vertices and compute density statistics.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshSetUniformSurfaceVertexSize(EMesh *pEMesh, const double &size, SurfaceDensityStats &stats);

/**
 * @brief 按每个顶点关联边的平均长度设置顶点密度，可复用传入的边长映射表。
 * Compute surface vertex sizes from the scaled average incident edge length, optionally reusing a supplied edge-length map.
 * @return 0 表示成功，其他值表示失败。
 * Returns 0 on success; other values indicate failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshComputeSurfaceVertexAverageEdgeLengthSize(EMesh *pEMesh,
                                                              const double &scale,
                                                              SurfaceDensityStats &stats,
                                                              std::unordered_map<ComboToInt, double> *pEdgeLengthMap = nullptr);

// =============================== 4. 网格容器实体批量读写（点 / 边 / 面 / 体） ===============================
// =============================== 4. Mesh Container Entity Storage (Vertex / Edge / Face / Region) ===============================

// ---- 4.1 顶点容器（EMVertex）
// ---- 4.1 Vertex Container (EMVertex)

#ifdef TISINTERNAL
/**
 * @brief 插入一个网格顶点并返回其顶点 ID。
 * Insert a mesh vertex and return its assigned vertex ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshInsertVertex(EMesh *pEMesh, const EMVertex &vertex, int &vertexID);

/**
 * @brief 批量添加一系列网格顶点。
 * Append a list of mesh vertices to the mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshAddVertexList(EMesh *pEMesh, const std::vector<EMVertex> &vertexList);
#endif // TISINTERNAL

/**
 * @brief 获取原始顶点容器中的顶点数量。
 * Return the number of vertices in the raw vertex container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetVertexCount(EMesh *pEMesh);

/**
 * @brief 按下标获取原始顶点。
 * Retrieve a raw mesh vertex by index.
 * @details EMeshBuildAllMeshEntities 构建完整顶点快照时保持该顺序；返回指针为借用指针，网格修改后需重新获取。
 * EMeshBuildAllMeshEntities preserves this order when building the full vertex snapshot; the returned pointer is borrowed and must be re-queried after mesh modifications.
 * @return 原始顶点的只读指针；网格为空或下标越界时返回 nullptr。
 * Read-only pointer to the raw vertex, or nullptr if the mesh is null or index is out of range.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMVertex *EMeshGetRawVertexAt(const EMesh *pEMesh, size_t index);

#ifdef TISINTERNAL
/**
 * @brief 获取原始顶点列表副本。
 * Retrieve a copy of the raw mesh vertex list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetVertexList(EMesh *pEMesh, std::vector<EMVertex> &vertexList);

/**
 * @brief 获取原始顶点容器的指针。
 * Retrieve a pointer to the raw mesh vertex container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetVertexList(EMesh *pEMesh, std::vector<EMVertex> *&pVertexList);
#endif // TISINTERNAL

/**
 * @brief 获取完整网格点快照的指针列表副本；实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a copy of the pointer list from the full vertex snapshot; entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetVertexList(EMesh *pEMesh, std::vector<EMVertex *> &vertexList);

/**
 * @brief 获取完整网格点快照的指针列表容器指针；容器及实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a pointer to the full vertex snapshot pointer container; both container and entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetVertexList(EMesh *pEMesh, std::vector<EMVertex *> *&pVertexList);

/**
 * @brief 获取完整网格点快照的实体数量。
 * Return the number of entities in the full vertex snapshot.
 * @return 模型网格为空时返回 0。
 * Returns 0 if the mesh is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetAllVertexCount(const EMesh *pEMesh);

/**
 * @brief 按下标获取完整网格点快照的只读实体指针。
 * Retrieve a read-only entity pointer from the full vertex snapshot by index.
 * @return 输入为空或下标越界时返回 nullptr。
 * Returns nullptr if input is null or index is out of range.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMVertex *EMeshGetAllVertexAt(const EMesh *pEMesh, size_t index);

/**
 * @brief 清空网格顶点列表。
 * Clear the mesh vertex list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshCleanVertexList(EMesh *pEMesh);

// ---- 4.2 边容器（EMEdge）
// ---- 4.2 Edge Container (EMEdge)

#ifdef TISINTERNAL
/**
 * @brief 插入一条边网格并返回其边网格 ID。
 * Insert a mesh edge and return its assigned edge ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshInsertEdge(EMesh *pEMesh, const EMEdge &edge, int &edgeID);

/**
 * @brief 批量添加一系列边网格。
 * Append a list of mesh edges to the mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshAddEdgeList(EMesh *pEMesh, const std::vector<EMEdge> &edgeList);
#endif // TISINTERNAL

/**
 * @brief 获取原始边网格容器中的边网格数量。
 * Return the number of edges in the raw edge container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetEdgeCount(EMesh *pEMesh);

#ifdef TISINTERNAL
/**
 * @brief 获取原始边网格列表副本。
 * Retrieve a copy of the raw mesh edge list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetEdgeList(EMesh *pEMesh, std::vector<EMEdge> &edgeList);

/**
 * @brief 获取原始边网格容器指针。
 * Retrieve a pointer to the raw mesh edge container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetEdgeList(EMesh *pEMesh, std::vector<EMEdge> *&pEdgeList);
#endif // TISINTERNAL

/**
 * @brief 获取完整网格边快照的指针列表副本；实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a copy of the pointer list from the full edge snapshot; entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetEdgeList(EMesh *pEMesh, std::vector<EMEdge *> &edgeList);

/**
 * @brief 获取完整网格边快照的指针列表容器指针；容器及实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a pointer to the full edge snapshot pointer container; both container and entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetEdgeList(EMesh *pEMesh, std::vector<EMEdge *> *&pEdgeList);

/**
 * @brief 获取完整网格边快照的实体数量。
 * Return the number of entities in the full edge snapshot.
 * @return 模型网格为空时返回 0。
 * Returns 0 if the mesh is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetAllEdgeCount(const EMesh *pEMesh);

/**
 * @brief 按下标获取完整网格边快照的只读实体指针。
 * Retrieve a read-only entity pointer from the full edge snapshot by index.
 * @return 输入为空或下标越界时返回 nullptr。
 * Returns nullptr if input is null or index is out of range.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMEdge *EMeshGetAllEdgeAt(const EMesh *pEMesh, size_t index);

/**
 * @brief 清空边网格列表。
 * Clear the mesh edge list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshCleanEdgeList(EMesh *pEMesh);

// ---- 4.3 面容器（EMFace）
// ---- 4.3 Face Container (EMFace)

#ifdef TISINTERNAL
/**
 * @brief 插入一个三角形网格面并返回其面 ID。
 * Insert a triangular mesh face and return its assigned face ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshInsertFace(EMesh *pEMesh, const EMFace &face, int &faceID);

/**
 * @brief 批量添加一系列三角形网格面。
 * Append a list of triangular mesh faces to the mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshAddFaceList(EMesh *pEMesh, const std::vector<EMFace> &faceList);
#endif // TISINTERNAL

/**
 * @brief 获取原始三角形网格容器中的三角形网格数量。
 * Return the number of triangular faces in the raw face container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetFaceCount(EMesh *pEMesh);

/**
 * @brief 获取原始三角形网格容器的实体数量。
 * Return the number of entities in the raw triangular face container.
 * @return 模型网格为空时返回 0。
 * Returns 0 if the mesh is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetRawFaceCount(const EMesh *pEMesh);

/**
 * @brief 按下标获取原始三角形网格面的只读实体指针。
 * Retrieve a read-only entity pointer from the raw triangular face container by index.
 * @details 返回指针为借用指针，网格修改后需重新获取。
 * The returned pointer is borrowed and must be re-queried after mesh modifications.
 * @return 原始三角形网格面的只读指针；网格为空或下标越界时返回 nullptr。
 * Read-only pointer to the raw triangular mesh face, or nullptr if the mesh is null or index is out of range.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMFace *EMeshGetRawFaceAt(const EMesh *pEMesh, size_t index);

#ifdef TISINTERNAL
/**
 * @brief 获取原始三角形网格列表副本。
 * Retrieve a copy of the raw triangular mesh face list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetFaceList(EMesh *pEMesh, std::vector<EMFace> &faceList);

/**
 * @brief 获取原始三角形网格容器指针。
 * Retrieve a pointer to the raw triangular mesh face container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetFaceList(EMesh *pEMesh, std::vector<EMFace> *&pFaceList);
#endif // TISINTERNAL

/**
 * @brief 获取完整网格面快照的指针列表副本；实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a copy of the pointer list from the full face snapshot; entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetFaceList(EMesh *pEMesh, std::vector<EMFace *> &faceList);

/**
 * @brief 获取完整网格面快照的指针列表容器指针；容器及实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a pointer to the full face snapshot pointer container; both container and entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetFaceList(EMesh *pEMesh, std::vector<EMFace *> *&pFaceList);

/**
 * @brief 获取完整网格面快照的实体数量。
 * Return the number of entities in the full face snapshot.
 * @return 模型网格为空时返回 0。
 * Returns 0 if the mesh is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetAllFaceCount(const EMesh *pEMesh);

/**
 * @brief 按下标获取完整网格面快照的只读实体指针。
 * Retrieve a read-only entity pointer from the full face snapshot by index.
 * @return 输入为空或下标越界时返回 nullptr。
 * Returns nullptr if input is null or index is out of range.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMFace *EMeshGetAllFaceAt(const EMesh *pEMesh, size_t index);

/**
 * @brief 清空三角形网格列表。
 * Clear the triangular mesh face list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshCleanFaceList(EMesh *pEMesh);

// ---- 4.4 体容器（EMRegion）
// ---- 4.4 Region Container (EMRegion)

#ifdef TISINTERNAL
/**
 * @brief 插入一个四面体网格体并返回其体 ID。
 * Insert a tetrahedral mesh region and return its assigned region ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshInsertRegion(EMesh *pEMesh, const EMRegion &region, int &regionID);

/**
 * @brief 批量添加一系列四面体网格体。
 * Append a list of tetrahedral mesh regions to the mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshAddRegionList(EMesh *pEMesh, const std::vector<EMRegion> &regionList);
#endif // TISINTERNAL

/**
 * @brief 获取原始四面体网格容器中的四面体网格数量。
 * Return the number of tetrahedral regions in the raw region container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetRegionCount(EMesh *pEMesh);

#ifdef TISINTERNAL
/**
 * @brief 获取原始四面体网格列表副本。
 * Retrieve a copy of the raw tetrahedral mesh region list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetRegionList(EMesh *pEMesh, std::vector<EMRegion> &regionList);

/**
 * @brief 获取原始四面体网格容器指针。
 * Retrieve a pointer to the raw tetrahedral mesh region container.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetRegionList(EMesh *pEMesh, std::vector<EMRegion> *&pRegionList);
#endif // TISINTERNAL

/**
 * @brief 获取完整网格体快照的指针列表副本；实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a copy of the pointer list from the full region snapshot; entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetRegionList(EMesh *pEMesh, std::vector<EMRegion *> &regionList);

/**
 * @brief 获取完整网格体快照的指针列表容器指针；容器及实体由 EMesh 持有，调用方不得释放，成功重建快照后旧指针失效。
 * Retrieve a pointer to the full region snapshot pointer container; both container and entities are owned by EMesh, must not be freed by the caller, and previous pointers become invalid after a successful snapshot rebuild.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetRegionList(EMesh *pEMesh, std::vector<EMRegion *> *&pRegionList);

/**
 * @brief 获取完整网格体快照的实体数量。
 * Return the number of entities in the full region snapshot.
 * @return 模型网格为空时返回 0。
 * Returns 0 if the mesh is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMeshGetAllRegionCount(const EMesh *pEMesh);

/**
 * @brief 按下标获取完整网格体快照的只读实体指针。
 * Retrieve a read-only entity pointer from the full region snapshot by index.
 * @return 输入为空或下标越界时返回 nullptr。
 * Returns nullptr if input is null or index is out of range.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMRegion *EMeshGetAllRegionAt(const EMesh *pEMesh, size_t index);

/**
 * @brief 清空四面体网格列表。
 * Clear the tetrahedral mesh region list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshCleanRegionList(EMesh *pEMesh);

// =============================== 5. 网格实体基类转换、编号与自定义属性 ===============================
// =============================== 5. Entity Base Casting, IDs, and Dynamic Attributes ===============================

// ---- 5.1 实体基类指针双向转换
// ---- 5.1 Entity Base Pointer Casting

/**
 * @brief 将网格点安全转换为网格实体基类指针。
 * Safely upcast an EMVertex pointer to a const EMEntity base pointer.
 * @return 输入为空时返回 nullptr。
 * Returns nullptr if the input pointer is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMEntity *EMVertexAsEntity(const EMVertex *pEMVertex);

/**
 * @brief 将网格边安全转换为网格实体基类指针。
 * Safely upcast an EMEdge pointer to a const EMEntity base pointer.
 * @return 输入为空时返回 nullptr。
 * Returns nullptr if the input pointer is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMEntity *EMEdgeAsEntity(const EMEdge *pEMEdge);

/**
 * @brief 将网格面安全转换为网格实体基类指针。
 * Safely upcast an EMFace pointer to a const EMEntity base pointer.
 * @return 输入为空时返回 nullptr。
 * Returns nullptr if the input pointer is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMEntity *EMFaceAsEntity(const EMFace *pEMFace);

/**
 * @brief 将网格体安全转换为网格实体基类指针。
 * Safely upcast an EMRegion pointer to a const EMEntity base pointer.
 * @return 输入为空时返回 nullptr。
 * Returns nullptr if the input pointer is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMEntity *EMRegionAsEntity(const EMRegion *pEMRegion);

/**
 * @brief 将网格实体安全转换为网格点指针。
 * Safely downcast an EMEntity pointer to a const EMVertex pointer.
 * @return 类型不匹配或输入为空时返回 nullptr。
 * Returns nullptr if input is null or the entity type does not match.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMVertex *EMEntityAsVertex(const EMEntity *pEMEntity);

/**
 * @brief 将网格实体安全转换为网格边指针。
 * Safely downcast an EMEntity pointer to a const EMEdge pointer.
 * @return 类型不匹配或输入为空时返回 nullptr。
 * Returns nullptr if input is null or the entity type does not match.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMEdge *EMEntityAsEdge(const EMEntity *pEMEntity);

/**
 * @brief 将网格实体安全转换为网格面指针。
 * Safely downcast an EMEntity pointer to a const EMFace pointer.
 * @return 类型不匹配或输入为空时返回 nullptr。
 * Returns nullptr if input is null or the entity type does not match.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMFace *EMEntityAsFace(const EMEntity *pEMEntity);

/**
 * @brief 将网格实体安全转换为网格体指针。
 * Safely downcast an EMEntity pointer to a const EMRegion pointer.
 * @return 类型不匹配或输入为空时返回 nullptr。
 * Returns nullptr if input is null or the entity type does not match.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API const EMRegion *EMEntityAsRegion(const EMEntity *pEMEntity);

// ---- 5.2 实体编号与几何模型归属
// ---- 5.2 Entity IDs and Geometric Model Classification

/**
 * @brief 设置网格实体的 ID。
 * Set the entity ID of a mesh entity.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetEntityID(EMEntity *pEMEntity, const int &entityID);

/**
 * @brief 获取网格实体的 ID。
 * Retrieve the entity ID of a mesh entity.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetEntityID(const EMEntity *pEMEntity, int &entityID);

/**
 * @brief 设置用户自定义 ID。
 * Set the user-defined ID of a mesh entity.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetUserID(EMEntity *pEMEntity, const int &userID);

/**
 * @brief 获取用户自定义 ID，默认值为 -1。
 * Retrieve the user-defined ID of a mesh entity (defaults to -1).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetUserID(const EMEntity *pEMEntity, int &userID);

/**
 * @brief 设置网格实体直接对应的几何模型实体类型与 ID。
 * Set the geometric model entity type and ID directly associated with a mesh entity.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetModelEntity(EMEntity *pEMEntity, EGEntityClassType modelEntityType, const int &entityID);

/**
 * @brief 设置网格实体直接对应的几何模型实体类型。
 * Set the geometric model entity type directly associated with a mesh entity.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetModelEntity(EMEntity *pEMEntity, EGEntityClassType modelEntityType);

/**
 * @brief 获取网格实体直接对应的几何模型实体类型与 ID。
 * Retrieve the geometric model entity type and ID directly associated with a mesh entity.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetModelEntity(const EMEntity *pEMEntity, EGEntityClassType &modelEntityType, int &entityID);

/**
 * @brief 获取网格实体直接对应的几何模型实体类型。
 * Retrieve the geometric model entity type directly associated with a mesh entity.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetModelEntity(const EMEntity *pEMEntity, EGEntityClassType &modelEntityType);

// ---- 5.3 动态自定义属性（Int / Double）
// ---- 5.3 Dynamic Custom Attributes (Int / Double)

/**
 * @brief 判断网格实体是否包含指定名称的属性。
 * Check whether a mesh entity contains an attribute with the specified flag.
 * @return 包含返回 true，否则返回 false。
 * Returns true if present, otherwise false.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityHasAttr(const EMEntity *pEMEntity, const char *flag);

extern "C"
{
    /**
     * @brief 在实体的 flag 属性下追加一个整数值。
     * Append an integer value under the entity's flag attribute.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API void EMEntitySetIntAttr(EMEntity *p, const char *flag, int v);

    /**
     * @brief 将实体的 flag 整数属性序列复制到 out。
     * Copy the entity's integer attribute sequence under flag into out.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API void EMEntityGetIntAttr(const EMEntity *p, const char *flag, std::vector<int> &out);

    /**
     * @brief 返回实体的 flag 整数属性序列的只读引用。
     * Return a read-only reference to the entity's integer attribute sequence under flag.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API const std::vector<int> &EMEntityGetIntAttrRef(const EMEntity *p, const char *flag);

    /**
     * @brief 返回实体在 flag 下保存的整数个数。
     * Return the number of integer values stored under flag on the entity.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API size_t EMEntityGetIntAttrCount(const EMEntity *p, const char *flag);

    /**
     * @brief 按下标读取 flag 整数属性，返回值指示是否取得该元素。
     * Read an integer attribute under flag by index; returns true if the element was retrieved.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API bool EMEntityGetIntAttrAt(const EMEntity *p, const char *flag, size_t index, int &value);

    /**
     * @brief 删除实体在 flag 下保存的整数属性。
     * Remove the integer attribute stored under flag on the entity.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API void EMEntityRemoveIntAttr(EMEntity *p, const char *flag);

    // 预留接口（已注释）：在实体的 flag 属性下追加无符号字符值。
    // Reserved (commented out): append an unsigned char attribute under flag: E_MESH_API void EMEntitySetUCharAttr(EMEntity *p, const char *flag, unsigned char v);
    // 预留接口（已注释）：复制实体的 flag 无符号字符属性序列。
    // Reserved (commented out): copy unsigned char attributes under flag: E_MESH_API void EMEntityGetUCharAttr(EMEntity *p, const char *flag, std::vector<unsigned char> &out);
    // 预留接口（已注释）：返回实体的 flag 无符号字符属性只读引用。
    // Reserved (commented out): return read-only reference to unsigned char attributes under flag: E_MESH_API const std::vector<unsigned char> &EMEntityGetUCharAttrRef(EMEntity *p, const char *flag);
    // 预留接口（已注释）：返回实体的 flag 无符号字符属性个数。
    // Reserved (commented out): return count of unsigned char attributes under flag: E_MESH_API size_t EMEntityGetUCharAttrCount(EMEntity *p, const char *flag);
    // 预留接口（已注释）：删除实体的 flag 无符号字符属性。
    // Reserved (commented out): remove unsigned char attributes under flag: E_MESH_API void EMEntityRemoveUCharAttr(EMEntity *p, const char *flag);

    /**
     * @brief 在实体的 flag 属性下追加一个双精度浮点值。
     * Append a double-precision value under the entity's flag attribute.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API void EMEntitySetDblAttr(EMEntity *p, const char *flag, double v);

    /**
     * @brief 将实体的 flag 双精度属性序列复制到 out。
     * Copy the entity's double-precision attribute sequence under flag into out.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API void EMEntityGetDblAttr(const EMEntity *p, const char *flag, std::vector<double> &out);

    /**
     * @brief 返回实体的 flag 双精度属性序列的只读引用。
     * Return a read-only reference to the entity's double-precision attribute sequence under flag.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API const std::vector<double> &EMEntityGetDblAttrRef(const EMEntity *p, const char *flag);

    /**
     * @brief 返回实体在 flag 下保存的双精度值个数。
     * Return the number of double-precision values stored under flag on the entity.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API size_t EMEntityGetDblAttrCount(const EMEntity *p, const char *flag);

    /**
     * @brief 按下标读取浮点属性；顶点的 vertSize 支持通过下标 0 读取成员值。
     * Read a double-precision attribute by index; vertex vertSize supports reading the member value at index 0.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API bool EMEntityGetDblAttrAt(const EMEntity *p, const char *flag, size_t index, double &value);

    /**
     * @brief 删除实体在 flag 下保存的双精度属性。
     * Remove the double-precision attribute stored under flag on the entity.
     * @author 大型电磁工业软件教育部重点实验室
     */
    E_MESH_API void EMEntityRemoveDblAttr(EMEntity *p, const char *flag);

} // extern "C"

// =============================== 6. 单个网格实体几何与邻接读写（点 / 边 / 面 / 体） ===============================
// =============================== 6. Per-Entity Geometry and Adjacency Access (Vertex / Edge / Face / Region) ===============================

// ---- 6.1 网格顶点（EMVertex）属性与邻接
// ---- 6.1 Mesh Vertex (EMVertex) Properties and Adjacency

/**
 * @brief 设置网格点的空间坐标。
 * Set the 3D position of a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetVertexPosition(EMVertex *pEMVertex, const ComPoint &vertexPosition);

/**
 * @brief 获取网格点的空间坐标。
 * Retrieve the 3D position of a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetVertexPosition(const EMVertex *pEMVertex, ComPoint &vertexPosition);

/**
 * @brief 获取网格点的三个坐标分量（x, y, z）。
 * Retrieve the three coordinate components (x, y, z) of a mesh vertex.
 * @return 网格点为空时返回 false，否则返回 true。
 * Returns false if the mesh vertex is null, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetVertexPosition(const EMVertex *pEMVertex, double &x, double &y, double &z);

/**
 * @brief 设置网格点的几何分类类型。
 * Set the geometric classification type of a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetVertexType(EMVertex *pEMVertex, EGEntityClassType vertexType);

/**
 * @brief 获取网格点的几何分类类型。
 * Retrieve the geometric classification type of a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetVertexType(const EMVertex *pEMVertex, EGEntityClassType &vertexType);

/**
 * @brief 设置网格点关联的任意一条网格边 ID。
 * Set an arbitrary mesh edge ID incident to a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetVertexEdgeID(EMVertex *pEMVertex, int edgeID);

/**
 * @brief 获取网格点关联的任意一条网格边 ID。
 * Retrieve an arbitrary mesh edge ID incident to a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetVertexEdgeID(const EMVertex *pEMVertex, int &edgeID);

/**
 * @brief 设置网格点关联的任意一个网格面 ID。
 * Set an arbitrary mesh face ID incident to a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetVertexFaceID(EMVertex *pEMVertex, int faceID);

/**
 * @brief 获取网格点关联的任意一个网格面 ID。
 * Retrieve an arbitrary mesh face ID incident to a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetVertexFaceID(const EMVertex *pEMVertex, int &faceID);

/**
 * @brief 设置网格点关联的任意一个网格体 ID。
 * Set an arbitrary mesh region ID incident to a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetVertexRegionID(EMVertex *pEMVertex, int regionID);

/**
 * @brief 获取网格点关联的任意一个网格体 ID。
 * Retrieve an arbitrary mesh region ID incident to a mesh vertex.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetVertexRegionID(const EMVertex *pEMVertex, int &regionID);

// ---- 6.2 网格边（EMEdge）邻接访问
// ---- 6.2 Mesh Edge (EMEdge) Adjacency Access

/**
 * @brief 设置网格边包含的两个网格点 ID。
 * Set the two mesh vertex IDs defining a mesh edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetVertexFromEM(EMEdge *pEMEdge, const ComboToInt &vertexID);

/**
 * @brief 获取网格边包含的两个网格点 ID。
 * Retrieve the two mesh vertex IDs defining a mesh edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetVertexFromEM(const EMEdge *pEMEdge, ComboToInt &vertexID);

/**
 * @brief 获取网格边包含的网格点 ID 数量。
 * Return the number of mesh vertex IDs stored on a mesh edge.
 * @return 网格边为空时返回 0，否则返回 2。
 * Returns 0 if the mesh edge is null, otherwise 2.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetEdgeVertexIDCount(const EMEdge *pEMEdge);

/**
 * @brief 按下标获取网格边包含的网格点 ID。
 * Retrieve a mesh vertex ID of a mesh edge by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetEdgeVertexIDAt(const EMEdge *pEMEdge, size_t index, int &vertexID);

/**
 * @brief 设置网格边关联的全部网格面 ID。
 * Set all mesh face IDs incident to a mesh edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetEdgeFaceID(EMEdge *pEMEdge, const std::vector<int> &faceID);

/**
 * @brief 获取网格边关联的全部网格面 ID。
 * Retrieve all mesh face IDs incident to a mesh edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetEdgeFaceID(const EMEdge *pEMEdge, std::vector<int> &faceID);

/**
 * @brief 获取网格边关联的网格面 ID 数量。
 * Return the number of mesh face IDs incident to a mesh edge.
 * @return 网格边为空时返回 0。
 * Returns 0 if the mesh edge is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetEdgeFaceIDCount(const EMEdge *pEMEdge);

/**
 * @brief 按下标获取网格边关联的网格面 ID。
 * Retrieve a mesh face ID incident to a mesh edge by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetEdgeFaceIDAt(const EMEdge *pEMEdge, size_t index, int &faceID);

/**
 * @brief 设置网格边关联的全部网格体 ID。
 * Set all mesh region IDs incident to a mesh edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetEdgeRegionID(EMEdge *pEMEdge, const std::vector<int> &regionID);

/**
 * @brief 获取网格边关联的全部网格体 ID。
 * Retrieve all mesh region IDs incident to a mesh edge.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetEdgeRegionID(const EMEdge *pEMEdge, std::vector<int> &regionID);

/**
 * @brief 获取网格边关联的网格体 ID 数量。
 * Return the number of mesh region IDs incident to a mesh edge.
 * @return 网格边为空时返回 0。
 * Returns 0 if the mesh edge is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetEdgeRegionIDCount(const EMEdge *pEMEdge);

/**
 * @brief 按下标获取网格边关联的网格体 ID。
 * Retrieve a mesh region ID incident to a mesh edge by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetEdgeRegionIDAt(const EMEdge *pEMEdge, size_t index, int &regionID);

// ---- 6.3 网格面（EMFace）邻接访问
// ---- 6.3 Mesh Face (EMFace) Adjacency Access

/**
 * @brief 设置网格面包含的三个网格点 ID。
 * Set the three mesh vertex IDs defining a mesh face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetFaceVertexID(EMFace *pEMFace, const ComboThreeInt &vertexID);

/**
 * @brief 获取网格面包含的三个网格点 ID。
 * Retrieve the three mesh vertex IDs defining a mesh face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetFaceVertexID(const EMFace *pEMFace, ComboThreeInt &vertexID);

/**
 * @brief 获取网格面包含的网格点 ID 数量。
 * Return the number of mesh vertex IDs stored on a mesh face.
 * @return 网格面为空时返回 0，否则返回 3。
 * Returns 0 if the mesh face is null, otherwise 3.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetFaceVertexIDCount(const EMFace *pEMFace);

/**
 * @brief 按下标获取网格面包含的网格点 ID。
 * Retrieve a mesh vertex ID of a mesh face by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetFaceVertexIDAt(const EMFace *pEMFace, size_t index, int &vertexID);

/**
 * @brief 设置网格面包含的三个网格边 ID。
 * Set the three mesh edge IDs bounding a mesh face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetFaceEdgeID(EMFace *pEMFace, const ComboThreeInt &edgeID);

/**
 * @brief 获取网格面包含的三个网格边 ID。
 * Retrieve the three mesh edge IDs bounding a mesh face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetFaceEdgeID(const EMFace *pEMFace, ComboThreeInt &edgeID);

/**
 * @brief 获取网格面包含的网格边 ID 数量。
 * Return the number of mesh edge IDs stored on a mesh face.
 * @return 网格面为空时返回 0，否则返回 3。
 * Returns 0 if the mesh face is null, otherwise 3.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetFaceEdgeIDCount(const EMFace *pEMFace);

/**
 * @brief 按下标获取网格面包含的网格边 ID。
 * Retrieve a mesh edge ID bounding a mesh face by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetFaceEdgeIDAt(const EMFace *pEMFace, size_t index, int &edgeID);

/**
 * @brief 设置网格面相邻的两个区域（网格体）ID。
 * Set the two adjacent region (volume cell) IDs of a mesh face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetFaceRegionID(EMFace *pEMFace, const ComboToInt &regionID);

/**
 * @brief 获取网格面相邻的两个区域（网格体）ID。
 * Retrieve the two adjacent region (volume cell) IDs of a mesh face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetFaceRegionID(const EMFace *pEMFace, ComboToInt &regionID);

/**
 * @brief 返回网格面的相邻体槽位数，其中包括空槽。
 * Return the number of adjacent-region slots on a mesh face, including empty slots.
 * @details 每个槽位保存从零开始的体单元下标，空槽记为 -1。调用方须同时检查槽位范围和槽内的值。
 * Each slot stores a zero-based volume cell index, with empty slots set to -1. Callers must check both the slot index range and the stored value.
 * @return 网格面为空时返回 0，否则返回 2。
 * Returns 0 if the mesh face is null, otherwise 2.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetFaceRegionIDCount(const EMFace *pEMFace);

/**
 * @brief 按下标获取网格面相邻的网格体 ID。
 * Retrieve an adjacent mesh region ID of a mesh face by slot index.
 * @details 返回 true 表示成功读取槽位；空槽的 regionID 仍为 -1。
 * Returning true indicates the slot was read successfully; empty slots still yield regionID = -1.
 * @return 输入为空或下标越界时返回 false，成功读取槽位时返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetFaceRegionIDAt(const EMFace *pEMFace, size_t index, int &regionID);

// ---- 6.4 网格体（EMRegion）邻接访问
// ---- 6.4 Mesh Region (EMRegion) Adjacency Access

/**
 * @brief 设置网格体包含的四个网格点 ID。
 * Set the four mesh vertex IDs defining a mesh region (tetrahedron).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetRegionVertexID(EMRegion *pEMRegion, const ComboFourInt &vertexID);

/**
 * @brief 获取网格体包含的四个网格点 ID。
 * Retrieve the four mesh vertex IDs defining a mesh region (tetrahedron).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetRegionVertexID(const EMRegion *pEMRegion, ComboFourInt &vertexID);

/**
 * @brief 获取网格体包含的网格点 ID 数量。
 * Return the number of mesh vertex IDs stored on a mesh region.
 * @return 网格体为空时返回 0，否则返回 4。
 * Returns 0 if the mesh region is null, otherwise 4.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetRegionVertexIDCount(const EMRegion *pEMRegion);

/**
 * @brief 按下标获取网格体包含的网格点 ID。
 * Retrieve a mesh vertex ID of a mesh region by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetRegionVertexIDAt(const EMRegion *pEMRegion, size_t index, int &vertexID);

/**
 * @brief 设置网格体包含的六条网格边 ID。
 * Set the six mesh edge IDs bounding a mesh region (tetrahedron).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetRegionEdgeID(EMRegion *pEMRegion, const ComboSixInt &edgeID);

/**
 * @brief 获取网格体包含的六条网格边 ID。
 * Retrieve the six mesh edge IDs bounding a mesh region (tetrahedron).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetRegionEdgeID(const EMRegion *pEMRegion, ComboSixInt &edgeID);

/**
 * @brief 获取网格体包含的网格边 ID 数量。
 * Return the number of mesh edge IDs stored on a mesh region.
 * @return 网格体为空时返回 0，否则返回 6。
 * Returns 0 if the mesh region is null, otherwise 6.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetRegionEdgeIDCount(const EMRegion *pEMRegion);

/**
 * @brief 按下标获取网格体包含的网格边 ID。
 * Retrieve a mesh edge ID of a mesh region by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetRegionEdgeIDAt(const EMRegion *pEMRegion, size_t index, int &edgeID);

/**
 * @brief 设置网格体包含的四个网格面 ID。
 * Set the four mesh face IDs bounding a mesh region (tetrahedron).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntitySetRegionFaceID(EMRegion *pEMRegion, const ComboFourInt &faceID);

/**
 * @brief 获取网格体包含的四个网格面 ID。
 * Retrieve the four mesh face IDs bounding a mesh region (tetrahedron).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMEntityGetRegionFaceID(const EMRegion *pEMRegion, ComboFourInt &faceID);

/**
 * @brief 获取网格体包含的网格面 ID 数量。
 * Return the number of mesh face IDs stored on a mesh region.
 * @return 网格体为空时返回 0，否则返回 4。
 * Returns 0 if the mesh region is null, otherwise 4.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API size_t EMEntityGetRegionFaceIDCount(const EMRegion *pEMRegion);

/**
 * @brief 按下标获取网格体包含的网格面 ID。
 * Retrieve a mesh face ID of a mesh region by index.
 * @return 输入为空或下标越界时返回 false，成功返回 true。
 * Returns false if input is null or index is out of range, otherwise true.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMEntityGetRegionFaceIDAt(const EMRegion *pEMRegion, size_t index, int &faceID);

// =============================== 7. 周期面匹配专项接口 ===============================
// =============================== 7. Periodic Face Matching APIs ===============================

// ---- 7.1 周期匹配用户主流程接口
// ---- 7.1 Periodic Matching User Workflow APIs

/**
 * @brief 在边离散前，为空网格校验并准备模型的周期面配对。
 * Validate and prepare periodic face matches from the model on an empty mesh before edge discretization.
 * @details 须先完成模型修复和非流形拓扑构建。所有请求一起校验，成功返回 0，失败返回 -1。
 * Model healing and non-manifold topology construction must be completed beforehand. All requests are validated together; returns 0 on success and -1 on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshPreparePeriodicMatches(EMesh *mesh, EModel *model, const MeshGenerationOptions &options);

/**
 * @brief 判断网格是否已登记周期匹配关系。
 * Query whether periodic match records have been registered on the mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMeshHasPeriodicMatches(EMesh *mesh);

/**
 * @brief 将当前网格的周期配对诊断复制到输出列表。
 * Copy the current periodic-matching diagnostics of the mesh to the output list.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetPeriodicErrors(EMesh *mesh, std::vector<PeriodicMeshError> &errors);

/**
 * @brief 核对周期配对映射并发布验证状态，按 requireVolumeBoundary 决定是否检查体网格边界。
 * Validate periodic match maps and publish validation state, optionally enforcing volume boundary checks according to requireVolumeBoundary.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshValidatePeriodicMatches(EMesh *mesh, EModel *model, bool requireVolumeBoundary);

/**
 * @brief 返回周期映射的独立副本；顶点和面编号用于索引 EMesh 原始数组（如 EMeshGetRawVertexAt），与 entityID 和全实体快照下标不同。
 * Return standalone copies of periodic mesh maps; vertex and face indices address raw EMesh arrays (such as EMeshGetRawVertexAt) and differ from entityID and full-entity snapshot indices.
 * @details 每份副本对应 meshInstanceID 和 meshRevision。网格修改后须重新查询；查询时通过逐值比较检测对底层数组的直接修改。更改 EModel 后须使映射失效，清空并重新准备配对后方可复用。
 * Each copy is tagged with meshInstanceID and meshRevision. Must be re-queried after mesh edits; queries detect direct edits to underlying raw arrays by value comparison. After modifying EModel, invalidate matches, clear, and re-prepare before reuse.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshGetPeriodicMeshMaps(EMesh *mesh, std::vector<PeriodicMeshMap> &maps,
                                      std::vector<PeriodicMeshError> &errors);

/**
 * @brief 在同一 JSON 文件中写出带索引的网格和周期映射，并保留原始编号。
 * Export the indexed mesh and periodic mappings to a single JSON file while preserving raw indices.
 * @details 统一导出入口 EMeshExportMesh 还生成含文件编号对照表的 <meshName>.periodic.json。按旧格式单独导出时不会生成该附属文件。
 * The unified export entry EMeshExportMesh also emits a companion <meshName>.periodic.json file with file-index lookup tables; legacy standalone export APIs do not generate this sidecar file.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API int EMeshExportPeriodicMesh(EMesh *mesh, const std::string &filename);

/**
 * @brief 在调用方更改几何或拓扑后，将已保存的周期映射标记为失效。
 * Invalidate stored periodic matches after caller-side geometry or topology modifications.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshInvalidatePeriodicMatches(EMesh *mesh);

// ---- 7.2 周期匹配引擎协同与内部检查钩子
// ---- 7.2 Periodic Matching Engine Coordination and Internal Hooks

/**
 * @brief 将网格保存的周期几何配对方案复制到 plan，网格为空时返回空方案。
 * Copy the mesh's stored periodic geometry plan into plan, returning an empty plan if the mesh is null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshGetPeriodicGeometryPlan(EMesh *mesh, PeriodicGeometryPlan &plan);

/**
 * @brief 判断指定面 ID 是否为周期配对中的从属面。
 * Query whether the given face ID is a slave face in a periodic face pair.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API bool EMeshPeriodicIsSlaveFace(EMesh *mesh, int faceID);

/**
 * @brief 在生成器中检查周期模型；失败时将原因记录到 EMesh 并抛出 PeriodicMeshException，使返回 void 的接口也能报告失败。
 * Verify the periodic model inside generators; on failure, record diagnostics on EMesh and throw PeriodicMeshException so void-returning APIs can report errors.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicCheckModel(EMesh *mesh, EModel *model);

/**
 * @brief 校验本次均匀尺寸与已准备的周期网格尺寸是否一致。
 * Verify that the requested uniform mesh size matches the prepared periodic mesh size.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicCheckSize(EMesh *mesh, double uniformSize);

/**
 * @brief 核对模型周期边对应的离散网格及节点配对关系。
 * Validate discretized edge meshes and vertex pairing across periodic model edges.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicValidateEdges(EMesh *mesh, EModel *model);

/**
 * @brief 按周期几何配对复制源曲面网格，并更新配对状态。
 * Copy source surface meshes to slave faces according to the periodic geometry plan and update matching state.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicCopySurfaces(EMesh *mesh, EModel *model);

#ifdef TISINTERNAL
/**
 * @brief 在体网格生成前，原子提交平滑后的顶点坐标和三角形角点的 UV 坐标。
 * Atomically commit smoothed vertex coordinates and triangle corner UV coordinates before volume meshing.
 * @details 保留拓扑、CAD 分类以及几何边和角点上的节点。成功时交换候选缓冲区，失败时恢复网格及其已发布的修订号。
 * Preserves topology, CAD classification, and nodes on geometric edges and corners. Swaps candidate buffers on success, or rolls back the mesh and its published revision on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicCommitSurfaceSmoothing(EMesh *mesh, EModel *model,
                                                  std::vector<EMVertex> &vertices, std::vector<EMFace> &faces);

/**
 * @brief 原子提交周期面同步光顺和 2–2 换边结果，并重建三角形配对。
 * Atomically commit synchronized periodic surface smoothing and 2-2 edge swap results, and rebuild triangle pairing.
 * @details 保留每个 CAD 面的节点集合、有向边界以及固定边界角点的 UV 坐标。
 * Preserves each CAD face's vertex set, oriented boundary, and UV coordinates at fixed boundary corners.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicCommitSurfaceOptimization(EMesh *mesh, EModel *model,
                                                     std::vector<EMVertex> &vertices, std::vector<EMFace> &faces);
#endif // TISINTERNAL

/**
 * @brief 检查已发布的周期匹配数据，发现无效状态时抛出周期网格异常。
 * Verify published periodic match state and throw PeriodicMeshException if invalid.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicRequireValid(EMesh *mesh);

/**
 * @brief 为与周期匹配冲突的网格操作记录错误并报告失败。
 * Record an error and report failure for a mesh operation incompatible with periodic matching.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicRejectOperation(EMesh *mesh, const std::string &operation);

/**
 * @brief 保存周期网格错误并以该错误抛出 PeriodicMeshException。
 * Store a periodic mesh error on the mesh and throw PeriodicMeshException with that error.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshPeriodicFail(EMesh *mesh, const PeriodicMeshError &error);

// =============================== 8. 网格几何质量审计 ===============================
// =============================== 8. Mesh Geometry Quality Audit ===============================

/**
 * @brief 检查网格几何；提供 CAD 模型时，以模型单位按 cadTolerance 对双向偏差采样。采样结果不构成连续 Hausdorff 距离的上界。
 * Audit mesh geometry; when a CAD model is provided, sample bidirectional deviation against cadTolerance in model units (sampled results do not constitute an upper bound on continuous Hausdorff distance).
 * @details 只读检查所有四面体的相交情况，仅允许单元在共有顶点、边或面上相交。输入无效、数值超出支持范围或检查失败时抛出异常。
 * Performs a read-only intersection audit over all tetrahedra, allowing intersections only at shared vertices, edges, or faces. Throws an exception on invalid input, out-of-range values, or audit failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshAuditGeometry(EMesh *mesh, EModel *model, double cadTolerance);

/**
 * @brief 在启用 TIANSHUMESH_GEOMETRY_AUDIT 时执行最终几何检查；存在 CAD 模型时，TIANSHUMESH_GEOMETRY_AUDIT_CAD_TOLERANCE 必须大于零。
 * Run final geometry audit when TIANSHUMESH_GEOMETRY_AUDIT is enabled; when a CAD model is present, TIANSHUMESH_GEOMETRY_AUDIT_CAD_TOLERANCE must be greater than zero.
 * @details 将环境变量 TIANSHUMESH_GEOMETRY_AUDIT 设为 1 可启用此项检查。
 * Set environment variable TIANSHUMESH_GEOMETRY_AUDIT to 1 to enable this audit.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_MESH_API void EMeshAuditGeometryIfRequested(EMesh *mesh, EModel *model);

#endif // TIANSHUMESH_COMLIB_EMESH_H_
