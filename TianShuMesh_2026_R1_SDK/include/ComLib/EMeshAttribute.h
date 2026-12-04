// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file EMeshAttribute.h
 * @brief 网格控制属性功能类声明与相关接口定义。
 * Mesh control attribute class declaration and related API definitions.
 * @details 分区目录：
 * Section Table of Contents:
 * - 1. 公共类型与选项定义
 *   1. Public Types and Options
 * - 2. 生命周期与并行资源清理
 *   2. Lifecycle and Parallel Resource Cleanup
 * - 3. 局部尺寸与加密源配置
 *   3. Local Sizing and Refinement Source Configuration
 * - 4. 边离散采样与背景网格构建
 *   4. Edge Sampling and Background Mesh Construction
 * - 5. 2D / 3D 尺寸场与各向异性度量查询
 *   5. 2D / 3D Size Field and Anisotropic Metric Queries
 * - 6. 命令行工具与导出辅助接口
 *   6. CLI Tools and Export Helper APIs
 * @author 大型电磁工业软件教育部重点实验室
 */

// 错误码约定：-1 表示输入内容无效、无法执行函数；-3 表示文件打开失败。
// Error code convention: -1 indicates invalid input preventing execution; -3 indicates failure to open a file.

#ifndef TIANSHUMESH_COMLIB_EMESHATTRIBUTE_H_
#define TIANSHUMESH_COMLIB_EMESHATTRIBUTE_H_

#include <vector>
#include <map>
#include <memory>
#include <string>
#include "EMesh.h"
#include "ComConstants.h"
#include "ComVtkWriter.h"

#ifdef EMESHATTRIBUTE_EXPORTS
#define E_ATTRIBUTE_API _declspec(dllexport)
#else
#define E_ATTRIBUTE_API _declspec(dllimport)
#endif

class ComPoint;
class ComToPoint;
class ComToTensor;
class ComLogger;
class EModel;
class EGFace;
class AABBNode;
class EMeshAttribute;


// =============================== 1. 公共类型与选项定义 ===============================
// =============================== 1. Public Types and Options ===============================

// 采样前注册的类型化空间尺寸约束区域，坐标采用模型单位。
// Typed spatial sizing constraint region registered before sampling; coordinates use model units.
struct EMeshSizeRegion
{
    enum class Shape { Sphere, Box };
    Shape shape = Shape::Sphere;
    double center[3] = {};
    double radius = 0.0;
    double minimum[3] = {};
    double maximum[3] = {};
    double size = 0.0;
    double transition = 0.0;
};

// 单次面网格生成或体网格加密的尺寸查询策略快照；配置重设后须重新获取，不作为实时配置句柄。
// Snapshot of the size query policy for a single surface generation or volume refinement pass; must be re-fetched after configuration changes and is not a live configuration handle.
struct EMeshInsertPointSizePolicy
{
    enum class Mode { Invalid, Uniform, Adaptive, Interpolated };
    Mode mode = Mode::Invalid;
    double uniformSize = 0.0;
};

