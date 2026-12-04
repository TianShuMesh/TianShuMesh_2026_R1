// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComVtkWriter.h
 * @brief VTK 相关网格文件写入器。
 * VTK mesh file writers.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMVTKWRITER_H_
#define TIANSHUMESH_COMMON_COMVTKWRITER_H_

#include "ComMeshData.h"
#include "ComSupportExports.h"

#include <string>
#include <vector>
#include <unordered_map>

class vtkUnstructuredGrid;

class ComVtkWriter
{
public:
    /**
     * @brief 获取 VTK 网格写入器单例实例。
     * Returns the singleton instance of ComVtkWriter.
     * @return VTK 网格写入器的共享实例引用。
     * Reference to the shared ComVtkWriter instance.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static ComVtkWriter &get_instance_()
    {
        static ComVtkWriter instance_;
        return instance_;
    };

    /**
     * @brief 写出整体网格文件。
     * Writes the complete mesh and its attributes to file.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void WriteMeshFile(Mesh &mesh, MeshAttr &meshAttr, const MeshIOOptions &IOopt);

    /**
     * @brief 写出四面体网格，包含顶点和网格属性。
     * Writes a tetrahedral mesh along with vertex and cell attributes.
     * @details xml 表示是否写出 .vtu XML 文件格式（否则写出 .vtk 格式）；binary 表示是否写出二进制文件（否则写出 ASCII 文件）。
     * When xml is true, writes in .vtu XML format (otherwise .vtk); when binary is true, writes a binary file (otherwise ASCII).
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void WriteTetFile(const std::string &folder, const std::string &filename,
                      int &vertNum, double *verts,
                      int &regNum, const std::vector<ComboFourInt> &regs,
                      // 点数据（PointData）
                      // Point data attributes
                      const std::unordered_map<std::string, std::vector<int>> &vertIntScalars = {},
                      const std::unordered_map<std::string, std::vector<unsigned char>> &vertUCharScalars = {},
                      const std::unordered_map<std::string, std::vector<double>> &vertDblScalars = {},
                      // 单元数据（CellData）
                      // Cell data attributes
                      const std::unordered_map<std::string, std::vector<int>> &regIntScalars = {},
                      const std::unordered_map<std::string, std::vector<unsigned char>> &regUCharScalars = {},
                      const std::unordered_map<std::string, std::vector<double>> &regDblScalars = {},
                      const bool &xml = true, const bool &binary = true);

private:
    /**
     * @brief 将顶点坐标挂载到 vtkUnstructuredGrid。
     * Attaches vertex coordinates to a vtkUnstructuredGrid.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AttachVertices(vtkUnstructuredGrid *ug, const std::unique_ptr<VectorHolder> &data);

    /**
     * @brief 将任意类型（EMEntityClassType）网格挂载为 vtkGenericCell，再挂载到 vtkUnstructuredGrid。
     * Converts mesh entities of any EMEntityClassType into vtkGenericCell instances and attaches them to a vtkUnstructuredGrid.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AttachCells(vtkUnstructuredGrid *ug, Mesh &mesh, const MeshVTKIOOptions &IOopt);

    /**
     * @brief 将网格实体挂载到 vtkUnstructuredGrid 并记录各类型单元范围。
     * Attaches mesh entities to a vtkUnstructuredGrid and records the cell index range per entity class.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AttachMeshes(vtkUnstructuredGrid *ug, Mesh &mesh, const MeshVTKIOOptions &IOopt, std::unordered_map<EMEntityClassType, std::pair<size_t, size_t>> &meshEleSeg);

    /**
     * @brief 将属性数据挂载并填充到 vtkUnstructuredGrid。
     * Attaches and populates attribute data on a vtkUnstructuredGrid.
     * @details 针对 VTK 的文件格式，VTK 内部对任意类型（EMEntityClassType）网格都视为一个 vtkGenericCell，因此不区分单独的如三角形边界面属性和四面体体属性等。要输出 cell 属性（或者网格属性），需要保证对应属性的大小与 cells 数目一致（如三角形 + 四面体），因此对单一网格类型属性，其他网格类型对该属性统一赋值为 0。
     * In VTK file formats, cells of every EMEntityClassType are stored uniformly as vtkGenericCell objects without separate attribute tables for boundary triangles versus volume tetrahedra. Because each exported cell attribute array must match the total cell count (e.g., triangles + tetrahedra), cells of other entity types are padded with 0 for single-type attributes.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AttachAttrData(vtkUnstructuredGrid *ug, MeshAttr &meshAttr, const MeshVTKIOOptions &IOopt, std::unordered_map<EMEntityClassType, std::pair<size_t, size_t>> &meshEleSeg);

    /**
     * @brief 利用 vtkUnstructuredGrid 输出网格文件。
     * Exports the vtkUnstructuredGrid to a mesh file on disk.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void ExportMeshFile(vtkUnstructuredGrid *ug, const MeshIOOptions &IOopt);
};

class MeshVtkWriter
{
public:
    /**
     * @brief 创建 VTK 网格写入器并保存单位缩放系数。
     * Constructs a MeshVtkWriter and stores the unit scaling factor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API MeshVtkWriter(double unit = 1.);

    /**
     * @brief 析构 MeshVtkWriter 对象。
     * Destroys the MeshVtkWriter object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API ~MeshVtkWriter();

    /**
     * @brief 写出四面体网格，并可按单元附加体域编号。
     * Writes a tetrahedral mesh with optional per-cell domain indices.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void WriteMeshDomain(std::string outFilePath, const int &nodeCnt, const int &tetraCnt, double *nodeCoord, int *tetraNode, int *tetraDomainIndex = NULL);

    /**
     * @brief 写出四面体网格，并可按单元附加材料编号。
     * Writes a tetrahedral mesh with optional per-cell material indices.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void WriteMeshMaterial(std::string outFilePath, const int &nodeCnt, const int &tetraCnt, double *nodeCoord, int *tetraNode, int *tetraMateriIndex = NULL);

    /**
     * @brief 根据节点坐标和连接关系写出三角网格。
     * Writes a triangular mesh from node coordinates and face connectivity.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void writeTriUg(std::string outFilePath, const int &nodeNum, double *Nodecoord, const int &faceNum, int *faceNode);

    /**
     * @brief 写出三角网格，并为各面附加边界类型。
     * Writes a triangular mesh with per-face boundary type indices.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void writeTriUg(std::string outFilePath, const int &nodeNum, double *Nodecoord, const int &faceNum, int *faceNode, int *boundaryType);

    /**
     * @brief 写出三角网格及其属性场。
     * Writes a triangular mesh together with its attribute field.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void writeTriUgAttributeField(std::string outFilePath, const int &nodeNum, double *Nodecoord, const int &faceNum, int *faceNode, double *attributes);

private:
    /**
     * @brief 将连续的三维坐标写入 VTK 非结构网格的点集。
     * Writes contiguous 3D coordinates into the point set of a vtkUnstructuredGrid.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddNodes(vtkUnstructuredGrid *mesh, const int &nodeCnt, double *nodeCoord);

    /**
     * @brief 按给定连接关系将四面体单元写入 VTK 网格。
     * Inserts tetrahedral cells into the vtkUnstructuredGrid using the given connectivity.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddCells(vtkUnstructuredGrid *mesh, const int &tetraCnt, int *tetraNode);

    /**
     * @brief 按给定连接关系将三角形单元写入 VTK 网格。
     * Inserts triangular cells into the vtkUnstructuredGrid using the given connectivity.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void addCellsTri(vtkUnstructuredGrid *mesh, const int faceNum, int *faceNode);

    /**
     * @brief 向 VTK 单元数据添加四面体的材料编号。
     * Adds per-tetrahedron material indices to the VTK cell data.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddCellMaterial(vtkUnstructuredGrid *mesh, const int &tetraCnt, int *tetraMateriIndex);

    /**
     * @brief 向 VTK 面单元数据添加边界类型。
     * Adds per-face boundary type indices to the VTK cell data.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddFaceBoundary(vtkUnstructuredGrid *mesh, const int &faceNum, int *faceBoundary);

    /**
     * @brief 向 VTK 单元数据写入四面体的体域编号。
     * Writes per-tetrahedron domain indices to the VTK cell data.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddCellDomain(vtkUnstructuredGrid *mesh, const int &tetraNum, int *tetraDomainIndex);

    double unit_;
};

#endif // TIANSHUMESH_COMMON_COMVTKWRITER_H_