/**
 * @brief 运行时各向异性外场参数（供主程序参数解析与路径解析使用）。
 * Runtime external anisotropic field options (used by main-program argument parsing and path resolution).
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMeshAttributeRuntimeAnisoFieldOptions
{
    bool enableExternalField = false;
    std::string fieldDir;
    std::string meshbPath;
    std::string metricSolbPath;
};

// =============================== 2. 生命周期与并行资源清理 ===============================
// =============================== 2. Lifecycle and Parallel Resource Cleanup ===============================

/**
 * @brief 创建网格属性对象；EMeshAttributeNew 和 EMeshAttributeDelete 保持原实现，内部会创建调度器（orchestrator）。
 * Create a mesh attribute object; EMeshAttributeNew and EMeshAttributeDelete preserve their original interface while internally creating the orchestrator.
 * @param pLogger 日志记录器指针。
 * Logger pointer.
 * @return 网格属性控制类指针。
 * Pointer to the mesh attribute controller.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API EMeshAttribute *EMeshAttributeNew(ComLogger *pLogger);

/**
 * @brief 释放网格属性对象的资源，并将调用方的指针置空。
 * Release resources of the mesh attribute object and reset the caller's pointer to null.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeDelete(EMeshAttribute *&pEMeshAttribute);

/**
 * @brief 终止网格属性模块使用的 ACIS 并行环境。
 * Shut down the ACIS parallel execution environment used by the mesh attribute module.
 * @details 活跃并行队列须由所属 ACIS 调用线程在停止 modeller 前调用清理。已停止队列的重复清理将直接返回；成功清理后可再次初始化。跨所属线程操作会抛出 logic_error，清理失败会抛出 runtime_error。
 * An active parallel queue must be cleaned up by its owning ACIS calling thread before stopping the modeller. Repeated cleanup on an already stopped queue returns immediately, and the environment may be re-initialized after successful cleanup. Calling from a non-owning thread throws logic_error, and cleanup failure throws runtime_error.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeCleanupParallel();

// =============================== 3. 局部尺寸与加密源配置 ===============================
// =============================== 3. Local Sizing and Refinement Source Configuration ===============================

// ---- 3.1 面/体实体加密与类型化空间区域源
// ---- 3.1 Face/Region Refinement and Typed Spatial Region Sources

/**
 * @brief 设置特定几何面的细化目标尺寸。
 * Set the target refinement size for a specific geometric face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetFaceRefine(EMeshAttribute *pEMeshAttribute, const int &faceID, const double &refineSize);

/**
 * @brief 在生成边端点采样表前注册体域加密尺寸；编号取自加载或修复后的 EGRegion 映射。
 * Register a region refinement size before generating the edge sampling table; the ID comes from the loaded or healed EGRegion map.
 * @details 须在 EMeshAttributeCreatEndSamplePointForEGEdgeMap 前注册约束。面和体域编号分别取自当前 EGFace 和 EGRegion 映射，原始 SAT 文件中的体序号不能用于索引。高级模式下须打开对应的面或体查询开关。
 * Constraints must be registered before calling EMeshAttributeCreatEndSamplePointForEGEdgeMap. Face and region IDs come from the current EGFace and EGRegion maps; raw body indices from the original SAT file cannot be used for indexing. In advanced mode, the corresponding surface or volume query switch must be enabled.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetRegionRefine(EMeshAttribute *attribute, int regionID, double size);

/**
 * @brief 注册曲面局部加密区域。
 * Register a local refinement region for surface meshing.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetSurfaceRegionRefine(EMeshAttribute *attribute, const EMeshSizeRegion &source);

/**
 * @brief 注册体网格局部加密区域。
 * Register a local refinement region for volume meshing.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetVolumeRegionRefine(EMeshAttribute *attribute, const EMeshSizeRegion &source);

/**
 * @brief 为无模型体网格入口配置基础均匀尺寸；非法尺寸或空属性指针抛出异常。
 * Configure the baseline uniform size for model-free volume meshing; throws an exception on invalid size or null attribute pointer.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeConfigureUniformVolumeSize(EMeshAttribute *pEMeshAttribute, double meshSize);

// ---- 3.2 曲面各向同性点/线/面/折线/平面/圆/环加密源
// ---- 3.2 Surface Isotropic Point/Line/Face/PolyLine/Plane/Circle/Ring Sources

/**
 * @brief 在指定几何面上设置网格点尺寸源（使用 ComPoint）。
 * Set a point sizing source on a specified geometric face (using ComPoint).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetPointSourceRefine(EMeshAttribute *pEMeshAttribute, const int &faceID, ComPoint &point, double r1, double r2, const double &refineSize);

/**
 * @brief 在指定模型面上设置网格点尺寸源（使用三维坐标）。
 * Set a point sizing source on a specified model face (using 3D coordinates).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetPointSourceRefine(EMeshAttribute *pEMeshAttribute, const int &faceID, EModel *pEModel, double x, double y, double z, double r1, double r2, const double &refineSize);

/**
 * @brief 设置网格点尺寸源（自动查找最近的 FaceID）。
 * Set a point sizing source (automatically locating the nearest FaceID).
 * @param point 点坐标。
 * Point coordinates.
 * @param size 细化尺寸。
 * Refinement size.
 * @param r1 内半径。
 * Inner radius.
 * @param r2 外半径。
 * Outer radius.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetPointSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, const double point[3], double size, double r1, double r2);

/**
 * @brief 在指定模型面上设置网格线尺寸源。
 * Set a line sizing source on a specified model face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetLineSourceRefine(EMeshAttribute *pEMeshAttribute, const int &faceID, EModel *pEModel, double x1, double y1, double z1, double r1_1, double r2_1, double refineSize1,
                                                       double x2, double y2, double z2, double r1_2, double r2_2, double refineSize2);

/**
 * @brief 设置网格线尺寸源（自动查找最近的 FaceID）。
 * Set a line sizing source (automatically locating the nearest FaceID).
 * @param start 起点坐标。
 * Start point coordinates.
 * @param end 终点坐标。
 * End point coordinates.
 * @param size 细化尺寸。
 * Refinement size.
 * @param gradualDistance 渐变距离（负值表示使用默认设置）。
 * Transition distance (negative value uses default behavior).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetLineSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, const double start[3], const double end[3], double size, double gradualDistance = -1.0);

/**
 * @brief 在指定模型面上设置网格面尺寸源。
 * Set a face sizing source on a specified model face.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetFaceSourceRefine(EMeshAttribute *pEMeshAttribute, const int &faceID, EModel *pEModel, const std::vector<double> &x_coords, const std::vector<double> &y_coords,
                                                       const std::vector<double> &z_coords, const std::vector<double> &r1_values, const std::vector<double> &r2_values, const std::vector<double> &refineSizes);

/**
 * @brief 设置网格多段线尺寸源（自动查找最近的 FaceID）。
 * Set a polyline sizing source (automatically locating the nearest FaceID).
 * @param numpts 点数量。
 * Number of points.
 * @param allpts 点坐标数组。
 * Array of point coordinates.
 * @param size 细化尺寸。
 * Refinement size.
 * @param gradualDistance 渐变距离（负值表示使用默认设置）。
 * Transition distance (negative value uses default behavior).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetPolyLineSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, int numpts, const double (*allpts)[3], double size, double gradualDistance = -1.0);

/**
 * @brief 设置网格平面尺寸源（自动查找最近的 FaceID）。
 * Set a plane sizing source (automatically locating the nearest FaceID).
 * @param size 细化尺寸。
 * Refinement size.
 * @param center 中心坐标。
 * Center coordinates.
 * @param wdir 宽度方向向量。
 * Width direction vector.
 * @param hdir 高度方向向量。
 * Height direction vector.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetPlaneSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, double size, const double center[3], const double wdir[3], const double hdir[3]);

/**
 * @brief 设置网格圆尺寸源（自动查找最近的 FaceID）。
 * Set a circular sizing source (automatically locating the nearest FaceID).
 * @param size 细化尺寸。
 * Refinement size.
 * @param radius 圆半径。
 * Circle radius.
 * @param center 圆心坐标。
 * Circle center coordinates.
 * @param normal 法向量。
 * Normal vector.
 * @param gradualDistance 渐变距离（负值表示使用默认设置）。
 * Transition distance (negative value uses default behavior).
 * @param innerRadius 内半径（负值表示实心圆）。
 * Inner radius (negative value denotes a solid circle).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetCircleSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, double size, double radius, const double center[3], const double normal[3], double gradualDistance = -1.0, double innerRadius = -1.0);

/**
 * @brief 设置网格圆环尺寸源（解析解，自动查找最近的 FaceID）。
 * Set an annular ring sizing source (analytical distance formulation, automatically locating the nearest FaceID).
 * @param size 细化尺寸。
 * Refinement size.
 * @param radius 外半径。
 * Outer radius.
 * @param innerRadius 内半径。
 * Inner radius.
 * @param center 环心坐标。
 * Ring center coordinates.
 * @param normal 法向量。
 * Normal vector.
 * @param gradualDistance 渐变距离（负值表示使用默认设置）。
 * Transition distance (negative value uses default behavior).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetRingSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, double size, double radius, double innerRadius, const double center[3], const double normal[3], double gradualDistance = -1.0);

// ---- 3.3 体空间加密源（球 / 立方体 / 圆柱 / 圆环 / 各向异性球）
// ---- 3.3 Volume Spatial Refinement Sources (Sphere / Cube / Cylinder / Torus / AnisoSphere)

/**
 * @brief 设置体网格球形尺寸源及其加密参数（使用 ComPoint）。
 * Set a spherical volume sizing source and its refinement parameters (using ComPoint).
 * @note 体网格源位于三维空间中，会影响整个模型的所有体域，无需指定 regionID。
 * Volume sizing sources operate in 3D space and affect all regions in the model without specifying a regionID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetVolumeSphereSourceRefine(EMeshAttribute *pEMeshAttribute, ComPoint &point, double r1, double r2, const double &refineSize);

/**
 * @brief 设置体网格球形尺寸源及其加密参数（使用三维坐标）。
 * Set a spherical volume sizing source and its refinement parameters (using 3D coordinates).
 * @note 体网格源位于三维空间中，会影响整个模型的所有体域，无需指定 regionID。
 * Volume sizing sources operate in 3D space and affect all regions in the model without specifying a regionID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetVolumeSphereSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, double x, double y, double z, double r1, double r2, const double &refineSize);

/**
 * @brief 设置体网格立方体尺寸源及其加密尺寸。
 * Set a cubic volume sizing source and its refinement size.
 * @param size 立方体半边长。
 * Half side length of the cube.
 * @param center 中心坐标。
 * Center coordinates.
 * @param wdir 宽度方向向量。
 * Width direction vector.
 * @param hdir 高度方向向量。
 * Height direction vector.
 * @param ddir 深度方向向量。
 * Depth direction vector.
 * @param refineSize 细化尺寸。
 * Refinement size.
 * @note 体网格源位于三维空间中，会影响整个模型的所有体域，无需指定 regionID。
 * Volume sizing sources operate in 3D space and affect all regions in the model without specifying a regionID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetVolumeCubeSourceRefine(EMeshAttribute *pEMeshAttribute, double size,
                                                             const double center[3], const double wdir[3],
                                                             const double hdir[3], const double ddir[3],
                                                             const double refineSize);

/**
 * @brief 设置体网格圆柱体尺寸源及其加密参数。
 * Set a cylindrical volume sizing source and its refinement parameters.
 * @param radius 圆柱半径。
 * Cylinder radius.
 * @param length 圆柱长度。
 * Cylinder length.
 * @param center 中心坐标。
 * Center coordinates.
 * @param normal 轴向方向向量。
 * Axial direction vector.
 * @param refineSize 细化尺寸。
 * Refinement size.
 * @note 体网格源位于三维空间中，会影响整个模型的所有体域，无需指定 regionID。
 * Volume sizing sources operate in 3D space and affect all regions in the model without specifying a regionID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetVolumeCylinderSourceRefine(EMeshAttribute *pEMeshAttribute, double radius, double length,
                                                                 const double center[3], const double normal[3],
                                                                 const double refineSize);

/**
 * @brief 设置仅作用于曲面和边界的圆柱体尺寸源及其加密参数。
 * Set a surface-only cylindrical sizing source and its refinement parameters.
 * @param radius 圆柱半径。
 * Cylinder radius.
 * @param length 圆柱长度。
 * Cylinder length.
 * @param center 中心坐标。
 * Center coordinates.
 * @param normal 轴向方向向量。
 * Axial direction vector.
 * @param refineSize 细化尺寸。
 * Refinement size.
 * @note 仅在面网格自适应开启时作用于穿过该圆柱区域的边和曲面，不驱动体网格内部细化。
 * Applies only to edges and surfaces intersecting the cylinder when surface adaptivity is enabled, without refining volume interiors.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetSurfaceCylinderSourceRefine(EMeshAttribute *pEMeshAttribute, double radius, double length,
                                                                  const double center[3], const double normal[3],
                                                                  const double refineSize);

/**
 * @brief 设置体网格圆环面尺寸源及其加密参数。
 * Set a toroidal volume sizing source and its refinement parameters.
 * @param majorRadius 主半径。
 * Major radius.
 * @param center 中心坐标。
 * Center coordinates.
 * @param normal 法向量。
 * Normal vector.
 * @param crossSectionType 截面类型（0 表示椭圆，1 表示矩形）。
 * Cross-section type (0 = ellipse, 1 = rectangle).
 * @param width 截面宽度。
 * Cross-section width.
 * @param height 截面高度。
 * Cross-section height.
 * @param refineSize 细化尺寸。
 * Refinement size.
 * @note 体网格源位于三维空间中，会影响整个模型的所有体域，无需指定 regionID。
 * Volume sizing sources operate in 3D space and affect all regions in the model without specifying a regionID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetVolumeTorusSourceRefine(EMeshAttribute *pEMeshAttribute, double majorRadius,
                                                              const double center[3], const double normal[3],
                                                              int crossSectionType, double width, double height,
                                                              const double refineSize);

/**
 * @brief 设置仅作用于曲面和边界的圆环面尺寸源及其加密参数。
 * Set a surface-only toroidal sizing source and its refinement parameters.
 * @param majorRadius 主半径。
 * Major radius.
 * @param center 中心坐标。
 * Center coordinates.
 * @param normal 法向量。
 * Normal vector.
 * @param crossSectionType 截面类型（0 表示椭圆，1 表示矩形）。
 * Cross-section type (0 = ellipse, 1 = rectangle).
 * @param width 截面宽度。
 * Cross-section width.
 * @param height 截面高度。
 * Cross-section height.
 * @param refineSize 细化尺寸。
 * Refinement size.
 * @note 仅在面网格自适应开启时作用于穿过该圆环区域的边和曲面，不驱动体网格内部细化。
 * Applies only to edges and surfaces intersecting the torus when surface adaptivity is enabled, without refining volume interiors.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetSurfaceTorusSourceRefine(EMeshAttribute *pEMeshAttribute, double majorRadius,
                                                               const double center[3], const double normal[3],
                                                               int crossSectionType, double width, double height,
                                                               const double refineSize);

/**
 * @brief 使用对称正定的尺寸平方矩阵定义球形各向异性体加密源。
 * Define a spherical anisotropic volume refinement source using a symmetric positive-definite squared-size matrix.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetVolumeAnisoSphereSourceRefine(EMeshAttribute *attribute,
    const double sizeMatrix[3][3], double radius, const double center[3], double gradualRange);

// ---- 3.4 各向异性尺寸源与外部 Medit 度量场
// ---- 3.4 Anisotropic Sources and External Medit Metric Field

/**
 * @brief 设置各向异性点尺寸源（自动查找最近的 FaceID），以给定度量张量和影响半径定义。
 * Set an anisotropic point sizing source (automatically locating the nearest FaceID) defined by a metric tensor and influence radii.
 * @param metricTensor 3x3 各向异性度量张量。
 * 3x3 anisotropic metric tensor.
 * @param pt 点坐标。
 * Point coordinates.
 * @param r1 内影响半径（在此范围内完全应用各向异性）。
 * Inner influence radius (full anisotropy applied within this radius).
 * @param r2 外影响半径（在此范围外不受影响，r1 到 r2 之间渐变）。
 * Outer influence radius (no influence beyond this radius; smooth transition between r1 and r2).
 * @details 使用 3x3 度量张量在指定点周围产生各向异性网格。
 * Generates an anisotropic mesh around the specified point using the 3x3 metric tensor.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetAnisoPointSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel,
                                                              const double metricTensor[3][3], const double pt[3],
                                                              double r1, double r2);

/**
 * @brief 设置各向异性线尺寸源（自动查找最近的 FaceID），分别指定沿线和横向尺寸。
 * Set an anisotropic line sizing source (automatically locating the nearest FaceID) with separate along-line and cross-line sizes.
 * @param start 起点坐标。
 * Start point coordinates.
 * @param end 终点坐标。
 * End point coordinates.
 * @param sizeAlong 沿线方向尺寸（较大，产生拉伸单元）。
 * Size along the line direction (larger value producing stretched elements).
 * @param sizeCross 垂直方向尺寸（较小，产生细密单元）。
 * Size perpendicular to the line (smaller value producing finer elements).
 * @param r1 内影响半径（在此范围内完全应用各向异性）。
 * Inner influence radius (full anisotropy applied within this radius).
 * @param r2 外影响半径（在此范围外不受影响，r1 到 r2 之间渐变）。
 * Outer influence radius (no influence beyond this radius; smooth transition between r1 and r2).
 * @details 产生沿线方向拉伸的各向异性网格，适用于边界层、尾迹区等场景。
 * Generates anisotropic elements stretched along the line, suitable for boundary layers, wake regions, and similar features.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetAnisoLineSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel, 
                                                             const double start[3], const double end[3], 
                                                             double sizeAlong, double sizeCross, 
                                                             double r1, double r2);

/**
 * @brief 设置各向异性平面尺寸源（自动查找最近的 FaceID），以中心、两个方向及度量张量定义。
 * Set an anisotropic plane sizing source (automatically locating the nearest FaceID) defined by center, two direction vectors, and a metric tensor.
 * @param metricTensor 3x3 各向异性度量张量。
 * 3x3 anisotropic metric tensor.
 * @param center 中心坐标。
 * Center coordinates.
 * @param wdir 宽度方向向量（长度决定半宽）。
 * Width direction vector (its magnitude defines the half-width).
 * @param hdir 高度方向向量（长度决定半高）。
 * Height direction vector (its magnitude defines the half-height).
 * @details 在矩形区域内使用 3x3 度量张量产生各向异性网格。
 * Generates an anisotropic mesh inside the rectangular region using the 3x3 metric tensor.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetAnisoPlaneSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel,
                                                              const double metricTensor[3][3], const double center[3],
                                                              const double wdir[3], const double hdir[3]);

/**
 * @brief 设置各向异性多段线（折线）尺寸源（自动查找最近的 FaceID），按给定点列、度量张量和影响半径定义。
 * Set an anisotropic polyline sizing source (automatically locating the nearest FaceID) defined by a point sequence, metric tensor, and influence radii.
 * @param metricTensor 3x3 各向异性度量张量。
 * 3x3 anisotropic metric tensor.
 * @param numpts 点数量。
 * Number of points.
 * @param allpts 点坐标数组。
 * Array of point coordinates.
 * @param r1 内影响半径。
 * Inner influence radius.
 * @param r2 外影响半径。
 * Outer influence radius.
 * @details 沿多段折线使用 3x3 度量张量产生各向异性网格。
 * Generates an anisotropic mesh along the polyline using the 3x3 metric tensor.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeSetAnisoPolyLineSourceRefine(EMeshAttribute *pEMeshAttribute, EModel *pEModel,
                                                                  const double metricTensor[3][3], int numpts, 
                                                                  const double (*allpts)[3],
                                                                  double r1, double r2);

/**
 * @brief 加载外部完整各向异性场（Medit .meshb + implied_metric.solb）。
 * Load an external complete anisotropic field (Medit .meshb + implied_metric.solb).
 * @return true 表示加载成功，false 表示加载失败。
 * Returns true if loading succeeds, false otherwise.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeLoadExternalAnisoFieldFromMedit(EMeshAttribute *pEMeshAttribute,
                                                                   EModel *pEModel,
                                                                   const char *meshbPath,
                                                                   const char *metricSolbPath);

/**
 * @brief 清除已加载的外部完整各向异性场。
 * Clear the currently loaded external complete anisotropic field.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeClearExternalAnisoField(EMeshAttribute *pEMeshAttribute);

/**
 * @brief 按 CSV 配置注入各向异性热点源（线、点、面）。
 * Inject anisotropic hotspot sizing sources (line, point, and face) from CSV configuration.
 * @return 成功注入的尺寸源数量。
 * Number of sizing sources successfully injected.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API int EMeshAttributeApplyConfiguredAnisoSources(
    EMeshAttribute *pEMeshAttribute,
    EModel *pEModel,
    const std::string &satNameWithoutExt);

// =============================== 4. 边离散采样与背景网格构建 ===============================
// =============================== 4. Edge Sampling and Background Mesh Construction ===============================

/**
 * @brief 创建全部几何边采样点集的 API。
 * API to create sample point sets for all geometric edges.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeCreatSamplePointForEGEdgeMap(EMeshAttribute *pEMeshAttribute, EModel *pEModel, const double &sampleSize, double &minLenth);

/**
 * @brief 使用完整自适应配置创建全部边的最终采样点与尺寸。
 * Create final sample points and sizes for all edges using complete adaptive sizing options.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeCreatEndSamplePointForEGEdgeMap(EMeshAttribute *pEMeshAttribute, ComLogger *pLogger, EModel *pEModel,
                                                                   const MeshSizingOptions &meshSizingOptions);

/**
 * @brief 根据边 ID 获取边采样点集的参数坐标、空间坐标、自适应尺寸及采样尺寸的 API。
 * API to retrieve parametric positions, 3D coordinates, adaptive sizes, and sampling size for a geometric edge by ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeGetEGEdgeSampleParam(EMeshAttribute *pEMeshAttribute, const int &edgeID, std::vector<double> &paramPosition,
                                                        std::vector<ComPoint> &spacePosition, std::vector<double> &samplePointAdaptSize, double &sampleSize);

/**
 * @brief 根据边 ID 获取边采样点集的参数坐标、自适应尺寸及采样尺寸的 API。
 * API to retrieve parametric positions, adaptive sizes, and sampling size for a geometric edge by ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeGetEGEdgeSampleParam(EMeshAttribute *pEMeshAttribute, const int &edgeID, std::vector<double> &paramPosition,
                                                        std::vector<double> &samplePointAdaptSize, double &sampleSize);

/**
 * @brief 根据边 ID 获取边采样点集信息（含几何自适应尺寸）的 API。
 * API to retrieve sample point information (including geometric adaptive sizes) for a geometric edge by ID.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeGetEGEdgeSampleParam(EMeshAttribute *pEMeshAttribute, const int &edgeID, std::vector<double> &paramPosition, std::vector<double> &samplePointAdaptSize);

/**
 * @brief 将内部采样点插入到网格中。
 * Insert interior sampling vertices into the mesh.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void InsertInterSamplingVerticesIntoMesh(EMeshAttribute *pEMeshAttribute, EMesh *pEMesh);

/**
 * @brief 创建背景网格尺寸场的 AABB 树。
 * Build the AABB tree for the background mesh sizing field.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeCreateBgMeshAABBTree(EMeshAttribute *pEMeshAttribute, std::unique_ptr<AABBNode> &node, const int &faceID);

// =============================== 5. 2D / 3D 尺寸场与各向异性度量查询 ===============================
// =============================== 5. 2D / 3D Size Field and Anisotropic Metric Queries ===============================

// ---- 5.1 尺寸查询策略快照
// ---- 5.1 Size Query Policy Snapshot

/**
 * @brief 在生成阶段开始时获取尺寸查询策略；volume 参数选择面或体开关，失败时输出重置为 Invalid。
 * Retrieve the size query policy at the start of a generation phase; the volume flag selects the surface or volume switch, and on failure the output is reset to Invalid.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeGetInsertPointSizePolicy(EMeshAttribute *attribute, bool volume,
    EMeshInsertPointSizePolicy &policy);

// ---- 5.2 二维曲面尺寸与各向异性度量查询
// ---- 5.2 2D Surface Size and Anisotropic Metric Queries

/**
 * @brief 基于 AABB 树查询待插入点的目标尺寸。
 * Query the target size at a candidate insertion point using an AABB tree.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeQueryInsertPointSizeAABB(EMeshAttribute *pEMeshAttribute, const int &faceID,
                                                            std::unique_ptr<AABBNode> &node, ComPoint &point, const double &ratioFactor, const double &minSize, const double &maxSize, double &calSize);

/**
 * @brief 使用指定插值参数查询待插入点的目标尺寸。
 * Query the target size at a candidate insertion point with explicit interpolation parameters.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeQueryInsertPointSize(EMeshAttribute *pEMeshAttribute, const int &faceID,
                                                        ComPoint &point, const double &ratioFactor, const double &minSize, const double &maxSize, double &calSize);

/**
 * @brief 查询待插入点尺寸（实空间三维点）。
 * Query the target size at a candidate insertion point in 3D physical space.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeQueryInsertPointSize(EMeshAttribute *pEMeshAttribute, const int &faceID,
                                                        ComPoint &point, double &calSize);

/**
 * @brief 查询待插入点尺寸（曲面参数域点）。
 * Query the target size at a candidate insertion point in surface parametric space.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API void EMeshAttributeQueryInsertPointSize(EMeshAttribute *pEMeshAttribute, const int &faceID,
                                                        EGFace *pEGFace, ComToPoint &coord, double &calSize);

/**
 * @brief 仅按来源点在 UV 域插值，不读取属性或配置；来源为 1 至 3 个点，失败时 calSize 置为 0。
 * Interpolate size solely from source points in the UV domain without reading attributes or configuration; accepts 1 to 3 source points and sets calSize to 0 on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeInterpolateSourceSize2D(const ComToPoint &point,
    const ComToPoint *vertexCoords, const double *vertexSizes, int vertexCount, double &calSize);

/**
 * @brief 面插点尺寸查询：Uniform 模式返回目标尺寸 h0；面自适应开启时查询尺寸场，否则在来源边/三角形的 UV 域作重心插值，不按 MinSize/MaxSize 限幅。
 * Query 2D surface insertion point size: returns target size h0 in Uniform mode, queries the sizing field when surface adaptivity is enabled, or otherwise performs barycentric interpolation in the UV domain of the source edge/triangle without clamping to MinSize/MaxSize.
 * @details 插值分支中 vertexCoords 与 vertexSizes 按相同顺序提供 1 至 3 个来源点；无效或退化上下文返回 false 且 calSize 置为 0。
 * In the interpolation branch, vertexCoords and vertexSizes provide 1 to 3 source points in matching order; invalid or degenerate contexts return false with calSize set to 0.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeQueryInterpolatedInsertPointSize2D(EMeshAttribute *pEMeshAttribute, int faceID,
    EGFace *pEGFace, ComToPoint &point, const ComToPoint *vertexCoords, const double *vertexSizes,
    int vertexCount, double &calSize);

/**
 * @brief 查询指定位置的各向异性度量张量。
 * Query the anisotropic metric tensor at the specified location.
 * @return true 表示该位置存在各向异性度量，false 表示不存在（应回退使用各向同性尺寸）。
 * Returns true if an anisotropic metric is defined at this location, or false otherwise (fall back to isotropic sizing).
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeQueryAnisoMetric(EMeshAttribute *pEMeshAttribute, const int &faceID,
                                                    EGFace *pEGFace, ComToPoint &coord, ComToTensor &anisoMetric,
                                                    bool &isCompleteMetric);

// ---- 5.3 三维体空间尺寸查询与缓存
// ---- 5.3 3D Volume Size Queries and Cache

/**
 * @brief 查询三维空间中待插入点的目标尺寸（用于体网格细化），并通过 calSize 输出。
 * Query the target size at a 3D insertion point (for volume mesh refinement) and output it via calSize.
 * @details 无上下文的体查询在体自适应关闭时返回目标尺寸 h0；开启后若出现构建、数据或查询错误则抛出 runtime_error，调用方须判定失败。
 * Context-free volume queries return target size h0 when volume adaptivity is disabled; when enabled, build, data, or query errors throw runtime_error and callers must treat them as failures.
 * @return 查询成功返回 true；无有效属性对象或调度器时返回 false。
 * Returns true on success, or false if the attribute object or orchestrator is invalid.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeQueryInsertPointSize3D(EMeshAttribute *pEMeshAttribute, ComPoint &point, double &calSize);

/**
 * @brief 仅按来源单元在三维空间插值，不读取属性或配置；来源为 1 至 4 个点，失败时 calSize 置为 0。
 * Interpolate size in 3D solely from source element vertices without reading attributes or configuration; accepts 1 to 4 source points and sets calSize to 0 on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeInterpolateSourceSize3D(const ComPoint &point,
    const ComPoint *vertexCoords, const double *vertexSizes, int vertexCount, double &calSize);

/**
 * @brief 初始体插点尺寸查询：Uniform 模式返回目标尺寸 h0；体自适应开启时查询尺寸场，否则按来源单元重心坐标插值，不按 MinSize/MaxSize 限幅。
 * Query initial 3D volume insertion point size: returns target size h0 in Uniform mode, queries the sizing field when volume adaptivity is enabled, or otherwise performs barycentric interpolation over the source element without clamping to MinSize/MaxSize.
 * @details 插值分支的来源为 1 至 4 个点，坐标与有限正尺寸须按相同顺序排列；无效上下文返回 false，尺寸场异常向调用方传播。
 * In the interpolation branch, 1 to 4 source points are provided with coordinates and finite positive sizes in matching order; invalid contexts return false, while sizing-field exceptions propagate to the caller.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeQueryInterpolatedInsertPointSize3D(EMeshAttribute *pEMeshAttribute, ComPoint &point,
    const ComPoint *vertexCoords, const double *vertexSizes, int vertexCount, double &calSize);

/**
 * @brief 无来源坐标的兼容入口：支持 Uniform 模式、体自适应查场或单点继承；多点插值须使用带坐标的重载。
 * Compatibility overload without source coordinates: supports Uniform mode, adaptive volume field lookup, or single-point size inheritance; multi-point interpolation requires the coordinate-bearing overload.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeQueryInterpolatedInsertPointSize3D(EMeshAttribute *pEMeshAttribute, ComPoint &point,
                                                                       const double *vertexSizes, int vertexCount, double &calSize);

/**
 * @brief 在已有边界尺寸上应用统一体尺寸源；体自适应关闭时保留原边界规则，非法查询抛出异常。
 * Apply unified volume sizing sources on top of an existing boundary size; preserves the original boundary rule when volume adaptivity is disabled and throws an exception on invalid queries.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API double EMeshAttributeApplyVolumeSourceSize(EMeshAttribute *attribute, const ComPoint &point, double boundarySize);

// =============================== 6. 命令行工具与导出辅助接口 ===============================
// =============================== 6. CLI Tools and Export Helper APIs ===============================

/**
 * @brief 解析主程序命令行参数（含各向异性外场选项）。
 * Parse main-program command-line arguments (including external anisotropic field options).
 * @return true 表示解析成功，false 表示解析失败。
 * Returns true if parsing succeeds, false otherwise.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeParseMainArguments(int argc,
                                                      char *argv[],
                                                      std::string &satPath,
                                                      std::string &satName,
                                                      int &autoGenMesh,
                                                      int &meshLevel,
                                                      EMeshAttributeRuntimeAnisoFieldOptions &anisoOptions,
                                                      std::string &errorMessage);

/**
 * @brief 解析外部完整各向异性场文件路径（.meshb + .implied_metric.solb）。
 * Resolve file paths for an external complete anisotropic field (.meshb + .implied_metric.solb).
 * @return true 表示解析成功，false 表示解析失败。
 * Returns true if path resolution succeeds, false otherwise.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API bool EMeshAttributeResolveExternalAnisoFieldPaths(
    const EMeshAttributeRuntimeAnisoFieldOptions &options,
    const std::string &satPath,
    const std::string &satNameWithoutExt,
    std::string &meshbPath,
    std::string &metricSolbPath,
    std::string &errorMessage);

/**
 * @brief 应用内置 cube100 双线源各向异性测试配置。
 * Apply the built-in cube100 dual-line-source anisotropic test configuration.
 * @return 成功注入的尺寸源数量。
 * Number of sizing sources successfully injected.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API int EMeshAttributeApplyBuiltinCube100DualAnisoLineSources(
    EMeshAttribute *pEMeshAttribute,
    EModel *pEModel,
    const std::string &satNameWithoutExt);

/**
 * @brief 按环境变量开关执行体网格度量细化测试工具。
 * Run the volume mesh metric refinement test tool controlled by environment variables.
 * @details
 * - 读取环境变量 TIANSHUMESH_RUN_TEST_VOLUME_REFINEMENT 与 TIANSHUMESH_OUTPUT_TEST_QUALITY_INFO。
 * Reads environment variables TIANSHUMESH_RUN_TEST_VOLUME_REFINEMENT and TIANSHUMESH_OUTPUT_TEST_QUALITY_INFO.
 * - 输出测试网格及可选的 TetGen 质量报告。
 * Outputs the test mesh and an optional TetGen quality report.
 * @return 0 表示成功或跳过，非 0 表示执行失败。
 * Returns 0 on success or skip, non-zero on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API int EMeshAttributeRunVolumeMetricRefinementTool(
    EMeshAttribute *pEMeshAttribute,
    EMesh *pEMesh,
    EModel *pEModel,
    const char *outputPath,
    const char *fileNamePrefix,
    bool verboseTetGen = false);

/**
 * @brief 计算网格与 CAD 模型的几何邻近度（Hausdorff/BBox）并写入 MeshIOOptions。
 * Compute mesh-to-CAD geometric proximity (Hausdorff/BBox) and write results into MeshIOOptions.
 * @details
 * - 当前按“表面网格顶点 -> CAD 最近点”计算 d_H 统计量（Avg
 * Max / P95）。 / Currently computes d_H statistics (Avg / Max / P95) from surface mesh vertices to closest points on CAD geometry.
 * - 同时写入逐点/逐面邻近度场属性：vertHaus/vertHausBbox、faceHaus/faceHausBbox。
 * Also writes per-vertex and per-face proximity field attributes: vertHaus/vertHausBbox and faceHaus/faceHausBbox.
 * - 归一化量 Haus/Bbox = d_H / D_bbox，其中 D_bbox 来自 EModelGetBBoxDiag。
 * Normalized value Haus/Bbox = d_H / D_bbox, where D_bbox is obtained from EModelGetBBoxDiag.
 * - 成功后会将结果写入 ioOptions.geomProximityOptions_，并自动开启 outHausBbox。
 * On success, stores the results in ioOptions.geomProximityOptions_ and automatically enables outHausBbox.
 * @return 0 表示成功，非 0 表示失败。
 * Returns 0 on success, non-zero on failure.
 * @author 大型电磁工业软件教育部重点实验室
 */
E_ATTRIBUTE_API int EMeshAttributePrepareMeshGeomProximityForExport(
    EMesh *pEMesh,
    EModel *pEModel,
    MeshIOOptions &ioOptions,
    bool verbose = true);

#ifdef TISINTERNAL
#include "../EMeshAttribute/EMeshAttributeInternal.h"
#endif // TISINTERNAL

#endif // TIANSHUMESH_COMLIB_EMESHATTRIBUTE_H_
