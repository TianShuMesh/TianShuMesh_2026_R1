// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComConstants.h
 * @brief 定义网格生成与优化使用的枚举、索引组合和共享配置类型。
 * Defines enums, index combinations, and shared configuration types used in mesh generation and optimization.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMCONSTANTS_H_
#define TIANSHUMESH_COMMON_COMCONSTANTS_H_

#include "ComPoint.h"
#include "ComPeriodic.h"

#include <any>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <typeindex>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// =============================== 基础常量与数值工具 ===============================
// =============================== Basic Constants and Numerical Utilities ===============================
// 常量宏和数值辅助宏保留原有名称，避免影响既有调用点。
// Constant macros and numerical helper macros retain their original names to avoid breaking existing call sites.

#define STRLEN 512
#define ZERO_1 1.0e-1
#define ZERO_2 1.0e-2
#define ZERO_3 1.0e-3
#define ZERO_4 1.0e-4
#define ZERO_6 1.0e-6
#define ZERO_7 1.0e-7
#define ZERO_9 1.0e-9
#define ZERO_10 1.0e-10
#define ZERO_15 1.0e-15
#define ZERO_20 1.0e-20
#define ZERO_30 1.0e-30

#define PI 3.1415926535897932385

// double 类型的机器精度。
// Machine epsilon for double.
const double DBL_EPS = std::numeric_limits<double>::epsilon();
// 将接近于 0 的 double 值截断为 0。
// Truncates double values close to zero to 0.0.
#define TRUNCATE_DBL_TO_ZERO(value) ((std::abs(value) < (DBL_EPS)) ? 0.0 : (value))

// =============================== 枚举定义 ===============================
// =============================== Enumeration Definitions ===============================
// 跨模块共享的枚举集中放在这里，未被本文件使用的类型先于本文件内部依赖的类型。
// Cross-module shared enums are grouped here, with types unused locally placed before those depended on within this header.

// 坐标系类型。
// Coordinate system type.
enum TianShuMeshCoordinateSystemType
{
    // 直角坐标系。
    // Rectangular (Cartesian) coordinate system.
    TIANSHUMESH_RECTANGULA = 0,
    // 柱坐标系。
    // Cylindrical coordinate system.
    TIANSHUMESH_CYLINDRICAL = 1,
    // 球坐标系。
    // Spherical coordinate system.
    TIANSHUMESH_SPHERICAL = 2,
};

// 角度单位枚举。
// Angle unit enumeration.
enum TianShuMeshUnitAngle
{
    // 弧度。
    // Radians.
    TIANSHUMESH_RAD,
    // 角度（度）。
    // Degrees.
    TIANSHUMESH_DEG,
    // 度秒格式。
    // Degrees-seconds format.
    TIANSHUMESH_DEGSEC,
    // 度分格式。
    // Degrees-minutes format.
    TIANSHUMESH_DEGMIN,
};

// 距离单位枚举。
// Distance unit enumeration.
enum TianShuMeshUnitDistance
{
    // 千米。
    // Kilometers (km).
    TIANSHUMESH_KM,
    // 米。
    // Meters (m).
    TIANSHUMESH_M,
    // 分米。
    // Decimeters (dm).
    TIANSHUMESH_DM,
    // 厘米。
    // Centimeters (cm).
    TIANSHUMESH_CM,
    // 毫米。
    // Millimeters (mm).
    TIANSHUMESH_MM,
    // 微米。
    // Micrometers (um).
    TIANSHUMESH_UM,
    // 纳米。
    // Nanometers (nm).
    TIANSHUMESH_NM,
    // 英寸。
    // Inches.
    TIANSHUMESH_INCH,
    // 微英寸。
    // Microinches.
    TIANSHUMESH_UINCH,
    // 密耳（mil）单位，保留原枚举名拼写。
    // Mil unit (1/1000 inch); original enum spelling preserved.
    TIANSHUMESH_MIL,
};

enum TianShuMeshLanguageType
{
    // 中文。
    // Chinese language.
    TIANSHUMESH_CHINESE = 0,
    // 英文。
    // English language.
    TIANSHUMESH_ENGLISH = 1,
};

enum TianShuMeshEGEntityType
{
    // 未知实体，保留原枚举名拼写。
    // Unknown geometric entity; original enum spelling preserved.
    TIANSHUMESH_EG_UNKNOW = 0,
    // 体实体。
    // Geometric region (solid/volume) entity.
    TIANSHUMESH_EG_REGION = 1,
    // 面实体。
    // Geometric face entity.
    TIANSHUMESH_EG_FACE = 2,
    // 边实体。
    // Geometric edge entity.
    TIANSHUMESH_EG_EDGE = 3,
    // 顶点实体，保留原枚举名拼写。
    // Geometric vertex entity; original enum spelling preserved.
    TIANSHUMESH_EG_VERTER = 4,
    // 环实体。
    // Geometric loop entity.
    TIANSHUMESH_EG_LOOP = 5,
    // 共边实体。
    // Geometric coedge entity.
    TIANSHUMESH_EG_COEDGE = 6,
};

enum class EGEntityClassType : int
{
    // 体网格点分裂后，未被点移除流程删除的辅助点。
    // Residual auxiliary vertex created by volume-mesh vertex splitting and not removed by the vertex-removal pass.
    Auxiliary = -3,
    Unknown = -2,
    Entity = -1,
    Vertex = 0,
    Edge = 1,
    Face = 2,
    Region = 3,
};

/**
 * @brief 返回几何实体类别对应的整数编码。
 * Returns the integer code corresponding to a geometric entity class type.
 * @author 大型电磁工业软件教育部重点实验室
 */
constexpr int EGEntityClassTypeToInt(const EGEntityClassType entityType) noexcept
{
    return static_cast<int>(entityType);
}

/**
 * @brief 将整数编码转换为几何实体类别。
 * Converts an integer code to a geometric entity class type.
 * @author 大型电磁工业软件教育部重点实验室
 */
constexpr EGEntityClassType IntToEGEntityClassType(const int entityType) noexcept
{
    switch (entityType)
    {
    case -3:
        return EGEntityClassType::Auxiliary;
    case -2:
        return EGEntityClassType::Unknown;
    case -1:
        return EGEntityClassType::Entity;
    case 0:
        return EGEntityClassType::Vertex;
    case 1:
        return EGEntityClassType::Edge;
    case 2:
        return EGEntityClassType::Face;
    case 3:
        return EGEntityClassType::Region;
    default:
        return EGEntityClassType::Unknown;
    }
}

enum class EMEntityClassType : int
{
    Unknown = -2,
    Entity = -1,
    Vertex = 0,
    Edge = 1,
    Face = 2,
    Region = 3,
};

enum TianShuMeshEGFaceType
{
    // EGFace 未取得有效 CFACE 归属；不对应有效阶段 faceType。
    // EGFace has no valid CFACE ownership and does not correspond to a valid pipeline faceType.
    TIANSHUMESH_EG_FACE_UNKNOWN = 0,
    // EGFace 对应的 FACE 只有 front/back 中一个有效 CFACE，且该 CFACE 属于一个 CSHELL；对应普通边界面。
    // Underlying FACE has only one valid front/back CFACE belonging to a CSHELL; corresponds to an ordinary boundary face.
    TIANSHUMESH_EG_FACE_BOUNDARY = 1,
    // EGFace 对应的 FACE 同时有 front/back CFACE，且两个 CFACE 属于同一个 CSHELL；对应同一 EGRegion 内部壳面。
    // Underlying FACE has both front and back CFACEs belonging to the same CSHELL; corresponds to an interior baffle/shell face within a single EGRegion.
    TIANSHUMESH_EG_FACE_INNER = 2,
    // EGFace 对应的 FACE 同时有 front/back CFACE，但两个 CFACE 分属不同 CSHELL；对应相邻 EGRegion 共享界面。
    // Underlying FACE has both front and back CFACEs belonging to different CSHELLs; corresponds to an interface shared by adjacent EGRegions.
    TIANSHUMESH_EG_FACE_INTERNAL = 3,
    // 有效 CFACE 仅归属 CELL2D 的独立薄片，允许无相邻四面体。
    // Standalone thin sheet whose valid CFACE belongs only to CELL2D; allowed to have no adjacent tetrahedra.
    TIANSHUMESH_EG_FACE_STANDALONE_SHEET = 4,
};

enum TianShuMeshEGPeriodType
{
    // u、v 方向均为非周期。
    // Non-periodic in both u and v.
    TIANSHUMESH_EG_PERIOD_NON = 0,
    // u 方向周期，v 方向非周期。
    // Periodic in u, non-periodic in v.
    TIANSHUMESH_EG_PERIOD_U = 1,
    // u 方向非周期，v 方向周期。
    // Non-periodic in u, periodic in v.
    TIANSHUMESH_EG_PERIOD_V = 2,
    // u、v 方向均为周期。
    // Periodic in both u and v.
    TIANSHUMESH_EG_PERIOD_UV = 3,
};

enum TianShuMeshEGNoClosedType
{
    // 所有边界线均封闭。
    // All boundary curves are closed.
    TIANSHUMESH_EG_NOCLOSED_NON = 0,
    // 外环上存在非封闭且非周期曲线。
    // Non-closed, non-periodic curve exists on the outer loop.
    TIANSHUMESH_EG_NOCLOSED_E = 1,
    // 内环上存在非封闭曲线。
    // Non-closed curve exists on an inner loop.
    TIANSHUMESH_EG_NOCLOSED_I = 2,
    // 外环和内环上均存在非封闭曲线。
    // Non-closed curves exist on both outer and inner loops.
    TIANSHUMESH_EG_NOCLOSED_EI = 3,

};

enum TianShuMeshEGLoopType
{
    // 未识别的环类型。
    // Unrecognized loop type.
    TIANSHUMESH_EG_LOOP_UNKNOWN = 0,
    // 外闭环。
    // External (outer) closed loop.
    TIANSHUMESH_EG_LOOP_EXTERNAL = 1,
    // 内闭环。
    // Internal (inner) closed loop.
    TIANSHUMESH_EG_LOOP_INTERNAL = 2,
};

// ---- EMeshAdaptiveRefine CAD 边界几何查询结果
// CAD Boundary Geometry Query Results for EMeshAdaptiveRefine ----
// 以下类型由 EMeshAdaptiveRefine 库使用，用于承载 EModel 对裁剪几何边、裁剪几何面和几何体的查询结果。
// Used by EMeshAdaptiveRefine to carry EModel query results on trimmed edges, trimmed faces, and regions.
// 这些类型只描述查询状态与返回数据，实际几何查询由 EModel 库完成。
// These types describe only query status and returned data; actual geometric queries are performed by the EModel library.

// 点投影到裁剪几何边后的所在位置。
// Location classification of a point projected onto a trimmed geometric edge.
enum class EModelTrimmedEdgeProjectionStatus
{
    // 查询失败或投影结果无效。
    // Query failed or projection result is invalid.
    Invalid,
    // 投影点位于裁剪边内部。
    // Projected point lies in the interior of the trimmed edge.
    Interior,
    // 投影点位于裁剪边端点容差范围内。
    // Projected point lies within endpoint tolerance of the trimmed edge.
    Endpoint
};

// 点到裁剪几何边的投影结果，供 EMeshAdaptiveRefine 构造 CAD 边插点证书。
// Point-to-trimmed-edge projection result used by EMeshAdaptiveRefine to construct CAD edge point-insertion certificates.
struct EModelTrimmedEdgeProjectionResult
{
    // 是否取得有效投影结果。
    // Whether a valid projection result was obtained.
    bool valid = false;
    // 投影点在裁剪边上的位置分类。
    // Position classification of the projected point on the trimmed edge.
    EModelTrimmedEdgeProjectionStatus status = EModelTrimmedEdgeProjectionStatus::Invalid;
    // 裁剪边上的最近投影点。
    // Closest projected point on the trimmed edge.
    ComPoint point;
    // 投影点对应的曲线参数。
    // Curve parameter corresponding to the projected point.
    double parameter = 0.0;
    // 裁剪边参数范围下限。
    // Lower bound of the trimmed edge parameter range.
    double parameterMinimum = 0.0;
    // 裁剪边参数范围上限。
    // Upper bound of the trimmed edge parameter range.
    double parameterMaximum = 0.0;
    // 底层曲线是否为周期曲线。
    // Whether the underlying curve is periodic.
    bool periodic = false;
    // 周期曲线的参数周期；非周期曲线为 0。
    // Parameter period of a periodic curve; 0 for non-periodic curves.
    double period = 0.0;
    // 输入点到投影点的空间距离。
    // Spatial distance from the input point to the projected point.
    double distance = 0.0;
};

// 点投影到裁剪几何面后的区域分类。
// Containment classification of a point projected onto a trimmed geometric face.
enum class EModelTrimmedFaceContainment
{
    // 查询失败或投影结果无效。
    // Query failed or projection result is invalid.
    Invalid,
    // 投影点位于裁剪面内部。
    // Projected point lies inside the trimmed face.
    Interior,
    // 投影点位于裁剪面边界。
    // Projected point lies on the boundary of the trimmed face.
    Boundary,
    // 投影点位于裁剪面外部。
    // Projected point lies outside the trimmed face.
    Outside
};

// 点到裁剪几何面的投影结果，供 EMeshAdaptiveRefine 校验 CAD 面内插点及边界归属。
// Point-to-trimmed-face projection result used by EMeshAdaptiveRefine to validate interior face insertions and boundary ownership.
struct EModelTrimmedFaceProjectionResult
{
    // 是否取得有效投影结果。
    // Whether a valid projection result was obtained.
    bool valid = false;
    // 投影点相对裁剪面的区域分类。
    // Containment classification of the projected point relative to the trimmed face.
    EModelTrimmedFaceContainment containment = EModelTrimmedFaceContainment::Invalid;
    // 裁剪面上的最近投影点。
    // Closest projected point on the trimmed face.
    ComPoint point;
    // 投影点处的底层曲面法向。
    // Underlying surface normal at the projected point.
    ComPoint normal;
    // 投影点的曲面 U 参数。
    // Surface U parameter of the projected point.
    double parameterU = 0.0;
    // 投影点的曲面 V 参数。
    // Surface V parameter of the projected point.
    double parameterV = 0.0;
    // 输入点到投影点的空间距离。
    // Spatial distance from the input point to the projected point.
    double distance = 0.0;
    // ACIS FACE 的方向标志。
    // Sense (orientation) flag of the ACIS FACE.
    int faceSense = 0;
};

// 点相对几何体的包含关系，供 EMeshAdaptiveRefine 验证边界面两侧与所属 Region 的一致性。
// Point containment relative to a geometric region, used by EMeshAdaptiveRefine to verify consistency between both sides of a boundary face and its owning Region.
enum class EModelRegionPointContainment
{
    // 查询失败或无法判定。
    // Query failed or containment could not be determined.
    Unknown,
    // 点位于几何体内部。
    // Point lies inside the geometric region.
    Inside,
    // 点位于几何体边界。
    // Point lies on the boundary of the geometric region.
    Boundary,
    // 点位于几何体外部。
    // Point lies outside the geometric region.
    Outside
};

// ---- 本文件使用的枚举，按后续首次使用顺序排列
// Enums Used in This Header (Ordered by First Reference Below) ----

// 日志文件格式。
// Log file format.
enum class LogFileFormat
{
    // 纯文本格式（每行纯值，行内无 key=）。
    // Plain text format (raw values per line without key= prefixes).
    Text,
    // JSON 格式（每行一个 JSON 对象）。
    // JSON Lines format (one JSON object per line).
    Json,
    // logfmt 格式（严格 key=value 串）。
    // Logfmt format (strict key=value pairs).
    Logfmt,
};

// 网格属性数据类型。
// Mesh attribute data type.
enum class MeshAttrDataType
{
    // 整型属性。
    // Integer attribute.
    Int,
    // UChar, // 预留注释（未启用）：无符号字符型属性。
    // Reserved (disabled): unsigned char attribute.
    // 双精度浮点型属性。
    // Double-precision floating-point attribute.
    Dbl
};

// 属性维度枚举。
// Attribute dimension enumeration.
enum class MeshAttrDim
{
    // 标量属性。
    // Scalar attribute.
    SCALAR,
    // 向量属性。
    // Vector attribute.
    VECTOR,
};

// 输入文件格式。
// Input file format.
enum class InFileFormat
{
    // ACIS SAT 文件格式。
    // ACIS SAT file format.
    SAT = 0,
    // STEP 文件格式。
    // STEP file format.
    STEP = 1,
    // STP 文件格式（STEP 的另一种常见扩展名）。
    // STP file format (common alternate extension for STEP).
    STP = 2,

    // TetView 网格文件格式。
    // TetView mesh file format.
    TETVIEW = 101,
    // VTK 文件格式。
    // VTK file format.
    VTK = 102,
    // OBJ 文件格式。
    // OBJ file format.
    OBJ = 103,
    // STL 文件格式。
    // STL file format.
    STL = 104,
    // PLY 文件格式。
    // PLY file format.
    PLY = 105,
    // OFF 文件格式。
    // OFF file format.
    OFF = 106,
    // Gmsh MSH 文件格式。
    // Gmsh MSH file format.
    MSH = 107,
};

// 网格尺寸模式枚举。
// Mesh sizing mode enumeration.
enum class MeshSizingMode
{
    // 统一使用目标网格尺寸 h0。
    // Uniformly uses the target mesh size h0.
    Uniform = 0,
    // 高级模式。
    // Advanced adaptive sizing mode.
    Advanced = 1,
    // 自动模式。
    // Automatic sizing mode.
    Auto = 2
};

// 线搜索方式。
// Line-search method.
enum class LineSearchWay
{
    // 使用强 Wolfe 条件的标准线搜索实现（遵循《Numerical Optimization》第二版算法）。
    // Standard line-search implementation enforcing strong Wolfe conditions (following Numerical Optimization, 2nd ed.).
    STRONG_WOLFE,
    // 强条件线搜索标准实现（对应枚举 MORE_THUENTE，同样满足强 Wolfe 条件）。
    // Standard line-search implementation with strong Wolfe step conditions (corresponding to MORE_THUENTE).
    MORE_THUENTE,
};

// 目标函数计算方式。
// Objective-function aggregation method.
enum class CalculateWay
{
    // 空腔所有网格质量函数加和。
    // Sum of mesh quality function values across all elements in the cavity.
    SUM,
    // 空腔所有网格质量函数最大值。
    // Maximum mesh quality function value across all elements in the cavity.
    MAX,
    // 空腔所有网格质量函数向量的 p 范数，默认为归一化形式，常取 p=2。
    // Normalized p-norm of the cavity mesh quality vector (commonly p=2).
    P_NORM,
    // 空腔所有网格质量函数向量的 p 范数极限，用于拟合 MAX，常取 p=13。
    // High-order p-norm limit of the cavity mesh quality vector approximating MAX (commonly p=13).
    P_NORM_LIMIT,
};

// 网格优化光滑化方法。
// Numerical smoothing method for mesh optimization.
enum class MeshSmoothType
{
    // 共轭梯度法。
    // Conjugate gradient method.
    CONJUGATE_GRADIENT,
    // L-BFGS 拟牛顿法。
    // Limited-memory BFGS (L-BFGS) method.
    LBFGS,
    // 使用逐单元方向不等式约束的数值光顺。
    // Numerical smoothing with per-element directional inequality constraints.
    MinNLC,

    // 梯度下降法。
    // Gradient descent method.
    GD,
    // 共轭梯度法。
    // Conjugate gradient method.
    CG,
    // 拟牛顿法。
    // Quasi-Newton method.
    QN,
};

// 网格优化方式。
// Mesh smoothing scope mode.
enum class MeshSmoothWay
{
    // 一次优化单个顶点。
    // Optimizes a single vertex at a time.
    SIGLE_VERT,
    // 一次优化单个网格单元的所有顶点。
    // Optimizes all vertices of a single mesh element at a time.
    SIGLE_REGION,
    // 一次优化多个网格单元的顶点。
    // Optimizes vertices across a patch of multiple mesh elements at once.
    PATCH_REGION,
    // 一次优化所有网格单元的顶点。
    // Optimizes vertices across all mesh elements globally.
    ALL_REGION,
};

enum class MeshQualityMetric
{
    // 边长比。
    // Edge ratio.
    EDGE_RATIO,
    // 纵横比（Delta）。
    // Aspect ratio (Delta).
    ASPECT_DELTA,
    // 纵横比（Frobenius 范数）。
    // Aspect Frobenius norm.
    ASPECT_FROBENIUS,
    // 纵横比（gamma）。
    // Aspect gamma.
    ASPECT_GAMMA,
    // 纵横比（Aspect Ratio）。
    // Aspect ratio.
    ASPECT_RATIO,
    // 折叠比率。
    // Collapse ratio.
    COLLAPSE_RATIO,
    // 加权条件数。
    // Weighted condition number.
    WEIGHTED_CONDITION_NUMBER,
    // 变形度量。
    // Distortion metric.
    DISTORTION,
    // 雅可比行列式度量。
    // Jacobian metric.
    JACOBIAN,
    // 最小二面角。
    // Minimum dihedral angle.
    MIN_ANGLE,
    // 平均二面角。
    // Average dihedral angle.
    AVERAGE_ANGLE,
    // 半径比率（Radius Ratio）。
    // Radius ratio.
    RADIUS_RATIO,
    // 相对大小平方（Relative Size Squared）。
    // Relative size squared.
    RELATIVE_SIZE_SQUARED,
    // 缩放雅可比度量。
    // Scaled Jacobian metric.
    SCALED_JACOBIAN,
    // 网格形状度量（Shape Metric）。
    // Mesh shape metric.
    SHAPE,
    // 网格形状和相对大小度量（Shape and Size）。
    // Combined shape and relative size metric.
    SHAPE_AND_SIZE,
    // 体积（Volume）。
    // Element volume.
    VOLUME,
    // 网格偏斜度，以体积定义（基于均方根边长）。
    // Volume-based skewness defined from root-mean-square edge length.
    SKEWNESS,
    // 网格偏斜度，以四面体面的三角形角度定义。
    // Skewness defined from triangle angles of tetrahedral faces.
    SKEWNESS_TRI_ANGLE,
    // 网格偏斜度，以四面体的二面角定义。
    // Skewness defined from tetrahedral dihedral angles.
    SKEWNESS_DIHE_ANGLE,
    // 网格偏斜度，以体积定义（基于外接球半径）。
    // Equivolume skewness defined from volume and circumradius.
    EQUIVOLUME_SKEWNESS,
    // 网格偏斜度（等角偏斜度），结合四面体面三角形角度与二面角定义。
    // Equiangle skewness defined from both tetrahedral face triangle angles and dihedral angles.
    EQUIANGLE_SKEWNESS,
    // 体积-长度比。
    // Volume-to-length ratio.
    VOL_LEN_RATIO,
};

// 网格质量函数。
// Mesh quality objective functions.
enum class MeshQualityFunc
{
    // 边长比函数。
    // Edge ratio objective function.
    EDGE_RATIO_FUNC,
    // 纵横比（Delta）函数。
    // Aspect Delta objective function.
    ASPECT_DELTA_FUNC,
    // 纵横比（Frobenius 范数）函数。
    // Aspect Frobenius objective function.
    ASPECT_FROBENIUS_FUNC,
    // 纵横比（gamma）函数。
    // Aspect gamma objective function.
    ASPECT_GAMMA_FUNC,
    // 纵横比（Aspect Ratio）函数。
    // Aspect ratio objective function.
    ASPECT_RATIO_FUNC,
    // 【未实现】折叠比率函数。
    // [Not implemented] Collapse ratio objective function.
    COLLAPSE_RATIO_FUNC,
    // 加权条件数函数。
    // Weighted condition number objective function.
    WEIGHTED_CONDITION_NUMBER_FUNC,
    // 【未实现】变形度量函数。
    // [Not implemented] Distortion objective function.
    DISTORTION_FUNC,
    // 雅可比函数（不建议单独使用）。
    // Jacobian objective function (not recommended for standalone use).
    JACOBIAN_FUNC,
    // 最小二面角函数。
    // Minimum dihedral angle objective function.
    MIN_ANGLE_FUNC,
    // 【未实现】平均二面角函数。
    // [Not implemented] Average dihedral angle objective function.
    AVERAGE_ANGLE_FUNC,
    // 半径比率（Radius Ratio）函数。
    // Radius ratio objective function.
    RADIUS_RATIO_FUNC,
    // 【未实现】相对大小平方（Relative Size Squared）函数。
    // [Not implemented] Relative size squared objective function.
    RELATIVE_SIZE_SQUARED_FUNC,
    // 缩放雅可比函数。
    // Scaled Jacobian objective function.
    SCALED_JACOBIAN_FUNC,
    // 网格形状度量（Shape Metric）函数。
    // Shape metric objective function.
    SHAPE_FUNC,
    // 【未实现】网格形状和相对大小度量（Shape and Size）函数。
    // [Not implemented] Shape-and-size objective function.
    SHAPE_AND_SIZE_FUNC,
    // 体积（Volume）函数（不建议单独使用）。
    // Volume objective function (not recommended for standalone use).
    VOLUME_FUNC,
    // 网格偏斜度函数，以体积定义（基于均方根边长）。
    // Volume-based skewness objective function using root-mean-square edge length.
    SKEWNESS_FUNC,
    // 【未实现】网格偏斜度函数，以四面体面的三角形角度定义。
    // [Not implemented] Skewness objective function based on tetrahedral face triangle angles.
    SKEWNESS_TRI_ANGLE_FUNC,
    // 【未实现】网格偏斜度函数，以四面体的二面角定义。
    // [Not implemented] Skewness objective function based on tetrahedral dihedral angles.
    SKEWNESS_DIHE_ANGLE_FUNC,
    // 网格偏斜度函数，以体积定义（基于外接球半径）。
    // Equivolume skewness objective function based on circumradius.
    EQUIVOLUME_SKEWNESS_FUNC,
    // 【未实现】等角偏斜度函数，结合四面体面三角形角度与二面角定义。
    // [Not implemented] Equiangle skewness objective function based on tetrahedral face triangle angles and dihedral angles.
    EQUIANGLE_SKEWNESS_FUNC,
    // 体积-长度比函数。
    // Volume-to-length ratio objective function.
    VOL_LEN_RATIO_FUNC,
};

// 网格优化流程中的执行步骤。
// Execution steps in the mesh optimization pipeline.
enum class MeshOptiProcedureType
{
    // 拓扑优化。
    // Topology optimization.
    TOPOLOGY_OPTIMIZATION,
    // 壳单元转换（壳变换）。
    // Shell transformation.
    SHELL_TRANSFORMATION,
    // Laplacian 光顺。
    // Laplacian smoothing.
    SMOOTH_LAPLACIAN,
    // 薄元分解。
    // Thin-element (sliver) decomposition.
    THIN_ELEMENT_DECOMPOSITION,
    // 基于数值优化的光顺。
    // Optimization-based numerical smoothing.
    SMOOTH_OPTIMIZATION,
};

// 日志消息级别。
// Log message severity level.
enum class LogLevel
{
    // 细粒度调试信息。
    // Fine-grained trace diagnostics.
    Trace,
    // 调试信息。
    // Debug information.
    Debug,
    // 一般信息。
    // Informational messages.
    Info,
    // 警告信息。
    // Warning messages.
    Warn,
    // 错误信息。
    // Error messages.
    Error,
    // 致命错误。
    // Fatal errors.
    Fatal,
    // 性能信息。
    // Performance metrics.
    Perf,
    // 统计信息。
    // Statistical summaries.
    Stat,
};

// 日志文件语言。
// Log file language.
enum class LogFileLanguage
{
    // 英文。
    // English language.
    English,
    // 中文。
    // Chinese language.
    Chinese,
};

/**
 * @brief 日志文件格式对应扩展名。
 * Returns the file extension corresponding to a log file format.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline const char *LogFileFormatExt(LogFileFormat f)
{
    switch (f)
    {
    case LogFileFormat::Text:
        return "txt";
    case LogFileFormat::Json:
        return "json";
    case LogFileFormat::Logfmt:
        return "logfmt";
    default:
        return "txt";
    }
}

// =============================== 常用轻量结构体 ===============================
// =============================== Common Lightweight Structs ===============================
// 这些类型主要承载少量 ID、几何点或拓扑辅助数据，保持简单值类型语义。
// Lightweight value types carrying small sets of IDs, geometric points, or auxiliary topological data.

// ---- ID 组合键
// Composite ID Keys ----
// 组合键的哈希函数保持原有排序和混合逻辑，用于无序容器索引。
// Composite-key hash functions retain their original sorting and mixing logic for unordered-container indexing.

// 禁止未初始化直接使用。
// Do not use without initialization.
// 临时变量初始化示例：ComboFourInt a{};
// Example for local variable initialization: ComboFourInt a{};
// 类成员变量请在构造函数中初始化，例如 region_ = {};
// Initialize class members in constructors, e.g. region_ = {};

struct ComboToInt
{
    int value_[2];

    /**
     * @brief 初始化 ComboToInt 的默认状态。
     * Initializes ComboToInt to its default state.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboToInt()
    {
        value_[0] = -1;
        value_[1] = -1;
    }

    /**
     * @brief 用 value1、value2 初始化 ComboToInt。
     * Initializes ComboToInt with value1 and value2.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboToInt(const int &value1, const int &value2)
    {
        value_[0] = value1;
        value_[1] = value2;
    }

    /**
     * @brief 判断 `(value_[0] == other.value_[0]) && (value_[1] == other.value_[1])` 是否成立。
     * Checks whether `(value_[0] == other.value_[0]) && (value_[1] == other.value_[1])` holds.
     * @author 大型电磁工业软件教育部重点实验室
     */
    bool operator==(const ComboToInt &other) const
    {
        return (value_[0] == other.value_[0]) && (value_[1] == other.value_[1]);
    }

    /**
     * @brief 将两个无符号顶点编号原地按升序排列。
     * Sorts two unsigned vertex IDs in ascending order in place.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static inline void sort2(uint32_t &a, uint32_t &b) noexcept
    {
        if (a > b)
            std::swap(a, b);
    }

    /**
     * @brief 将组合内的编号按升序原位排列。
     * Sorts the IDs in the combination in ascending order in place.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void sort() noexcept
    {
        uint32_t a = value_[0], b = value_[1];
        sort2(a, b);
        value_[0] = a;
        value_[1] = b;
    }

    /**
     * @brief 计算对象用于哈希表查找的键值。
     * Computes the hash key of the object for hash-table lookup.
     * @author 大型电磁工业软件教育部重点实验室
     */
    inline std::size_t get_hash() const noexcept
    {
        uint32_t a = value_[0], b = value_[1];
        sort2(a, b);

        constexpr uint64_t P1 = 0x9e3779b185ebca87ULL;
        constexpr uint64_t P2 = 0xc2b2ae3d27d4eb4fULL;

        uint64_t mix = a * P1 ^ b * P2;
        return static_cast<std::size_t>(mix);
    }
};

namespace std {
template <>
struct hash<ComboToInt>
{
    /**
     * @brief 返回 `edge.get_hash()` 的结果。
     * Returns the result of `edge.get_hash()`.
     * @author 大型电磁工业软件教育部重点实验室
     */
    size_t operator()(const ComboToInt &edge) const { return edge.get_hash(); }
};
} // namespace std

struct ComboThreeInt
{
    int value_[3];
    /**
     * @brief 初始化 ComboThreeInt 的默认状态。
     * Initializes ComboThreeInt to its default state.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboThreeInt()
    {
        value_[0] = -1;
        value_[1] = -1;
        value_[2] = -1;
    }

    /**
     * @brief 用 value1、value2、value3 初始化 ComboThreeInt。
     * Initializes ComboThreeInt with value1, value2, and value3.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboThreeInt(const int &value1, const int &value2, const int &value3)
    {
        value_[0] = value1;
        value_[1] = value2;
        value_[2] = value3;
    }

    /**
     * @brief 判断 `value_[0] == other.value_[0] && value_[1] == other.value_[1] && value_[2] == other.value_[2]` 是否成立。
     * Checks whether `value_[0] == other.value_[0] && value_[1] == other.value_[1] && value_[2] == other.value_[2]` holds.
     * @author 大型电磁工业软件教育部重点实验室
     */
    bool operator==(const ComboThreeInt &other) const
    {
        return value_[0] == other.value_[0] &&
               value_[1] == other.value_[1] &&
               value_[2] == other.value_[2];
    }

    /**
     * @brief 将三个无符号顶点编号原地按升序排列。
     * Sorts three unsigned vertex IDs in ascending order in place.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static inline void sort3(uint32_t &a, uint32_t &b, uint32_t &c) noexcept
    {
        if (a > b)
            std::swap(a, b);
        if (b > c)
            std::swap(b, c);
        if (a > b)
            std::swap(a, b);
    }

    /**
     * @brief 将组合内的编号按升序原位排列。
     * Sorts the IDs in the combination in ascending order in place.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void sort() noexcept
    {
        uint32_t a = value_[0], b = value_[1], c = value_[2];
        sort3(a, b, c);
        value_[0] = a;
        value_[1] = b;
        value_[2] = c;
    }

    /**
     * @brief 计算对象用于哈希表查找的键值。
     * Computes the hash key of the object for hash-table lookup.
     * @author 大型电磁工业软件教育部重点实验室
     */
    inline std::size_t get_hash() const noexcept
    {
        uint32_t a = value_[0], b = value_[1], c = value_[2];
        sort3(a, b, c);

        constexpr uint64_t P1 = 0x9e3779b185ebca87ULL;
        constexpr uint64_t P2 = 0xc2b2ae3d27d4eb4fULL;
        constexpr uint64_t P3 = 0x165667919e3779f9ULL;

        uint64_t mix = a * P1 ^ b * P2 ^ c * P3;
        return static_cast<std::size_t>(mix);
    }
};

namespace std {
template <>
struct hash<ComboThreeInt>
{
    /**
     * @brief 返回 `face.get_hash()` 的结果。
     * Returns the result of `face.get_hash()`.
     * @author 大型电磁工业软件教育部重点实验室
     */
    size_t operator()(const ComboThreeInt &face) const { return face.get_hash(); }
};
} // namespace std

struct ComboFourInt
{
    int value_[4];
    /**
     * @brief 初始化 ComboFourInt 的默认状态。
     * Initializes ComboFourInt to its default state.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboFourInt()
    {
        value_[0] = -1;
        value_[1] = -1;
        value_[2] = -1;
        value_[3] = -1;
    }

    /**
     * @brief 用 value1、value2、value3、value4 初始化 ComboFourInt。
     * Initializes ComboFourInt with value1, value2, value3, and value4.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboFourInt(const int &value1, const int &value2, const int &value3, const int &value4)
    {
        value_[0] = value1;
        value_[1] = value2;
        value_[2] = value3;
        value_[3] = value4;
    }

    /**
     * @brief 判断两个操作数是否相等。
     * Checks whether two operands are equal.
     * @author 大型电磁工业软件教育部重点实验室
     */
    bool operator==(const ComboFourInt &other) const
    {
        return value_[0] == other.value_[0] &&
               value_[1] == other.value_[1] &&
               value_[2] == other.value_[2] &&
               value_[3] == other.value_[3];
    }

    /**
     * @brief 将四个无符号顶点编号原地按升序排列。
     * Sorts four unsigned vertex IDs in ascending order in place.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static inline void sort4(uint32_t &a, uint32_t &b, uint32_t &c, uint32_t &d) noexcept
    {
        if (a > b)
            std::swap(a, b);
        if (c > d)
            std::swap(c, d);
        if (a > c)
            std::swap(a, c);
        if (b > d)
            std::swap(b, d);
        if (b > c)
            std::swap(b, c);
    }

    /**
     * @brief 将组合内的编号按升序原位排列。
     * Sorts the IDs in the combination in ascending order in place.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void sort() noexcept
    {
        uint32_t a = value_[0], b = value_[1], c = value_[2], d = value_[3];
        sort4(a, b, c, d);
        value_[0] = a;
        value_[1] = b;
        value_[2] = c;
        value_[3] = d;
    }

    /**
     * @brief 计算对象用于哈希表查找的键值。
     * Computes the hash key of the object for hash-table lookup.
     * @author 大型电磁工业软件教育部重点实验室
     */
    inline std::size_t get_hash() const noexcept
    {
        uint32_t a = value_[0], b = value_[1], c = value_[2], d = value_[3];
        sort4(a, b, c, d);

        constexpr uint64_t P0 = 0x9E3779B185EBCA87ULL;
        constexpr uint64_t P1 = 0xC2B2AE3D27D4EB4FULL;
        constexpr uint64_t P2 = 0x165667B19E3779F9ULL;
        constexpr uint64_t P3 = 0xD4EBB3B2AE3D27C3ULL;

        uint64_t mix = a * P0 ^ b * P1 ^ c * P2 ^ d * P3;
        return static_cast<std::size_t>(mix);
    }
};

namespace std {
template <>
struct hash<ComboFourInt>
{
    /**
     * @brief 返回 `region.get_hash()` 的结果。
     * Returns the result of `region.get_hash()`.
     * @author 大型电磁工业软件教育部重点实验室
     */
    size_t operator()(const ComboFourInt &region) const { return region.get_hash(); }
};
} // namespace std

struct ComboSixInt
{
    int value_[6];
    /**
     * @brief 初始化 ComboSixInt 的默认状态。
     * Initializes ComboSixInt to its default state.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboSixInt()
    {
        value_[0] = -1;
        value_[1] = -1;
        value_[2] = -1;
        value_[3] = -1;
        value_[4] = -1;
        value_[5] = -1;
    }

    /**
     * @brief 用 value1、value2、value3、value4、value5、value6 初始化 ComboSixInt。
     * Initializes ComboSixInt with value1 through value6.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboSixInt(const int &value1, const int &value2, const int &value3, const int &value4, const int &value5, const int &value6)
    {
        value_[0] = value1;
        value_[1] = value2;
        value_[2] = value3;
        value_[3] = value4;
        value_[4] = value5;
        value_[5] = value6;
    }
};

struct ComboFourDouble
{
    double value_[4];
    /**
     * @brief 初始化 ComboFourDouble 的默认状态。
     * Initializes ComboFourDouble to its default state.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboFourDouble()
    {
        value_[0] = -1;
        value_[1] = -1;
        value_[2] = -1;
        value_[3] = -1;
    }

    /**
     * @brief 用 value1、value2、value3、value4 初始化 ComboFourDouble。
     * Initializes ComboFourDouble with value1, value2, value3, and value4.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboFourDouble(const double &value1, const double &value2, const double &value3, const double &value4)
    {
        value_[0] = value1;
        value_[1] = value2;
        value_[2] = value3;
        value_[3] = value4;
    }
};

struct ComboSixDouble
{
    double value_[6];
    /**
     * @brief 初始化 ComboSixDouble 的默认状态。
     * Initializes ComboSixDouble to its default state.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboSixDouble()
    {
        value_[0] = -1;
        value_[1] = -1;
        value_[2] = -1;
        value_[3] = -1;
        value_[4] = -1;
        value_[5] = -1;
    }

    /**
     * @brief 用 value1、value2、value3、value4、value5、value6 初始化 ComboSixDouble。
     * Initializes ComboSixDouble with value1 through value6.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComboSixDouble(const double &value1, const double &value2, const double &value3,
                   const double &value4, const double &value5, const double &value6)
    {
        value_[0] = value1;
        value_[1] = value2;
        value_[2] = value3;
        value_[3] = value4;
        value_[4] = value5;
        value_[5] = value6;
    }
};

// ---- 几何小结构体
// Lightweight Geometric Structs ----
// 用固定长度数组表达线段、三角形、四面体及其 ToPoint 版本。
// Fixed-size array representations for segments, triangles, tetrahedra, and their ComToPoint counterparts.

// 线段结构体。
// Line segment struct.
struct ComLine
{
    ComPoint point_[2];
};

// 三角形结构体。
// Triangle struct.
struct ComTriangle
{
    ComPoint point_[3];
};

struct ComTetrahedron
{
    ComPoint point_[4];
};

// 线段结构体。
// Line segment struct.
struct ComToLine
{
    ComToPoint point_[2];
};

// 三角形结构体。
// Triangle struct.
struct ComToTriangle
{
    ComToPoint point_[3];
};

struct ComToTetrahedron
{
    ComToPoint point_[4];
};

struct LoopCoedge
{
    int edgeIDFromEG_;
    // 方向标志：0 表示正向，1 表示反向。
    // Orientation flag: 0 for forward, 1 for reversed.
    int isReverse_;
    // COEDGE 正向上的起点和终点是否为奇点。
    // Whether the start and end vertices along the forward COEDGE direction are singularities.
    bool isSingularity_[2];

    /**
     * @brief 初始化 LoopCoedge 的默认状态。
     * Initializes LoopCoedge to its default state.
     * @author 大型电磁工业软件教育部重点实验室
     */
    LoopCoedge()
        : edgeIDFromEG_(-1),
          isReverse_(-1),
          isSingularity_{false, false}
    {
    }

    /**
     * @brief 用 edgeIDFromEG、isReverse、isSingularity1、isSingularity2 初始化 LoopCoedge。
     * Initializes LoopCoedge with edgeIDFromEG, isReverse, isSingularity1, and isSingularity2.
     * @author 大型电磁工业软件教育部重点实验室
     */
    LoopCoedge(const int &edgeIDFromEG, const int &isReverse, const bool &isSingularity1, const bool &isSingularity2)
        : edgeIDFromEG_(edgeIDFromEG),
          isReverse_(isReverse),
          isSingularity_{isSingularity1, isSingularity2}
    {
    }
};

// =============================== 网格属性元数据 ===============================
// =============================== Mesh Attribute Metadata ===============================
// 网格元素尺寸、属性默认值、属性名称和 schema 集中维护，供 IO 和属性容器复用。
// Centralizes mesh element sizes, attribute defaults, names, and schema for reuse by I/O and attribute containers.

// 可作为网格容器维度索引的非负实体类型数量（Vertex 到 Region）。
// Number of non-negative entity class types usable as container dimension indices (Vertex through Region).
inline constexpr int MeshEntityDimensionCount = static_cast<int>(EMEntityClassType::Region) + 1;

// 网格元素数据大小。
// Per-element data size for each mesh entity type.
inline const std::unordered_map<EMEntityClassType, int> MeshElementSize = {
    // 一个顶点包含 3 个 double 坐标。
    // One vertex: 3 double coordinates.
    {EMEntityClassType::Vertex, 3},
    // 一条边包含 2 个顶点 ID。
    // One edge: 2 vertex IDs.
    {EMEntityClassType::Edge, 2},
    // 一个面包含 3 个顶点 ID（假设为三角形面）。
    // One face: 3 vertex IDs (assuming triangular faces).
    {EMEntityClassType::Face, 3},
    // 一个体包含 4 个顶点 ID（假设为四面体单元）。
    // One region: 4 vertex IDs (assuming tetrahedral elements).
    {EMEntityClassType::Region, 4}
};

// 统一属性条目：名称、数据类型、维度与作用域（网格元素类型）。
// Unified attribute entry: name, data type, dimension, and scope (mesh entity class).
using MeshAttrEntry = std::tuple<std::string, MeshAttrDataType, MeshAttrDim, EMEntityClassType>;
using MeshAttrList = std::vector<MeshAttrEntry>;

struct MeshAttrSchemaEntry
{
    // 属性名，作为 VTK 与属性 map 的统一标识。
    // Attribute name serving as the unified key for VTK and attribute maps.
    std::string name_;
    // 属性数据类型。
    // Attribute data type.
    MeshAttrDataType dataType_;
    // 属性维度：标量或向量。
    // Attribute dimension: scalar or vector.
    MeshAttrDim dim_;
    // 属性所属的网格实体类型。
    // Mesh entity class to which the attribute belongs.
    EMEntityClassType meshEleTy_;
    // 是否由固定成员变量承载，而非长期保留在属性 map 中。
    // Whether backed by a dedicated struct member rather than stored persistently in the attribute map.
    bool memberBacked_ = false;
    // 单个实体对应的分量数。
    // Number of components per entity.
    std::size_t componentCount_ = 1;
};

using MeshAttrSchemaList = std::vector<MeshAttrSchemaEntry>;

inline const std::unordered_map<MeshAttrDataType, std::any> MeshAttrDataDefault = {
    {MeshAttrDataType::Int, 0},
    // {MeshAttrDataType::UChar, 0}, // 预留注释（未启用）：无符号字符型属性默认值。
    // Reserved (disabled): default value for unsigned char attribute.
    {MeshAttrDataType::Dbl, 0.},
};

inline const std::string VertexAttrNames[] = {
    // 【标量】double：顶点密度信息（原始尺寸）。
    // [Scalar] double: vertex sizing/density value (raw size).
    "vertSize",
    // 【标量】int：顶点类型属性（-3：体网格残留分裂辅助点；0：模型点；1：模型边；2：模型面；3：模型体）。
    // [Scalar] int: vertex classification (-3: residual volume-split auxiliary vertex, 0: model vertex, 1: model edge, 2: model face, 3: model region).
    "vertType",
    // 【标量】double：顶点在对应模型边上的参数坐标。
    // [Scalar] double: parametric coordinate of the vertex on its associated model edge.
    "tParam",
    // 【标量】int：当前三角化中包含该顶点的任意单元编号。
    // [Scalar] int: ID of an arbitrary element in the current triangulation containing this vertex.
    "regionID",
    // 【向量】double：顶点法向量。
    // [Vector] double: vertex normal vector.
    "normal",
    // 【标量】double：各向异性比率 (h_long / h_short)，各向同性区域约为 1.0，各向异性区域大于 1.0。
    // [Scalar] double: anisotropy ratio (h_long / h_short), approx. 1.0 in isotropic regions and > 1.0 in anisotropic regions.
    "vertAnisoRatio",
    // 【标量】double：各向异性最小方向尺寸 min(h1, h2)。
    // [Scalar] double: minimum directional anisotropic size min(h1, h2).
    "vertAnisoMinSize",
    // 【标量】double：顶点到 CAD 表面的最近距离。
    // [Scalar] double: closest distance from the vertex to the CAD surface.
    "vertHaus",
    // 【标量】double：顶点最近距离归一化值（/ D_bbox）。
    // [Scalar] double: normalized closest vertex distance (/ D_bbox).
    "vertHausBbox",
    // 【标量】int：顶点几何实体 ID。
    // [Scalar] int: owning geometric entity ID of the vertex.
    "vertEntityID"
};

inline const std::string EdgeAttrNames[] = {
    // 【标量】int：边几何实体 ID。
    // [Scalar] int: owning geometric entity ID of the edge.
    "edgeEntityID"
};

inline const std::string FaceAttrNames[] = {
    // 【标量】double：三角形网格质量。
    // [Scalar] double: triangle mesh quality.
    "triQuality",
    // 【向量】double：三角形网格法向量。
    // [Vector] double: triangle mesh face normal vector.
    "normal",
    // 【标量】double：面邻近度（由面顶点邻近度聚合）。
    // [Scalar] double: face proximity distance aggregated from its vertices.
    "faceHaus",
    // 【标量】double：面邻近度归一化值（/ D_bbox）。
    // [Scalar] double: normalized face proximity distance (/ D_bbox).
    "faceHausBbox",
    // 【向量】int：面相邻体 ID。
    // [Vector] int: IDs of regions adjacent to the face.
    "faceRegionID",
    // 【向量】int：面的边 ID。
    // [Vector] int: IDs of edges belonging to the face.
    "faceEdgeID",
    // 【向量】int：面相邻面 ID。
    // [Vector] int: IDs of neighboring faces.
    "neigFaceID",
    // 【标量】int：面几何实体 ID。
    // [Scalar] int: owning geometric entity ID of the face.
    "faceEntityID",
    // 【标量】int：面类型，-1 表示未知或旧输入，其余值见 TianShuMeshEGFaceType。
    // [Scalar] int: face type (-1 for unknown or legacy input; other values see TianShuMeshEGFaceType).
    "faceType"
};

inline const std::string RegionAttrNames[] = {
    // 【标量】double：四面体网格质量。
    // [Scalar] double: tetrahedron mesh quality.
    "tetQuality",
    // 【标量】int：与超结构（超三角形/超四面体）顶点关联的单元标记。
    // [Scalar] int: flag indicating an element incident to super-simplex vertices.
    "overFlag",
    // 【向量】int：体网格单元的相邻体单元 ID。
    // [Vector] int: IDs of neighboring volume elements.
    "neigRegionID",
    // 【向量】int：体网格单元的面 ID。
    // [Vector] int: IDs of faces belonging to the volume element.
    "regionFaceID",
    // 【向量】int：体网格单元的边 ID。
    // [Vector] int: IDs of edges belonging to the volume element.
    "regionEdgeID",
    // 【标量】int：体几何实体 ID。
    // [Scalar] int: owning geometric entity ID of the region.
    "regionEntityID",
};

inline const MeshAttrSchemaList MeshAttrSchema = {
    {VertexAttrNames[0], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, true, 1},
    {VertexAttrNames[1], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, true, 1},
    {VertexAttrNames[2], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, false, 1},
    {VertexAttrNames[3], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, true, 1},
    {VertexAttrNames[4], MeshAttrDataType::Dbl, MeshAttrDim::VECTOR, EMEntityClassType::Vertex, false, 3},
    {VertexAttrNames[5], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, true, 1},
    {VertexAttrNames[6], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, true, 1},
    {VertexAttrNames[7], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, false, 1},
    {VertexAttrNames[8], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, false, 1},
    {VertexAttrNames[9], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Vertex, true, 1},

    {EdgeAttrNames[0], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Edge, true, 1},

    {FaceAttrNames[0], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Face, true, 1},
    {FaceAttrNames[1], MeshAttrDataType::Dbl, MeshAttrDim::VECTOR, EMEntityClassType::Face, false, 3},
    {FaceAttrNames[2], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Face, false, 1},
    {FaceAttrNames[3], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Face, false, 1},
    {FaceAttrNames[4], MeshAttrDataType::Int, MeshAttrDim::VECTOR, EMEntityClassType::Face, true, 2},
    {FaceAttrNames[5], MeshAttrDataType::Int, MeshAttrDim::VECTOR, EMEntityClassType::Face, true, 3},
    {FaceAttrNames[6], MeshAttrDataType::Int, MeshAttrDim::VECTOR, EMEntityClassType::Face, true, 3},
    {FaceAttrNames[7], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Face, true, 1},
    {FaceAttrNames[8], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Face, true, 1},

    {RegionAttrNames[0], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Region, true, 1},
    {RegionAttrNames[1], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Region, false, 1},
    {RegionAttrNames[2], MeshAttrDataType::Int, MeshAttrDim::VECTOR, EMEntityClassType::Region, true, 4},
    {RegionAttrNames[3], MeshAttrDataType::Int, MeshAttrDim::VECTOR, EMEntityClassType::Region, true, 4},
    {RegionAttrNames[4], MeshAttrDataType::Int, MeshAttrDim::VECTOR, EMEntityClassType::Region, true, 6},
    {RegionAttrNames[5], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Region, true, 1},
};

// =============================== 配置文件选项 ===============================
// =============================== Configuration File Options ===============================
// 配置文件按 InFileOptions、ModelRepairOptions、MeshGenerationOptions、MeshOptiOptions、MeshIOOptions、LogFileOptions 六个大类组织。
// Configuration options are organized into six top-level categories: InFileOptions, ModelRepairOptions, MeshGenerationOptions, MeshOptiOptions, MeshIOOptions, and LogFileOptions.

// 说明：含内部选项成员的大类总选项放在对应子选项之后，以满足 C++ 按值成员需要完整类型的要求。
// Note: Top-level option structs containing sub-option members by value are defined after their sub-option structs to satisfy C++ complete-type requirements.

// ---- 输入文件选项
// Input File Options (InFileOptions) ----
// 输入文件配置大类，无内部子选项。
// Top-level input-file configuration category with no nested sub-options.

// 输入文件选项。
// Input file options.
struct InFileOptions
{
    // 输入文件格式。
    // Input file format.
    InFileFormat fileFormat_;
    // 输入文件路径。
    // Input file path.
    std::string filePath_;
    // 输入文件名（不含路径和扩展名）。
    // Input file base name (without directory or extension).
    std::string fileName_;
    // 输入文件扩展名（不含点）。
    // Input file extension (without leading dot).
    std::string fileExt_;
};

// ---- 模型修复选项
// Model Repair Options (ModelRepairOptions) ----

/**
 * @brief 保存连接性修复开关。
 * Store the connectivity repair switch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRConnectivityRepairPolicy {
    bool enableConnectivity = true;
};

/**
 * @brief 保存相交修复开关、T/X 接触工作容差和自交区域裁除面积上限，分别采用模型长度和面积单位。
 * Store intersection repair switches, T/X contact working tolerance, and maximum removed self-intersection area in model length and area units.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRIntersectionPolicy {
    bool enableTIntersection = true;
    bool enableXIntersection = true;
    bool enableSelfIntersection = true;
    std::optional<double> attemptedTolerance, maximumRemovedArea;
};

/**
 * @brief 保存重叠修复开关。
 * Store the overlap repair switch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMROverlapRepairPolicy {
    bool enableOverlap = true;
};

/**
 * @brief 保存拓扑清理和拓扑重建开关。
 * Store topology cleanup and topology rebuild switches.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRTopologyRepairPolicy {
    bool enableTopologyCleanup = true;
    bool enableTopologyRebuild = true;
};

/**
 * @brief 配置几何重建、曲线/曲面简化开关及模型长度误差；未指定误差时沿用对应阶段默认值。
 * Configure geometry rebuild, curve/surface simplification switches, and simplification tolerance in model length units; unspecified tolerance uses the stage default.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSimplificationRepairPolicy {
    bool enableGeometryRebuild = true;
    bool enableCurveSimplification = false;
    bool enableSurfaceSimplification = false;
    std::optional<double> tolerance;
};

/**
 * @brief 保存参数曲线修复开关及模型长度拟合误差。
 * Store the parametric curve repair switch and requested fitting tolerance in model length units.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRParameterRepairPolicy {
    bool enableParameterRepair = true;
    std::optional<double> requestedTolerance;
};

/**
 * @brief 保存自动识别受损过渡特征的开关及模型长度重建精度。
 * Store the switch for automatic damaged transition feature rebuild and rebuild tolerance in model length units.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRFeatureRepairPolicy {
    bool enableFeatureRebuild = true;
    std::optional<double> rebuildTolerance;
};

/**
 * @brief 保存容差化修复开关。
 * Store the tolerization repair switch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRTolerizationRepairPolicy {
    bool enableTolerization = true;
};

/**
 * @brief 保存分栏修复开关及可选业务参数；供 -1 自定义流程及显式功能接口消费，不覆盖非 -1 预设。
 * Store sectioned repair switches and optional parameters consumed by custom (-1) workflows and explicit APIs without overriding non--1 presets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRRepairPolicy {
    EMRConnectivityRepairPolicy connectivity;
    EMRIntersectionPolicy intersection;
    EMROverlapRepairPolicy overlap;
    EMRTopologyRepairPolicy topology;
    EMRSimplificationRepairPolicy geometrySimplify;
    EMRParameterRepairPolicy parameterRepair;
    EMRFeatureRepairPolicy featureRebuild;
    EMRTolerizationRepairPolicy tolerization;
};

namespace EMRPublic {
enum class EMRFunction {
    EMRBoundaryStitch, EMRConnectivity,
    EMRTopologyCleanup, EMRTopologyRebuild,
    EMRFeatureRebuild,
    EMRTIntersection, EMRXIntersection, EMRSelfIntersection, EMROverlap,
    EMRGeometryRebuild, EMRGeometrySimplify, EMRParameterRepair,
    EMRTolerization
};
struct EMRBudgets {
    // 模型长度单位；负值表示未指定。
    // In model length units; negative values mean unspecified.
    double detection=-1, target=-1, movement=-1, entityTolerance=-1;
    // 源参数单位；负值表示未指定。
    // In source parameter units; negative values mean unspecified.
    double parameter=-1;
    // 请求总尝试数上限；显式置零语义保留。
    // Requested total attempt budget; explicit zero is preserved.
    std::optional<std::size_t> maximumAttempts;
    // 请求总秒数上限；在现有可中断检查点评估。
    // Requested total time budget in seconds; checked at existing interruption points.
    std::optional<double> maximumSeconds;
};




// EMR 细分操作使用当前统一配置；数值沿用模型长度或各操作注明的源参数单位。
// Detailed EMR operations share this unified configuration; numeric values use model length or the source parameter units noted per operation.
/**
 * @brief 选择圆弧转样条的非有理三次或有理二次表示。
 * Selects non-rational cubic or rational quadratic representation when converting arcs to splines.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRArcNurbsMappingChoice
{
    EMRCubicNonrational,
    EMRQuadraticRational
};
/**
 * @brief 选择体间去重、重叠分区及布尔处理。
 * Selects inter-body deduplication, overlap partitioning, or Boolean operations.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRBodyRelationActionChoice
{
    EMRDuplicateRoots,
    EMRPartitionOverlap,
    EMRSelectedUnion,
    EMRSelectedDifference,
    EMRSelectedIntersection
};
/**
 * @brief 选择体方向、重建、空腔重分类或壳分离。
 * Selects body orientation, rebuilding, void reclassification, or shell component separation.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRBodyTopologyActionChoice
{
    EMROrientExisting,
    EMRRebuildSelected,
    EMRReclassifyVoids,
    EMRSeparateShellComponents
};
/**
 * @brief 选择原生缝合、单轮连接、指定连接方法或原有自动调用。
 * Selects native stitching, a single connectivity round, a registered connectivity plan, or the legacy automatic stitching caller.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRBoundaryStitchActionChoice
{
    EMROriginalNativeStitch,
    EMRConnectivityRound,
    EMRRegisteredConnectivityPlan,
    EMRCrossShellVertexCheck,
    EMRAutomaticStitchingCaller
};
/**
 * @brief 选择 T 接点或全部边相交候选。
 * Selects T-junction or all-edge-intersection contact candidates.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRContactCandidateBranchChoice
{
    EMRTJunctions,
    EMRAllEdgeIntersections
};
/**
 * @brief 选择曲线次数调整的多项式、五次或有理方法。
 * Selects polynomial, quintic, or general rational methods for curve degree adjustment.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRCurveDegreeMethodChoice
{
    EMRExistingPolynomial,
    EMRExistingQuintic,
    EMRGeneralRationalDesign
};
/**
 * @brief 选择直线、圆弧或全部允许的简化表示。
 * Selects straight-only, straight-and-arc, or all allowed curve simplification forms.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRCurveSimplificationFormChoice
{
    EMRStraightOnly,
    EMRStraightAndArc,
    EMRAllForms
};
/**
 * @brief 选择闭边拆分、解除合并、退化段或短边处理。
 * Selects closed-line splitting, uncombining, degenerate-span, or short-edge integrity actions.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMREdgeIntegrityActionChoice
{
    EMRClosedLineSplit,
    EMRUncombine,
    EMRDegenerateSpan,
    EMRShortEdge
};
/**
 * @brief 选择已有支撑面的单一、首个或最佳选择。
 * Selects single, first, or best selection strategy for existing support surfaces.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRExistingSupportMethodChoice
{
    EMRSingle,
    EMRFirst,
    EMRBest
};
/**
 * @brief 选择面解除嵌入、使用已有支撑或构造新支撑。
 * Selects face unembedding, using an existing support, or constructing a new support.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRFaceEmbeddingModeChoice
{
    EMRUnembed,
    EMRExistingSupport,
    EMRNewSupport
};
/**
 * @brief 选择面翻转、闭面反向或有向环一致化。
 * Selects flipping selected faces, reversing closed faces, or orienting directed use cycles consistently.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRFaceOrientationMethodChoice
{
    EMRFlipSelectedFaces,
    EMRReverseClosedFaces,
    EMRConsistentUseCycles
};
/**
 * @brief 选择面重叠、嵌入或接触关系。
 * Selects face overlap, embedding, or touching relation kind.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRFaceOverlapKindChoice
{
    EMROverlap,
    EMREmbed,
    EMRTouch
};
/**
 * @brief 选择支撑面候选范围。
 * Selects the candidate scope for support surfaces.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRFaceSupportScopeChoice
{
    EMRAll,
    EMRUnused,
    EMRWorkSet,
    EMRExplicit
};
/**
 * @brief 选择面环、分区、方向和支撑拓扑处理。
 * Selects face loop, multi-region, orientation, and support topology actions.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRFaceTopologyActionChoice
{
    EMRInconsistentLoops,
    EMRMultiRegion,
    EMRUncombine,
    EMROrient,
    EMRDetachSupport,
    EMRAttachSupport,
    EMRSelectedRegions,
    EMROverlapRegions
};
/**
 * @brief 选择重混合、所选特征、尖角或注册分支处理。
 * Selects reblending, selected feature rebuilding, sharp corner handling, or a registered branch plan.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRFeatureRebuildActionChoice
{
    EMRNativeReblendAtGeometrySlot,
    EMRRebuildSelectedFeatures,
    EMRPlanSharpCorner,
    EMRBuildSharpCorner,
    EMRRegisteredBranchPlan,
    EMRSelectedCornerTopology
};
/**
 * @brief 选择特征重建细分算法。
 * Selects a detailed feature-rebuild repair branch algorithm.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRFeatureRebuildRepairBranchChoice
{
    EMRUnselected,
    EMRCombinedFaceRemoval,
    EMRHighAspectRatioFaceSplitting,
    EMRNarrowFaceCollapse,
    EMRNarrowFaceRegionSplitting,
    EMRPointyFaceInspection,
    EMRSliverFaceJoining,
    EMRSharpCornerAngleRepair,
    EMRFaceDeformationInteraction
};
/**
 * @brief 选择重叠区域的分割、分离或布尔处置。
 * Selects partitioning, keeping separate, or Boolean disposition for overlapping regions.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeneralOverlapDispositionChoice
{
    EMRPartition,
    EMRKeepSeparate,
    EMRUnion,
    EMRSubtract,
    EMRIntersect
};
/**
 * @brief 选择几何一阶连续性处理方式。
 * Selects the handling mode for geometric C1 continuity.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometryC1ModeChoice
{
    EMRAbsolute,
    EMRRelative
};
/**
 * @brief 选择几何重建主入口。
 * Selects the main entry action for geometry rebuilding.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometryRebuildActionChoice
{
    EMRNativeGeometryRecipe,
    EMRSurfaceClamp,
    EMRSurfaceFlare,

    EMRSelectedCurveG2,
    EMRGeneralSurfaceG2,
    EMRPatchRegularization,
    EMRFitAndInstallSupport,
    EMRRegisteredBranchPlan,
    EMROwnAnalyticFlow,
    EMROwnIsoFlow,
    EMROwnNetFlow,

    EMRAttachGeometryCarriers
};
/**
 * @brief 选择几何重建细分算法。
 * Selects a detailed geometry-rebuild repair branch algorithm.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometryRebuildRepairBranchChoice
{
    EMRUnselected,
    EMRCurveTangentDegeneracyInspection,
    EMRCurveSegmentGapInspection,
    EMRCurveSegmentSmoothnessRepair,
    EMRCurveSegmentTangencyRepair,
    EMRSurfaceEndClamping,
    EMRClosedSurfaceSplitting,
    EMRUnusedSurfaceDeletion,
    EMRSmallSurfaceRadiusInspection,
    EMRDegenerateSurfaceBoundaryRepair,
    EMRDegenerateSurfaceCornerInspection,
    EMRDuplicateSurfaceRepair,
    EMRSurfaceOverlapInspection,
    EMRFragmentedSurfaceInspection,
    EMRFoldedSurfaceInspection,
    EMRSurfaceDegreeReduction,
    EMRSurfaceKnotHyperMultiplicityInspection,
    EMRIndistinctSurfaceKnotInspection,
    EMRInvalidSurfaceDefinitionInspection,
    EMRSurfaceSelfIntersectionInspection,
    EMRSurfaceKnotReduction,
    EMRSurfaceDegreeElevation,
    EMRSurfacePatchGapInspection,
    EMRNarrowSurfacePatchInspection,
    EMRSurfacePatchSmoothnessRepair,
    EMRSurfacePatchTangencyRepair,
    EMRSurfaceParameterizationRepair,
    EMRSurfaceRationalityRemoval,
    EMRRelativelyNarrowSurfacePatchInspection,
    EMRSharedSurfaceRepair,
    EMRSurfaceSimplification,
    EMRSurfaceSmoothing,
    EMRUnsupportedSurfaceInspection,
    EMRNonstandardSurfaceInspection,
    EMRTinySurfacePatchInspection,
    EMRTwistedSurfaceRepair,
    EMRUnusedSurfacePatchTrimming,
    EMRUntrimmedSurfaceHandling,
    EMRCurveRefitting,
    EMRFaceSupportNurbsConversion,
    EMRClosedFaceInspection,
    EMRFaceBoundarySupportGapRepair,
    EMRMissingFaceSupportEmbedding,
    EMRFaceNormalReversal,
    EMRSurfaceTriangulationFailureInspection,
    EMRSloppyFaceHealing,
    EMRIntersectingPCurveLoopInspection,
    EMRNonfiniteFaceAreaRepair,
    EMRFaceSurfaceRefitting,
    EMRSeamlessFaceSplitting,
    EMROversizeFaceSupportTrimming,
    EMRSloppySurfaceSingularityRepair,
    EMRFaceVertexSupportGapRepair,
    EMRUndersizeFaceSupportExtension,
    EMRGrosslyUndersizeOrSloppyFaceSupportExtension,
    EMRFacePlaneConditionInspection,
    EMRSurfaceCreationOrEditing,
    EMRSurfaceDeletion,
    EMRSeamlessFaceSplitTransformation,
    EMRFaceSurfaceRefittingCommand,
    EMRSurfaceSimplificationCommand,
    EMRSurfaceSmoothingCommand,
    EMRFaceSupportNurbsConversionCommand,
    EMRFaceNormalReversalCommand,
    EMRFaceSupportExtensionCommand,
    EMRGrossVertexSloppinessHealing,
    EMRVertexCurveGapHealing,
    EMRLoopVertexCurveGapHealing
};
/**
 * @brief 选择所选几何对象的局部操作。
 * Selects the local operation (find or fix) for selected geometric objects.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometrySelectedOperationChoice
{
    EMRFind,
    EMRFix
};
/**
 * @brief 选择原生简化、次数调整或注册简化入口。
 * Selects native simplification, curve degree adjustment, or a registered simplification branch entry.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometrySimplifyActionChoice
{
    EMRNativeSimplify,
    EMRCurveDegree,
    EMRRegisteredBranchPlan,
    EMRCurveRepresentation,

    EMRInitialSimplification,
    EMRPostprocessSimplification
};
/**
 * @brief 选择几何简化细分算法。
 * Selects a detailed geometry-simplification repair branch algorithm.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometrySimplifyRepairBranchChoice
{
    EMRUnselected,
    EMRCurveEndClamping,
    EMRSmallCurveRadiusInspection,
    EMROverlappingCurveRepair,
    EMRFacetedCurveRepair,
    EMRFragmentedCurveInspection,
    EMRFoldedCurveInspection,
    EMRCurveDegreeReduction,
    EMRCurveKnotHyperMultiplicityInspection,
    EMRIndistinctCurveKnotInspection,
    EMRInvalidCurveDefinitionInspection,
    EMRSelfIntersectingCurveSplitting,
    EMRCurveKnotReduction,
    EMRCurveDegreeElevation,
    EMRCurveParameterizationRepair,
    EMRCurveRationalityRemoval,
    EMRCurveSimplification,
    EMRTinyCurveSegmentInspection,
    EMROversizeCurveTrimming,
    EMRCurveSimplificationCommand,
    EMRNonNurbsLineConversion,
    EMRSplineLineInspection
};
/**
 * @brief 选择连续性处理的曲面比较方法。
 * Selects the surface comparison method for continuity processing.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometrySurfaceComparisonChoice
{
    EMRRatio,
    EMRRadiiDifference
};
/**
 * @brief 选择曲面转换的参数映射。
 * Selects the parameter mapping for surface conversion.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRGeometrySurfaceConversionMappingChoice
{
    EMRRationalQuartic = 3
};
/**
 * @brief 选择窄面检查的数值、中轴图、宽度或区域结果层次。
 * Selects the result detail level (numeric, medial graph, medial width, or narrow regions) for narrow-face inspection.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRInspectionNarrowDetailChoice
{
    EMRNumeric,
    EMRMedialGraph,
    EMRMedialWidth,
    EMRNarrowRegions
};
/**
 * @brief 选择相交操作中各几何对象的角色。
 * Selects the operand role of each geometric entity in an intersection operation.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRIntersectionOperandRoleChoice
{
    EMRUnspecified,
    EMRDonorEndpoint,
    EMRHostCurve,
    EMRFirstCurve,
    EMRSecondCurve,
    EMRSelfCurve,
    EMRDirectedUse,
    EMRSupport,
    EMRFace,
    EMRShell,
    EMRBody,
    EMRFirstOverlapOperand,
    EMRSecondOverlapOperand
};
/**
 * @brief 选择相交检测、接触修复、重叠或自相交处理。
 * Selects intersection querying, contact repair, overlap repair, or self-intersection handling.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRIntersectionRepairOperationChoice
{
    EMRQueryContact,
    EMRExactT,
    EMRExactX,
    EMRQueryCurveOverlap,
    EMRInstallSelectedCurveOverlap,
    EMRNearTHost,
    EMRNearTDonorStar,
    EMRNearTTolerant,
    EMRQueryCurveSelf,
    EMRSplitCurveSelf,
    EMRConnectCurveSelf,
    EMRQueryUVSelf,
    EMRRepairUVRegions,

    EMRQuerySurfaceSelf,
    EMRRepairSurfaceRegions,
    EMRQueryBodySelf,
    EMRRepairBodyRegions,

    EMRQuerySurfaceOverlap,
    EMRRepairSelectedSurfaceOverlap,
    EMRQueryFaceOverlap,
    EMRRepairSelectedFaceOverlap,
    EMRQueryBodyOverlap,
    EMRRepairSelectedBodyOverlap
};
/**
 * @brief 选择线几何转换目标类型。
 * Selects the target curve type for line geometry conversion.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRLineConversionTypeChoice
{
    EMRAll,
    EMRStraight,
    EMRArc,
    EMRSpline
};
/**
 * @brief 选择模型结构、误差、连续性和质量检查项目。
 * Selects model structure, tolerance/error, continuity, and quality inspection checks.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRModelInspectionCheckChoice
{
    EMRKernelStructure,
    EMREndpoint,
    EMRSupport,
    EMRPCurve,
    EMREntityTolerance,
    EMRArea,
    EMRVolume,
    EMRClosure,
    EMRMovement,
    EMRParameterDrift,
    EMRCurveSelfIntersection,
    EMRUVSelfIntersection,
    EMRSurfaceSelfIntersection,
    EMRBodySelfIntersection,
    EMRG2Census,
    EMRG2Point,
    EMRNarrowness,
    EMRProxyPairs,
    EMRSupportPatches,
    EMRFaceFacetFailures,
    EMRLoopSmoothness,
    EMRLoopTangency,
    EMRSmallFaceArea,
    EMRShellSurfaceGaps,
    EMRShellSmoothness,
    EMRShellTangency,
    EMRShellSharpAngles,
    EMRSmallBodyVolume,
    EMRRectangleMedial,
    EMRRectangleContactWidth,

    EMRLoopSharpAngles
};
/**
 * @brief 选择模型准备操作。
 * Selects the model preparation action.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRModelPreparationActionChoice
{
    EMRPrepareCarriers,
    EMRDetachCarriers,
    EMRPrepareRepairScope,
    EMRPrepareRegisteredScope,

    EMRNullPCurveCleanup,
    EMRCheckAndUntolerizeBody,
    EMRCheckBody
};
/**
 * @brief 选择窄特征处理动作。
 * Selects the repair action for narrow features.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRNarrowFeatureActionChoice
{
    EMRSplit,
    EMRPinch
};
/**
 * @brief 选择待处理窄特征区域类型。
 * Selects the narrow-feature region kind to process.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRNarrowFeatureRegionKindChoice
{
    EMRNecks,
    EMRTapers,
    EMRBoth
};
/**
 * @brief 选择原有支撑面的使用策略。
 * Selects the retention/deletion policy for original support surfaces.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMROriginalSupportPolicyChoice
{
    EMRRetain,
    EMRDeleteAfterSuccessfulUnembed,
    EMRDeleteAfterAcceptedReplacement
};
/**
 * @brief 选择参数曲线合并后的表示。
 * Selects the endpoint representation after merging parameter curves (pcurves).
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPCurveMergeOutputFormChoice
{
    EMROpenEnds,
    EMRClosedEnds,
    EMRPeriodicEnds
};
/**
 * @brief 选择参数曲线合并中的端部处置。
 * Selects the endpoint treatment during parameter-curve merging.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPCurveMergeTreatmentChoice
{
    EMRKeepCurve,
    EMRSnapCurve,
    EMRJoinCurve
};
/**
 * @brief 选择参数曲线合并或裁剪操作。
 * Selects trimming or merging for parameter curves.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPCurveMergeTrimOperationChoice
{
    EMRTrimUse,
    EMRMergeAdjacent
};
/**
 * @brief 选择参数曲线修复入口。
 * Selects the entry action for parameter-curve (pcurve) repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPCurveRepairActionChoice
{
    EMRInspectUses,
    EMRSimplifyUses,
    EMRFixupUses,
    EMRRebuildUses,

    EMRNativeAddC2,
    EMRTransferRepresentation,
    EMRMergeTrim,
    EMRRegisteredBranchPlan
};
/**
 * @brief 选择参数曲线修复细分算法。
 * Selects a detailed parameter-curve repair branch algorithm.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPCurveRepairBranchChoice
{
    EMRUnselected,
    EMRFaceReembedding,
    EMRFaceUnembedding,
    EMRFaceReembeddingCommand
};
/**
 * @brief 选择参数窗口的坐标框架。
 * Selects the coordinate frame of a parameter window.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRParameterFrameChoice
{
    EMRUnspecified,
    EMRUnderlyingEquation,
    EMRDirectedEdge,
    EMRDirectedUse,
    EMRSurfaceUV
};
/**
 * @brief 选择曲线或曲面参数空间。
 * Selects the curve or surface parameter space.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRParameterSpaceChoice
{
    EMRCurve,
    EMRSurfaceU,
    EMRSurfaceV
};
/**
 * @brief 选择曲面片曲率半径比的计算方式。
 * Selects how the surface-patch curvature-radius ratio is computed.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPatchRatioPolicyChoice
{
    EMRMinimumOverMaximum,
    EMRMinimumOverSum
};
/**
 * @brief 选择中轴宽度的测量量。
 * Selects the measurement quantity for planar medial width.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPlanarMedialWidthQuantityChoice
{
    EMRMaximalInscribedDiskDiameter,
    EMRMaximumContactChord
};
/**
 * @brief 选择模型准备作用域的来源。
 * Selects the source of the model-preparation scope.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRPreparationSelectionChoice
{
    EMRCurrentBody,
    EMRInputSelection
};
/**
 * @brief 选择面间距离比较度量。
 * Selects the distance metric for face-to-face proximity comparison.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRProxyMetricChoice
{
    EMREuclidean,
    EMRLInfinity
};
/**
 * @brief 选择区域填充规则。
 * Selects the region fill rule.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRRegionFillRuleChoice
{
    EMRSourceBoundary,
    EMRExplicitSelectedRegions,
    EMREvenOdd,
    EMRNonZeroWinding
};
/**
 * @brief 选择本轮连接细分方法。
 * Selects the detailed connectivity method for the current round.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRRegisteredConnectivityMethodChoice
{
    EMRMergePoints,
    EMRMergeEdges,
    EMRPoorConnectionRound,
    EMRTJunctions,
    EMRAllEdgeIntersections,
    EMROverusedIncidence
};
/**
 * @brief 选择所选曲线的处理方式。
 * Selects the processing mode (find or fix) for selected curves.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSelectedCurveModeChoice
{
    EMRFind,
    EMRFix
};
/**
 * @brief 选择共享拓扑处理动作。
 * Selects the action for shared-topology processing.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSharedTopologyActionChoice
{
    EMRSeparateSharedBodyFaces,
    EMRSeparateSharedFaceUses,
    EMRInstallSelectedSharedBoundaries
};
/**
 * @brief 选择尖角修复方法。
 * Selects the repair method for sharp angles.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSharpAngleFixActionChoice
{
    EMRMerge,
    EMRImprint,
    EMRPinch,
    EMRPinchPair
};
/**
 * @brief 选择壳拓扑重组操作。
 * Selects the shell-topology reorganization action.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRShellTopologyActionChoice
{
    EMRCloseBoundary,
    EMRSeparateNonmanifold,
    EMROrientSelectedFaces,
    EMRUnshareUses,
    EMRReassemble
};
/**
 * @brief 选择短边收缩方法。
 * Selects the collapse mode for short edges.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRShortEdgeCollapseModeChoice
{
    EMRAutoConnectivity,
    EMRLockedVertices,
    EMRAveragePosition
};
/**
 * @brief 选择小面或小体检查的候选范围。
 * Selects the candidate domain for small-face or small-body inspection.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSizeQueryDomainChoice
{
    EMRSelectedScope,
    EMRFilterKnownInvalidCandidates
};
/**
 * @brief 选择几何误差修复的锁定策略。
 * Selects the locking policy during geometric sloppiness healing.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSloppinessLockSettingChoice
{
    EMRNoLock,
    EMRLines,
    EMRSupports,
    EMRExplicitSet
};
/**
 * @brief 选择曲面参数域的边界侧。
 * Selects a boundary side of a surface parameter domain.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSurfaceBoundarySideChoice
{
    EMRUMinimum,
    EMRUMaximum,
    EMRVMinimum,
    EMRVMaximum
};
/**
 * @brief 选择曲面夹持的参数方向。
 * Selects the parameter axis for surface clamping.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSurfaceClampAxisChoice
{
    EMRBoth,
    EMRU,
    EMRV
};
/**
 * @brief 选择容差实体转换、检查或局部修复操作。
 * Selects tolerant-entity conversion, inspection, or local repair operations.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRTolerizationOperationChoice
{
    EMRInspect,
    EMRConvertToTolerant,
    EMRConvertToOrdinary,
    EMRRepairTolerant,
    EMRTightenPCurves,
    EMRNativeBodyTolerization,
    EMRAttachTighteningMarkers,
    EMRPostprocessGoodTolerantEdges
};
/**
 * @brief 选择拓扑清理操作。
 * Selects the topology-cleanup action.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRTopologyCleanupActionChoice
{
    EMRInitialNative,
    EMRFinalNative,
    EMRVertexShellNative,
    EMRMergePoints,
    EMRMergeEdges,
    EMRCollapsedFaces,
    EMRUnusedTopology,
    EMREdgeIntegrity,
    EMRLoopClosure,
    EMRBasicIntegrity,
    EMRZeroAreaFaces,
    EMRTrimFaceSupports,
    EMRSmoothSurfaceSupports,
    EMRSmoothEdgeCurves,
    EMRResetBoxesAndRanges,
    EMROrientAndCount,
    EMRCheckLumpContainment
};
/**
 * @brief 选择补面、重组或拓扑构造入口。
 * Selects the entry action for face building, reassembly, or topology construction.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRTopologyConstructionActionChoice
{
    EMRBuildFaces,
    EMRAttachSupport,
    EMRAssembleShell,
    EMRBuildMaterialRegions,
    EMRRepairFaceTopology,
    EMRRepairShellTopology,
    EMRRepairBodyTopology,
    EMRRepairBodyRelations,
    EMRRepairSharedTopology,
    EMRMergeDuplicateFaces
};
/**
 * @brief 选择未使用拓扑的清理范围。
 * Selects the cleanup scope for unused topology.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRUnusedTopologySelectionChoice
{
    EMRExplicitSelectedUnused,
    EMRNewlyLooseSinceBaseline
};
/**
 * @brief 选择顶点壳重分类方法。
 * Selects the method for vertex-shell reclassification.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRVertexShellMethodChoice
{
    EMROrientSolid,
    EMRCheckContainment
};
/**
 * @brief 选择空腔的保留与分类策略。
 * Selects the retention and classification policy for voids.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRVoidPolicyChoice
{
    EMRKeep,
    EMRDetachFromBody,
    EMRDeleteInnerFaces
};
/**
 * @brief 选择零面积面处理方法。
 * Selects the handling method for zero-area faces.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRZeroAreaFaceMethodChoice
{
    EMROriginalNativeCleanup,
    EMRSelectedAreaRepair
};
/**
 * @brief 按本次输入选区的下标组织操作对象；未指定下标时使用当前选区。
 * Organizes target objects by indices into the current input selection; uses the current selection when unspecified.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSelectionSet
{
    // 本次输入选区中的成员下标；未提供时沿用本次实际选区。
    // Member indices into the current input selection; uses the active selection when omitted.
    std::optional<std::vector<std::size_t>> selectionIndices;
};
/**
 * @brief 选择直接选区、查询所得对象或当前工作集作为修复范围。
 * Selects the direct selection, queried objects, or current workset as the repair scope.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRRegisteredRepairScopeConfiguration
{
    std::optional<EMRSelectionSet> selectedOrFiltered;
    std::optional<EMRSelectionSet> found;
    EMRSelectionSet currentWorkset;
};
/**
 * @brief 配置模型准备操作、作用域来源和线框连接。
 * Configures model preparation actions, scope selection, and wireframe stitching.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRModelPreparationConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRModelPreparationActionChoice action = EMRModelPreparationActionChoice::EMRPrepareCarriers;
    std::optional<EMRPreparationSelectionChoice> worksetSelection;
    std::optional<EMRRegisteredRepairScopeConfiguration> registeredScope;
    std::optional<bool> stitchWireframe;
};
/**
 * @brief 选择输入实体本身，或其范围内指定类型的拓扑实体。
 * Selects the input entity itself or a topological/geometric sub-entity of a specified kind within its scope.
 * @author 大型电磁工业软件教育部重点实验室
 */
enum class EMRSelectionEntityChoice
{
    EMRSelectedEntity,
    EMRFace,
    EMREdge,
    EMRVertex,
    EMRCoedge,
    EMRLoop,
    EMRShell,
    EMRLump,
    EMRCurve,
    EMRSurface
};
/**
 * @brief 按原输入选区及拓扑或底层几何序号引用一个实体，在请求绑定时确定实际对象。
 * References an entity by original input-selection index and topological or underlying-geometry index, resolved when the request is bound.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSelectionReference
{
    // 本次输入选区中的实体下标；不是内部句柄或实体编号。
    // Entity index in the current input selection; not an internal handle or entity ID.
    std::size_t selectionIndex = 0;
    // 默认引用该输入实体；指定类型时选择其范围内的对应拓扑。
    // References the input entity by default; selects a sub-entity of the specified kind within its scope when set.
    EMRSelectionEntityChoice entityKind = EMRSelectionEntityChoice::EMRSelectedEntity;
    // 指定类型拓扑或底层曲线、曲面的零基序号；绑定后沿实际对象变更传递，不重新解释序号。
    // Zero-based index of the specified topology or underlying curve/surface; tracks the bound object across modifications without re-indexing.
    std::size_t entityIndex = 0;
};
/**
 * @brief 指定待合并点、距离容差和优先保留点。
 * Specifies points to merge, distance tolerance, and optional preferred survivor point.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPointMergeConfiguration
{
    EMRSelectionSet points;
    // 本操作工作容差，采用模型长度；原数值语义由对应消费者保留。
    // Working tolerance in model length units; original numeric semantics are preserved by the consumer.
    double tolerance = 0;
    std::optional<EMRSelectionReference> preferredSurvivor;
};
/**
 * @brief 指定待合并边及允许的合并距离。
 * Specifies edges to merge and the allowed merge distance tolerance.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMREdgeMergeConfiguration
{
    EMRSelectionSet edges;
    // 本操作工作容差，采用模型长度；原数值语义由对应消费者保留。
    // Working tolerance in model length units; original numeric semantics are preserved by the consumer.
    double tolerance = 0;
};
/**
 * @brief 限定曲线或曲面的参数区间及端点包含关系。
 * Defines a curve or surface parameter interval and whether endpoints are inclusive.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRParameterInterval
{
    EMRParameterSpaceChoice space = EMRParameterSpaceChoice::EMRCurve;
    EMRParameterFrameChoice frame = EMRParameterFrameChoice::EMRUnspecified;
    // 源参数下界。
    // Lower bound in source parameter units.
    double lower = 0;
    // 源参数上界。
    // Upper bound in source parameter units.
    double upper = 0;
    bool lowerIncluded = true;
    bool upperIncluded = true;
};
/**
 * @brief 指定实体、有向边和支撑面，以及参与计算的参数窗口与方向。
 * Specifies an entity, optional directed use and support, parameter windows, and orientation flags.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSelectedGeometry
{
    // 本次选区内的几何或拓扑对象。
    // Geometric or topological object within the current selection.
    EMRSelectionReference entity;
    // 本次选区内的有向使用对象。
    // Directed use object (coedge/use) within the current selection.
    std::optional<EMRSelectionReference> use;
    // 本次操作使用的真实支撑对象或支撑请求。
    // Underlying support object or support request used by this operation.
    std::optional<EMRSelectionReference> support;
    std::optional<bool> useReversed;
    std::optional<bool> geometryReversed;
    // 实际曲线或曲面参数窗口。
    // Actual curve or surface parameter windows.
    std::vector<EMRParameterInterval> windows;
    std::optional<bool> edgeReversed;
};
/**
 * @brief 指定退化面及处理前的边界对象。
 * Specifies collapsed faces and their prior boundary geometry.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRCollapsedFaceConfiguration
{
    EMRSelectionSet faces;
    std::vector<EMRSelectedGeometry> previousBoundary;
};
/**
 * @brief 指定未使用拓扑的清理范围和初始游离对象。
 * Specifies the cleanup scope and initially loose objects for unused-topology removal.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRUnusedTopologyConfiguration
{
    EMRSelectionSet selected;
    EMRSelectionSet initialLoose;
    EMRUnusedTopologySelectionChoice selection = EMRUnusedTopologySelectionChoice::EMRNewlyLooseSinceBaseline;
};
/**
 * @brief 配置闭边拆分、解除合并、退化段或短边处理及锁定点。
 * Configures closed-line splitting, uncombining, degenerate-span or short-edge handling, and locked vertices.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMREdgeIntegrityConfiguration
{
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMREdgeIntegrityActionChoice action = EMREdgeIntegrityActionChoice::EMRClosedLineSplit;
    EMRSelectionSet edges;
    // 本操作工作容差，采用模型长度；原数值语义由对应消费者保留。
    // Working tolerance in model length units; original numeric semantics are preserved by the consumer.
    std::optional<double> tolerance;
    std::optional<EMRShortEdgeCollapseModeChoice> collapseMode;
    std::vector<EMRSelectionReference> lockedVertices;
};
/**
 * @brief 指定待闭合环、有向边界和端点匹配容差。
 * Specifies loops or faces to close, directed boundary geometry, and endpoint matching tolerance.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRLoopClosureConfiguration
{
    EMRSelectionSet loopsOrFaces;
    std::vector<EMRSelectedGeometry> directedBoundary;
    std::optional<double> endpointMatchingTolerance;
};
/**
 * @brief 配置基础完整性修复的作用域、闭合支撑和参数容差。
 * Configures scope, closed-support repair, and tolerances for basic integrity repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRBasicIntegrityConfiguration
{
    EMRSelectionSet scope;
    std::optional<bool> repairClosedSupports;
    std::optional<double> closedSupportTolerance;
    std::optional<double> unitTolerance;
    // 参数判据，采用源曲线或曲面的参数单位。
    // Parameter criterion in source curve or surface parameter units.
    std::optional<double> parameterTolerance;
};
/**
 * @brief 选择零面积面处理方法及面积、合并距离阈值。
 * Selects the zero-area-face repair method along with area and merge-distance thresholds.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRZeroAreaFaceConfiguration
{
    // 选择对应数值方法。
    // Selects the corresponding numerical method.
    EMRZeroAreaFaceMethodChoice method = EMRZeroAreaFaceMethodChoice::EMRSelectedAreaRepair;
    EMRSelectionSet faces;
    // 面积阈值，采用模型长度平方。
    // Area threshold in squared model length units.
    std::optional<double> minimumArea;
    std::optional<double> mergeTolerance;
    std::optional<double> originalNativeTolerance;
};
/**
 * @brief 选择顶点所属壳的重分类或分离方法。
 * Selects the reclassification or separation method for vertex shells.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRVertexShellConfiguration
{
    // 选择对应数值方法。
    // Selects the corresponding numerical method.
    std::optional<EMRVertexShellMethodChoice> method;
};
/**
 * @brief 配置支撑几何裁剪时保留的参数余量。
 * Configures the parameter padding retained when trimming support geometry.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSupportTrimConfiguration
{
    // 支撑裁剪时的参数域外扩量，采用源参数单位。
    // Parameter-domain padding applied when trimming support geometry, in source parameter units.
    double parameterPadding;
};
/**
 * @brief 配置支撑曲面的切向连续性容差和控制点偏差。
 * Configures tangent-continuity tolerance and control-point deviation for support-surface smoothing.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSupportSmoothingConfiguration
{
    double tangentTolerance;
    double controlPointDeviation;
};
/**
 * @brief 配置边曲线光顺的切向容差和允许偏差。
 * Configures tangent tolerance and allowed deviation for edge-curve smoothing.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMREdgeSmoothingConfiguration
{
    double tangentTolerance;
    double allowedDeviation;
};
/**
 * @brief 配置点边合并、退化拓扑处理、参数范围与壳体收尾操作。
 * Configures point/edge merging, degenerate-topology cleanup, parameter ranges, and shell finalization.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRTopologyCleanupConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRTopologyCleanupActionChoice action = EMRTopologyCleanupActionChoice::EMRInitialNative;
    std::optional<double> initialTolerance;
    std::optional<EMRPointMergeConfiguration> pointMerge;
    std::optional<EMREdgeMergeConfiguration> edgeMerge;
    std::optional<EMRCollapsedFaceConfiguration> collapsedFaces;
    std::optional<EMRUnusedTopologyConfiguration> unusedTopology;
    std::optional<EMREdgeIntegrityConfiguration> edgeIntegrity;
    std::optional<EMRLoopClosureConfiguration> loopClosure;
    std::optional<EMRBasicIntegrityConfiguration> basicIntegrity;
    std::optional<EMRZeroAreaFaceConfiguration> zeroAreaFaces;
    std::optional<EMRVertexShellConfiguration> vertexShell;
    std::optional<EMRSupportTrimConfiguration> supportTrim;
    std::optional<EMRSupportSmoothingConfiguration> supportSmoothing;
    std::optional<EMREdgeSmoothingConfiguration> edgeSmoothing;
    bool preserveWireframe = false;
};
/**
 * @brief 选择曲线转换类型及圆弧到样条的表示方法。
 * Selects the curve conversion type and arc-to-spline mapping method.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRLineNurbsConversionConfiguration
{
    std::optional<EMRLineConversionTypeChoice> type;
    std::optional<EMRArcNurbsMappingChoice> mapping;
};
/**
 * @brief 配置具体简化分支的拟合、次数、曲率和局部计算参数。
 * Configures fitting, degree, curvature, and local solver parameters for a specific simplification branch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometrySimplifyBranchConfiguration
{
    std::optional<EMRLineNurbsConversionConfiguration> lineConversion;
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    EMRGeometrySimplifyRepairBranchChoice branch = EMRGeometrySimplifyRepairBranchChoice::EMRUnselected;
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::vector<EMRSelectedGeometry> operands;
    // 目标次数；具体表示最低或最高次数取决于所选操作。
    // Requested degree; whether it acts as a minimum or maximum depends on the chosen operation.
    std::optional<unsigned> requestedDegree;
    // 位置误差目标，采用模型长度。
    // Target positional error tolerance in model length units.
    std::optional<double> positionTolerance;
    // 宽度判据，采用模型长度。
    // Width criterion in model length units.
    std::optional<double> minimumWidth;
    // 法向夹角判据，单位为弧度。
    // Normal-angle criterion in radians.
    std::optional<double> normalAngleTolerance;
    // 参数判据，采用源曲线或曲面的参数单位。
    // Parameter criterion in source curve or surface parameter units.
    std::optional<double> parameterTolerance;
    // 所选局部求解的迭代上限，不是总修复尝试数。
    // Maximum iterations for the selected local solver (distinct from total repair attempts).
    std::optional<unsigned> maximumLocalIterations;
    // 选择该分支支持的查询、修复或处理模式。
    // Selects the query, repair, or processing mode supported by this branch.
    std::optional<EMRSelectedCurveModeChoice> mode;
    std::optional<bool> ignoreDegreeOne;
    std::optional<int> maximumFragments;
    std::optional<int> maximumKnotMultiplicity;
    std::optional<EMRCurveSimplificationFormChoice> simplificationForm;
    // 最大角度，单位为度。
    // Maximum angle in degrees.
    std::optional<double> maximumAngleDegrees;
    // 最大半径，采用模型长度；保留对应原操作的负值哨兵语义。
    // Maximum radius in model length units; preserves negative sentinel semantics of the underlying operation.
    std::optional<double> maximumRadius;
    std::optional<bool> reduce;
    // 最小半径判据，采用模型长度。
    // Minimum radius criterion in model length units.
    std::optional<double> minimumRadius;
    std::optional<double> sourceUserTolerance;
    std::optional<double> knotDistinctionTolerance;
    std::optional<double> selfIntersectionTolerance;
    std::optional<double> facetingTolerance;
};
/**
 * @brief 配置曲线与曲面的简化开关、拟合容差和圆半径上限。
 * Configures curve/surface simplification flags, fitting tolerance, and maximum radius limit.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRNativeSimplifyConfiguration
{
    // 是否简化曲线；未提供时继承原操作设置。
    // Whether to simplify curves; inherits the underlying default when omitted.
    std::optional<bool> curves;
    // 是否简化曲面；未提供时继承原操作设置。
    // Whether to simplify surfaces; inherits the underlying default when omitted.
    std::optional<bool> surfaces;
    // 本操作工作容差，采用模型长度；原数值语义由对应消费者保留。
    // Working tolerance in model length units; original numeric semantics are preserved by the consumer.
    std::optional<double> tolerance;
    // 最大半径，采用模型长度；保留对应原操作的负值哨兵语义。
    // Maximum radius in model length units; preserves negative sentinel semantics of the underlying operation.
    std::optional<double> maximumRadius;
};
/**
 * @brief 配置所选曲线的次数调整方法及端点位置、切向保留要求。
 * Configures curve degree adjustment method and endpoint position/tangent preservation requirements.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRCurveDegreeConfiguration
{
    std::optional<EMRSelectedGeometry> source;
    // 选择对应数值方法。
    // Selects the corresponding numerical method.
    std::optional<EMRCurveDegreeMethodChoice> method;
    // 目标曲线次数。
    // Target curve degree.
    std::optional<unsigned> targetDegree;
    std::optional<bool> preserveEndpointPositions;
    std::optional<bool> preserveEndpointTangents;
    // 位置误差目标，采用模型长度。
    // Target positional error tolerance in model length units.
    std::optional<double> positionTolerance;
};
/**
 * @brief 选择几何简化入口，并配置原生简化、次数调整或细分分支。
 * Selects the geometry-simplification entry and configures native simplification, degree adjustment, or a registered branch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometrySimplifyConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    std::optional<EMRGeometrySimplifyBranchConfiguration> registeredBranch;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRGeometrySimplifyActionChoice action = EMRGeometrySimplifyActionChoice::EMRNativeSimplify;
    std::optional<EMRNativeSimplifyConfiguration> native;
    std::optional<EMRCurveDegreeConfiguration> degree;
};
/**
 * @brief 指定单轮连接的活动范围、候选对象、初始游离几何和当前容差。
 * Specifies the active scope, candidates, initial loose geometry, and current tolerance for a connectivity round.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRConnectivityRoundInputConfiguration
{
    EMRSelectionSet activeScope;
    EMRSelectionSet candidates;
    EMRSelectionSet initialLoose;
    double currentTolerance = 0;
};
/**
 * @brief 配置接触候选类型、跨体筛选和仅压印处理。
 * Configures contact candidate branch, cross-body filtering, and imprint-only handling.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRContactCandidatePolicyConfiguration
{
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    std::optional<EMRContactCandidateBranchChoice> branch;
    std::optional<bool> respectBodies;
    std::optional<bool> connectionFilter;
    std::optional<bool> imprintOnly;
};
/**
 * @brief 选择本轮连接方法、作用域、候选对象和接触筛选策略。
 * Selects the connectivity method, scope, candidates, and contact filtering policy for the current round.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRRegisteredConnectivityConfiguration
{
    // 选择对应数值方法。
    // Selects the corresponding numerical method.
    EMRRegisteredConnectivityMethodChoice method = EMRRegisteredConnectivityMethodChoice::EMRPoorConnectionRound;
    EMRSelectionSet scope;
    EMRSelectionSet candidates;
    std::optional<double> currentTolerance;
    std::optional<EMRContactCandidatePolicyConfiguration> contactPolicy;
};
/**
 * @brief 选择原生缝合、连接轮次或指定连接方法，并配置对应输入。
 * Selects native stitching, connectivity round, or registered connectivity method and configures its inputs.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRBoundaryStitchConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRBoundaryStitchActionChoice action = EMRBoundaryStitchActionChoice::EMROriginalNativeStitch;
    std::optional<bool> skipTopology;
    std::optional<EMRConnectivityRoundInputConfiguration> round;
    std::optional<EMRRegisteredConnectivityConfiguration> registeredMethod;
};
/**
 * @brief 配置几何误差修复的目标容差、锁定范围和报告开关。
 * Configures target healing tolerance, lock scope, and reporting flag for geometric sloppiness healing.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSloppinessHealingConfiguration
{
    std::optional<double> healingTolerance;
    std::optional<std::string> toleranceMode;
    std::optional<EMRSloppinessLockSettingChoice> lockSetting;
    std::optional<EMRSelectionSet> explicitLockSet;
    std::optional<bool> report;
};
/**
 * @brief 配置几何连续性修复的曲率比、夹角、导数容差和重复处理策略。
 * Configures curvature ratio, angle, derivative tolerance, and repeat-prevention policy for geometric continuity repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometryContinuityConfiguration
{
    std::optional<double> curvatureRatio;
    // 该操作的角度阈值，单位为度。
    // Angle threshold for this operation in degrees.
    std::optional<double> angleDegrees;
    std::optional<EMRGeometryC1ModeChoice> c1Mode;
    std::optional<double> derivativeTolerance;
    std::optional<double> healingTolerance;
    std::optional<double> rateFactor;
    std::optional<double> parameterToleranceMultiplier;
    std::optional<bool> noRepeat;
    std::optional<EMRGeometrySurfaceComparisonChoice> surfaceComparison;
};
/**
 * @brief 配置曲面表示的次数范围、一次面处理和拟合容差。
 * Configures surface degree bounds, degree-one handling, and fitting tolerance.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometrySurfaceRepresentationConfiguration
{
    // 最低目标次数。
    // Minimum target degree.
    std::optional<int> minimumDegree;
    // 最高目标次数。
    // Maximum target degree.
    std::optional<int> maximumDegree;
    std::optional<bool> ignoreDegreeOne;
    // 拟合位置容差，采用模型长度。
    // Positional fitting tolerance in model length units.
    std::optional<double> fittingTolerance;
};
/**
 * @brief 配置曲面裁剪比例及使用域或替代参数边界。
 * Configures surface truncation percentage, used domains, and alternate parameter bounds.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometrySurfaceTruncationConfiguration
{
    // 相对于当前边界的裁剪百分比。
    // Truncation percentage relative to the current bounds.
    std::optional<double> percentage;
    std::vector<EMRSelectedGeometry> usedDomains;
    std::optional<bool> alternateBounds;
};
/**
 * @brief 选择曲面的参数映射转换方法。
 * Selects the parameter-mapping conversion method for surfaces.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometrySurfaceConversionConfiguration
{
    std::optional<EMRGeometrySurfaceConversionMappingChoice> mapping;
};
/**
 * @brief 配置所选几何重建分支的拟合、连续性、表示转换及局部计算参数。
 * Configures fitting, continuity, representation conversion, and local solver parameters for a selected geometry-rebuild branch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometryRebuildBranchConfiguration
{
    std::optional<EMRSloppinessHealingConfiguration> sloppiness;
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    EMRGeometryRebuildRepairBranchChoice branch = EMRGeometryRebuildRepairBranchChoice::EMRUnselected;
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::vector<EMRSelectedGeometry> operands;
    // 目标次数；具体表示最低或最高次数取决于所选操作。
    // Requested degree; whether it acts as a minimum or maximum depends on the chosen operation.
    std::optional<unsigned> requestedDegree;
    // 位置误差目标，采用模型长度。
    // Target positional error tolerance in model length units.
    std::optional<double> positionTolerance;
    // 宽度判据，采用模型长度。
    // Width criterion in model length units.
    std::optional<double> minimumWidth;
    // 法向夹角判据，单位为弧度。
    // Normal-angle criterion in radians.
    std::optional<double> normalAngleTolerance;
    // 参数判据，采用源曲线或曲面的参数单位。
    // Parameter criterion in source curve or surface parameter units.
    std::optional<double> parameterTolerance;
    // 所选局部求解的迭代上限，不是总修复尝试数。
    // Maximum iterations for the selected local solver (distinct from total repair attempts).
    std::optional<unsigned> maximumLocalIterations;
    // 明确选择本次查询或修复操作。
    // Explicitly selects the query or repair operation.
    std::optional<EMRGeometrySelectedOperationChoice> operation;
    std::optional<EMRGeometryContinuityConfiguration> continuity;
    std::optional<EMRGeometrySurfaceRepresentationConfiguration> surfaceRepresentation;
    std::optional<EMRGeometrySurfaceTruncationConfiguration> surfaceTruncation;
    std::optional<EMRGeometrySurfaceConversionConfiguration> surfaceConversion;
};
/**
 * @brief 分别配置解析接点、切向等参数接点和尖锐接点的收紧处理。
 * Separately configures tightening for analytic, tangential-isoparametric, and sharp junctions.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometryTighteningConfiguration
{
    std::optional<bool> analyticJunctions;
    std::optional<bool> tangentialIsoJunctions;
    std::optional<bool> sharpJunctions;
};
/**
 * @brief 配置原生几何修复的样条跳过、回调、修复阶段和几何收紧策略。
 * Configures spline skipping, option callbacks, fix stage, and geometric tightening for native geometry healing.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRNativeGeometryConfiguration
{
    std::optional<bool> forceSkipGenericSpline;
    std::optional<bool> callOptionCallbacks;
    std::optional<bool> runFixStage;
    std::optional<bool> forceHeal;
    std::optional<EMRGeometryTighteningConfiguration> tightening;
};
/**
 * @brief 指定支撑面、夹持方向、边界侧和允许的位移偏差。
 * Specifies support surface, clamp axis, boundary sides, displacement scale, and position tolerance.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSurfaceChangeConfiguration
{
    // 本次操作使用的真实支撑对象或支撑请求。
    // Underlying support object or support request used by this operation.
    std::optional<EMRSelectedGeometry> support;
    std::optional<EMRSurfaceClampAxisChoice> clampAxis;
    std::vector<EMRSurfaceBoundarySideChoice> selectedSides;
    // 外扩位移尺度，采用模型长度。
    // Flare/extension displacement scale in model length units.
    std::optional<double> displacementScale;
    // 位置误差目标，采用模型长度。
    // Target positional error tolerance in model length units.
    std::optional<double> positionTolerance;
};
/**
 * @brief 配置二阶连续性修复是否允许调整端点切向。
 * Configures whether second-order (G2) continuity repair may adjust endpoint tangents.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSecondOrderRepairConfiguration
{
    std::optional<bool> allowEndpointTangentChange;
};
/**
 * @brief 指定拟合支撑面的边界、已有面、目标参数域和拟合容差。
 * Specifies boundaries, existing face, target parameter domain, and fitting tolerance for publishing a fitted support surface.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSupportPublicationConfiguration
{
    std::vector<EMRSelectedGeometry> boundaries;
    std::optional<EMRSelectionReference> existingFace;
    std::vector<EMRParameterInterval> requestedDomain;
    // 拟合位置容差，采用模型长度。
    // Positional fitting tolerance in model length units.
    std::optional<double> fittingTolerance;
};
/**
 * @brief 选择几何重建入口，并配置支撑面修改、二阶修复或细分分支。
 * Selects the geometry-rebuild entry and configures surface modification, second-order repair, support fitting, or a registered branch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeometryRebuildConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    std::optional<EMRGeometryRebuildBranchConfiguration> registeredBranch;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRGeometryRebuildActionChoice action = EMRGeometryRebuildActionChoice::EMRNativeGeometryRecipe;
    std::optional<EMRNativeGeometryConfiguration> native;
    std::optional<EMRSurfaceChangeConfiguration> surface;
    std::optional<EMRSecondOrderRepairConfiguration> secondOrder;
    // 本次操作使用的真实支撑对象或支撑请求。
    // Underlying support object or support request used by this operation.
    std::optional<EMRSupportPublicationConfiguration> support;
};
/**
 * @brief 选择全部、未使用、工作集或显式支撑面作为候选。
 * Selects all, unused, workset, or explicit support surfaces as candidates.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRFaceSupportCandidatesConfiguration
{
    EMRFaceSupportScopeChoice scope = EMRFaceSupportScopeChoice::EMRExplicit;
    std::vector<EMRSelectionReference> supports;
};
/**
 * @brief 配置面的嵌入方式、支撑面候选、投影容差和支撑选择方法。
 * Configures face embedding mode, support candidates, projection tolerance, and existing-support selection method.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRFaceEmbeddingConfiguration
{
    // 选择该分支支持的查询、修复或处理模式。
    // Selects the query, repair, or processing mode supported by this branch.
    std::optional<EMRFaceEmbeddingModeChoice> mode;
    std::optional<EMROriginalSupportPolicyChoice> originalSupportPolicy;
    std::optional<EMRFaceSupportCandidatesConfiguration> candidates;
    std::optional<double> projectionTolerance;
    std::optional<double> knotReductionTolerance;
    std::optional<double> curvatureRatio;
    std::optional<bool> blendsToNurbs;
    unsigned minimumSides = 3;
    std::optional<EMRExistingSupportMethodChoice> existingSupportMethod;
};
/**
 * @brief 配置具体参数曲线分支及面嵌入、拟合和参数控制。
 * Configures a specific parameter-curve repair branch along with face embedding, fitting, and parameter controls.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPCurveRepairBranchConfiguration
{
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    EMRPCurveRepairBranchChoice branch = EMRPCurveRepairBranchChoice::EMRUnselected;
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::vector<EMRSelectedGeometry> operands;
    // 目标次数；具体表示最低或最高次数取决于所选操作。
    // Requested degree; whether it acts as a minimum or maximum depends on the chosen operation.
    std::optional<unsigned> requestedDegree;
    // 位置误差目标，采用模型长度。
    // Target positional error tolerance in model length units.
    std::optional<double> positionTolerance;
    // 宽度判据，采用模型长度。
    // Width criterion in model length units.
    std::optional<double> minimumWidth;
    // 法向夹角判据，单位为弧度。
    // Normal-angle criterion in radians.
    std::optional<double> normalAngleTolerance;
    // 参数判据，采用源曲线或曲面的参数单位。
    // Parameter criterion in source curve or surface parameter units.
    std::optional<double> parameterTolerance;
    // 所选局部求解的迭代上限，不是总修复尝试数。
    // Maximum iterations for the selected local solver (distinct from total repair attempts).
    std::optional<unsigned> maximumLocalIterations;
    std::optional<EMRFaceEmbeddingConfiguration> faceEmbedding;
};
/**
 * @brief 指定待处理有向边、目标容差及二维参数范围。
 * Specifies directed uses to process, requested tolerance, and 2D UV bounding box.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPCurveUseConfiguration
{
    std::vector<EMRSelectedGeometry> uses;
    // 当前操作要求的拟合或修复容差，采用模型长度。
    // Requested fitting or repair tolerance for this operation in model length units.
    std::optional<double> requestedTolerance;
    std::optional<std::array<double, 4>> uvBox;
};
/**
 * @brief 配置离面失败、按空间误差拟合和离面延伸处理。
 * Configures off-surface failure, XYZ-error fitting, and off-surface extension behavior for pcurve fitting.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPCurveFitConfiguration
{
    std::optional<bool> offSurfaceFail;
    std::optional<bool> fitToXYZErrors;
    std::optional<bool> offSurfaceExtend;
};
/**
 * @brief 配置参数曲线的合并裁剪操作、支撑面、方向和目标窗口。
 * Configures parameter-curve merge/trim operations, support surface, orientation, and target parameter window.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPCurveMergeTrimConfiguration
{
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::vector<EMRSelectedGeometry> operands;
    // 参数判据，采用源曲线或曲面的参数单位。
    // Parameter criterion in source curve or surface parameter units.
    std::optional<double> parameterTolerance;
    // 明确选择本次查询或修复操作。
    // Explicitly selects the query or repair operation.
    std::optional<EMRPCurveMergeTrimOperationChoice> operation;
    std::optional<EMRSelectedGeometry> firstUse;
    std::optional<EMRSelectedGeometry> secondUse;
    std::optional<EMRSelectedGeometry> destinationUse;
    // 本次操作使用的真实支撑对象或支撑请求。
    // Underlying support object or support request used by this operation.
    std::optional<EMRSelectedGeometry> support;
    std::optional<EMRPCurveMergeTreatmentChoice> treatment;
    std::optional<EMRPCurveMergeOutputFormChoice> outputForm;
    std::optional<bool> useFirst;
    std::optional<std::array<double, 2>> commonUV;
    std::optional<EMRParameterInterval> targetDirectedWindow;
};
/**
 * @brief 选择参数曲线修复入口，并配置有向边、拟合、合并裁剪或细分分支。
 * Selects the parameter-curve repair entry and configures uses, fitting, merge/trim, or a registered branch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPCurveRepairConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    std::optional<EMRPCurveRepairBranchConfiguration> registeredBranch;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRPCurveRepairActionChoice action = EMRPCurveRepairActionChoice::EMRInspectUses;
    std::optional<EMRPCurveUseConfiguration> request;
    std::optional<EMRPCurveFitConfiguration> fit;
    std::optional<EMRPCurveMergeTrimConfiguration> mergeTrim;
    std::optional<unsigned> diagnosticSamples;
};
/**
 * @brief 配置容差实体转换与修复的间隙、实体容差上限、拟合及固定关系。
 * Configures gap limits, entity-tolerance caps, pcurve fitting, and fixed relations for tolerant-entity conversion and repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRTolerizationConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    // 明确选择本次查询或修复操作。
    // Explicitly selects the query or repair operation.
    std::optional<EMRTolerizationOperationChoice> operation;
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::optional<std::vector<EMRSelectedGeometry>> operands;
    // 本操作允许处理的最大缝隙，采用模型长度。
    // Maximum gap allowed to be handled by this operation in model length units.
    std::optional<double> maximumGap;
    std::optional<bool> doTedgeRepair;
    std::optional<bool> ignoreTentities;
    std::optional<bool> reportGaps;
    std::optional<double> optionsMaximumEntityTolerance;
    // 原参数曲线拟合选项；负值保留选择实测误差的原语义。
    // Legacy pcurve-fit option; negative values retain the original measured-error selection semantics.
    std::optional<double> pcurveFitOption;
    // 参数曲线收紧目标，采用模型长度。
    // Desired pcurve gap tightness target in model length units.
    std::optional<double> desiredGapTightness;
    std::optional<bool> fixedRelations;
    std::optional<double> fixedFeatureToleranceCap;
};
/**
 * @brief 指定相交操作数的角色、实体和参数范围。
 * Specifies the role, entity, and parameter range of an intersection-repair operand.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRIntersectionRepairOperandConfiguration
{
    EMRIntersectionOperandRoleChoice role = EMRIntersectionOperandRoleChoice::EMRUnspecified;
    EMRSelectedGeometry geometry;
};
/**
 * @brief 指定 T 接触处理使用的曲线参数。
 * Specifies the curve parameter used for T-contact repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRTContactParameterConfiguration
{
    std::optional<double> parameter;
};
/**
 * @brief 指定 X 接触两侧参数及区间端部关系。
 * Specifies parameters on both sides and interval-endpoint relations for X-contact repair.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRXContactParameterConfiguration
{
    std::optional<double> firstParameter;
    std::optional<double> secondParameter;
    std::optional<int> lowRelation;
    std::optional<int> highRelation;
};
/**
 * @brief 配置重叠区域的保留、分割或布尔处置及重叠容差。
 * Configures disposition (keep, partition, or Boolean) and tolerance for overlapping regions.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRGeneralOverlapSelectionConfiguration
{
    std::optional<EMRGeneralOverlapDispositionChoice> disposition;
    std::optional<double> overlapTolerance;
};
/**
 * @brief 分别配置二维参数曲线与三维曲线自相交计算的数值阈值。
 * Configures numerical thresholds separately for 2D UV pcurve and 3D curve self-intersection computations.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRIntersectionRepairNumericsConfiguration
{
    std::optional<double> uvDetection;
    std::optional<double> uvResidual;
    std::optional<double> uvParameter;
    std::optional<double> uvIntersection;
    std::optional<double> curveSelfDetection;
    std::optional<double> curveSelfParameter;
    std::optional<double> curveSelfFaceting;
};
/**
 * @brief 分别限制相交计算的图表数、配对数、证明细分单元数和迭代数。
 * Limits chart count, pair count, proof subdivision cells, and iterations for intersection computations.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRIntersectionRepairResourcesConfiguration
{
    std::optional<std::size_t> charts;
    std::optional<std::size_t> pairs;
    std::optional<std::size_t> proofCells;
    std::optional<std::size_t> iterations;
};
/**
 * @brief 选择相交检测或修复操作，并配置接触参数、重叠处置和数值额度。
 * Selects an intersection query or repair operation and configures contact parameters, overlap disposition, and numerical budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRIntersectionRepairConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    // 明确选择本次查询或修复操作。
    // Explicitly selects the query or repair operation.
    std::optional<EMRIntersectionRepairOperationChoice> operation;
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::optional<std::vector<EMRIntersectionRepairOperandConfiguration>> operands;
    std::optional<double> attemptedTolerance;
    std::optional<EMRTContactParameterConfiguration> tContactParameters;
    std::optional<EMRXContactParameterConfiguration> xContactParameters;
    std::optional<EMRContactCandidatePolicyConfiguration> candidatePolicy;
    std::optional<EMRGeneralOverlapSelectionConfiguration> generalOverlap;
    EMRIntersectionRepairNumericsConfiguration numerics;
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRIntersectionRepairResourcesConfiguration resources;
    std::optional<bool> copySelectedRegions;
    std::optional<bool> allowDiscardedRegions;
    // 允许移除区域的面积上限，采用模型长度平方。
    // Maximum area of regions permitted to be removed, in squared model length units.
    std::optional<double> maximumRemovedArea;
    std::optional<bool> includeBoundaryTouch;
    std::optional<bool> enablePeriodic;
    std::vector<EMRParameterInterval> periodicUVWindow;
};
/**
 * @brief 指定尖角处理方法、角度单位、桥接长度和锁定边。
 * Specifies the sharp-angle repair method, angle unit, bridge length, and locked edges.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSharpAngleRepairConfiguration
{
    std::optional<EMRSharpAngleFixActionChoice> fixAction;
    // 尖角角度，单位为度。
    // Sharp corner angle in degrees.
    std::optional<double> cornerAngle;
    std::string cornerAngleUnit;
    // 桥接工作长度，采用模型长度。
    // Working bridge length in model length units.
    std::optional<double> bridgeLength;
    std::optional<bool> onlyFillets;
    std::vector<EMRSelectionReference> lockedEdges;
};
/**
 * @brief 配置窄面、细长面、尖角等特征分支的阈值、锁边和处理方法。
 * Configures thresholds, locked edges, and repair methods for narrow-face, high-aspect-ratio, sharp-angle, and related feature branches.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRFeatureRebuildBranchConfiguration
{
    std::optional<EMRSharpAngleRepairConfiguration> sharpAngle;
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    EMRFeatureRebuildRepairBranchChoice branch = EMRFeatureRebuildRepairBranchChoice::EMRUnselected;
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::vector<EMRSelectedGeometry> operands;
    std::optional<std::size_t> narrowRecordIndex;
    std::optional<std::size_t> narrowRequestIndex;
    std::vector<std::size_t> narrowRegionIndices;
    // 最大长宽比，无量纲。
    // Maximum aspect ratio (dimensionless).
    std::optional<double> maximumAspectRatio;
    std::optional<double> facetingTolerance;
    std::optional<bool> onlySimple;
    std::optional<bool> onlyTwoSided;
    std::optional<bool> ignoreZoned;
    std::vector<EMRSelectionReference> lockedEdges;
    std::optional<EMRNarrowFeatureRegionKindChoice> narrowRegionKind;
    std::optional<EMRNarrowFeatureActionChoice> narrowAction;
    // 锥形区域角度阈值，单位为度。
    // Angle threshold for tapered regions in degrees.
    std::optional<double> taperAngleDegrees;
    // 目标次数；具体表示最低或最高次数取决于所选操作。
    // Requested degree; whether it acts as a minimum or maximum depends on the chosen operation.
    std::optional<unsigned> requestedDegree;
    // 位置误差目标，采用模型长度。
    // Target positional error tolerance in model length units.
    std::optional<double> positionTolerance;
    // 宽度判据，采用模型长度。
    // Width criterion in model length units.
    std::optional<double> minimumWidth;
    // 法向夹角判据，单位为弧度。
    // Normal-angle criterion in radians.
    std::optional<double> normalAngleTolerance;
    // 尖面角度，单位为度；原支持范围为 0 至 90 度。
    // Pointy-face angle in degrees; originally supported range is 0 to 90 degrees.
    std::optional<double> pointyAngleDegrees;
    // 参数判据，采用源曲线或曲面的参数单位。
    // Parameter criterion in source curve or surface parameter units.
    std::optional<double> parameterTolerance;
    // 所选局部求解的迭代上限，不是总修复尝试数。
    // Maximum iterations for the selected local solver (distinct from total repair attempts).
    std::optional<unsigned> maximumLocalIterations;
};
/**
 * @brief 配置重混合开关及特征分类与重建容差。
 * Configures the reblend enable flag and tolerances for feature classification and rebuilding.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRReblendSlotConfiguration
{
    std::optional<double> classificationTolerance;
    std::optional<double> rebuildTolerance;
    std::optional<bool> enabled;
};
/**
 * @brief 设置局部数值求解的细分单元数和深度上限。
 * Sets subdivision cell-count and depth limits for local numerical solvers.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRBoundResourcesConfiguration
{
    // 本次局部算法累计处理的细分单元数上限；不是网格单元数。
    // Maximum cumulative subdivision cells processed by this local algorithm (not mesh element count).
    std::size_t maximumCells = 4096;
    // 局部参数域细分深度上限。
    // Maximum subdivision depth in the local parameter domain.
    unsigned maximumDepth = 12;
};
/**
 * @brief 指定特征面、分类重建容差和参数曲线补全要求。
 * Specifies feature faces, classification/rebuild tolerances, and pcurve completion requirements.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSelectedFeatureConfiguration
{
    std::vector<EMRSelectionReference> featureFaces;
    std::optional<double> classificationTolerance;
    std::optional<double> rebuildTolerance;
    std::optional<bool> preserveFeatureParameters;
    std::optional<bool> completePCurves;
    std::optional<double> pcurveResidualTolerance;
    std::optional<double> finiteDomainParameterTolerance;
    std::optional<EMRBoundResourcesConfiguration> targetBoundResources;
};
/**
 * @brief 按原次序指定特征侧边链及保护、固定偏好。
 * Specifies an ordered feature side chain along with hard-protection and prefer-fixed preferences.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRFeatureSideChainConfiguration
{
    std::vector<EMRSelectedGeometry> segments;
    std::vector<EMRSelectionReference> hardProtected;
    std::vector<EMRSelectionReference> preferFixed;
};
/**
 * @brief 指定尖角两侧边链、桥接长度及配对距离和切向角限制。
 * Specifies the two side chains, bridge length, maximum pair distance, and tangent-angle limit for a sharp corner.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSharpCornerConfiguration
{
    std::array<EMRFeatureSideChainConfiguration, 2> sides;
    // 桥接工作长度，采用模型长度。
    // Working bridge length in model length units.
    std::optional<double> bridgeLength;
    std::optional<double> maximumPairDistance;
    std::optional<double> maximumUnsignedTangentAngle;
};
/**
 * @brief 指定桥面轨线、两端目标位置及保护、固定偏好。
 * Specifies a bridge rail curve, endpoint target positions, and hard-protection/prefer-fixed preferences.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSharpBridgeRailConfiguration
{
    EMRSelectedGeometry source;
    std::optional<std::array<std::array<double, 3>, 2>> directedEndpointTargets;
    bool hardProtected = false;
    bool preferFixed = false;
};
/**
 * @brief 指定直纹桥面的两侧轨线、边界目标误差和求解额度。
 * Specifies the two rails, boundary/endpoint target errors, and solver budgets for a sharp ruled bridge.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSharpRuledBridgeConfiguration
{
    std::array<EMRSharpBridgeRailConfiguration, 2> rails;
    std::optional<double> boundaryTarget;
    std::optional<double> endpointTarget;
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRBoundResourcesConfiguration resources;
};
/**
 * @brief 选择特征重建入口，并配置重混合、所选特征、尖角或桥面。
 * Selects the feature-rebuild entry and configures reblending, selected features, sharp corners, or ruled bridges.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRFeatureRebuildConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    std::optional<EMRFeatureRebuildBranchConfiguration> registeredBranch;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRFeatureRebuildActionChoice action = EMRFeatureRebuildActionChoice::EMRNativeReblendAtGeometrySlot;
    std::optional<EMRReblendSlotConfiguration> reblend;
    std::optional<EMRSelectedFeatureConfiguration> selected;
    std::optional<EMRSharpCornerConfiguration> corner;
    std::optional<EMRSharpRuledBridgeConfiguration> bridge;
};
/**
 * @brief 指定待比较面、距离度量、配对额度和精查开关。
 * Specifies the two faces to compare, distance metric, pair budget, and source-refinement switch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionProxyConfiguration
{
    EMRSelectedGeometry first;
    EMRSelectedGeometry second;
    EMRProxyMetricChoice metric = EMRProxyMetricChoice::EMREuclidean;
    std::size_t maximumPairs = 100000;
    bool refineSource = true;
};
/**
 * @brief 配置窄面宽度、数值容差、渐缩阈值和站点配对上限。
 * Configures narrow-face width threshold, numerical tolerance, taper criteria, and maximum site pairs.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRNarrowConfiguration
{
    // 业务宽度阈值，采用模型长度。
    // Application width threshold in model length units.
    double EMRWidthThreshold = 0;
    double EMRNumericalTolerance = 1e-10;
    // 锥形判据最大角度，单位为弧度。
    // Maximum taper-criterion angle in radians.
    double EMRMaximumTaperAngle = 0.7853981633974483;
    // 锥形长度比例判据，无量纲。
    // Minimum taper length-ratio criterion (dimensionless).
    double EMRMinimumTaperLengthRatio = 2;
    std::size_t EMRMaximumSitePairs = 262144;
};
/**
 * @brief 配置平面中轴覆盖的站点配对上限和细分额度。
 * Configures maximum site pairs and subdivision budgets for planar medial coverage.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPlanarMedialCoverageConfiguration
{
    std::size_t EMRMaximumSitePairs = 262144;
    EMRBoundResourcesConfiguration EMRResources;
};
/**
 * @brief 配置平面中轴图的分量配对、点配对和细分额度。
 * Configures component-pair limits, point-pair limits, and subdivision budgets for planar medial-graph construction.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPlanarMedialGraphConfiguration
{
    std::size_t EMRMaximumComponentPairs = 262144;
    std::size_t EMRMaximumPointPairs = 1048576;
    EMRBoundResourcesConfiguration EMRResources;
};
/**
 * @brief 选择宽度度量并设置对应阈值。
 * Selects the medial-width measurement quantity and sets its threshold.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPlanarMedialWidthRequestConfiguration
{
    EMRPlanarMedialWidthQuantityChoice EMRQuantity = EMRPlanarMedialWidthQuantityChoice::EMRMaximumContactChord;
    double EMRThreshold = 0;
};
/**
 * @brief 配置中轴宽度请求、弧数上限、求解精度和细分额度。
 * Configures medial-width requests, arc-count limit, range accuracy, and subdivision budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPlanarMedialWidthConfiguration
{
    std::vector<EMRPlanarMedialWidthRequestConfiguration> EMRRequests;
    std::size_t EMRMaximumArcs = 262144;
    EMRBoundResourcesConfiguration EMRResources;
    double EMRRangeAccuracy = 0;
};
/**
 * @brief 设置窄区域构造的单元数和遍历次数上限。
 * Sets cell-count and traversal-visit limits for planar narrow-region construction.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRPlanarNarrowRegionsConfiguration
{
    std::size_t EMRMaximumCells = 1048576;
    std::size_t EMRMaximumTraversalVisits = 4194304;
};
/**
 * @brief 指定三个边界段的接触查询及求解额度。
 * Specifies a three-segment boundary contact query and its solver budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionThreeSegmentContactConfiguration
{
    std::array<std::size_t, 3> boundaries = {};
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRBoundResourcesConfiguration resources;
};
/**
 * @brief 指定接触分支、起止参数及求解额度。
 * Specifies a contact branch, start/end parameters, and solver budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionContactSpanConfiguration
{
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    std::size_t branch = 0;
    double first = 0;
    double last = 0;
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRBoundResourcesConfiguration resources;
};
/**
 * @brief 指定两段边界与一个顶点的接触查询及求解额度。
 * Specifies a two-segment-and-vertex contact query and its solver budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionTwoSegmentVertexConfiguration
{
    std::array<std::size_t, 2> boundaries = {};
    EMRSelectionReference vertex;
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRBoundResourcesConfiguration resources;
};
/**
 * @brief 指定中轴接触分支及求解额度。
 * Specifies a medial contact branch and its solver budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionContactBranchConfiguration
{
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    std::size_t branch = 0;
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRBoundResourcesConfiguration resources;
};
/**
 * @brief 指定接触结点、起始边界和关联顶点及求解额度。
 * Specifies a contact junction node, seed boundary, associated vertices, and solver budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionContactJunctionConfiguration
{
    std::size_t node = 0;
    std::size_t seedBoundary = 0;
    std::array<EMRSelectionReference, 2> vertices = {};
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRBoundResourcesConfiguration resources;
};
/**
 * @brief 指定中轴分支的检查精度和求解额度。
 * Specifies the audit accuracy and solver budgets for a medial branch.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionBranchAuditConfiguration
{
    // 选择实际注册分支，实验实现同样可选。
    // Selects the registered repair branch; experimental implementations are also selectable.
    std::size_t branch = 0;
    double accuracy = 0;
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRBoundResourcesConfiguration resources;
};
/**
 * @brief 配置窄面数值、中轴图、宽度和区域检查及各自求解额度。
 * Configures numeric, medial-graph, width, and region narrow-face inspection along with their solver budgets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionNarrowConfiguration
{
    EMRSelectedGeometry operand;
    EMRNarrowConfiguration options;
    EMRInspectionNarrowDetailChoice detail = EMRInspectionNarrowDetailChoice::EMRNumeric;
    EMRPlanarMedialWidthQuantityChoice widthQuantity = EMRPlanarMedialWidthQuantityChoice::EMRMaximumContactChord;
    EMRPlanarMedialCoverageConfiguration coverage = {262144, {20000, 64}};
    EMRPlanarMedialGraphConfiguration graph = {262144, 1048576, {200000, 64}};
    std::optional<EMRPlanarMedialWidthConfiguration> width;
    // 当前宽度求解使用的细分单元数和深度上限。
    // Subdivision cell-count and depth limits used by the current width solver.
    EMRBoundResourcesConfiguration widthResources = {500000, 64};
    EMRPlanarNarrowRegionsConfiguration regions;
    std::vector<EMRInspectionThreeSegmentContactConfiguration> threeSegmentContacts;
    std::vector<EMRInspectionContactSpanConfiguration> contactSpans;
    std::vector<EMRInspectionTwoSegmentVertexConfiguration> twoSegmentVertexContacts;
    std::vector<EMRInspectionContactBranchConfiguration> contactBranches;
    std::vector<EMRInspectionContactJunctionConfiguration> contactJunctions;
    std::vector<EMRInspectionBranchAuditConfiguration> branchAudits;
    bool affineMapping = false;
};
/**
 * @brief 分别配置曲面片的宽度比、曲率半径比、导数与夹角检查参数。
 * Configures surface-patch inspection parameters for width ratio, curvature-radius ratio, derivatives, and angles.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRQualityPatchPolicyConfiguration
{
    unsigned EMRUPerSpan = 0;
    unsigned EMRVPerSpan = 0;
    double EMRNAWidthThreshold = -1;
    double EMRRNThreshold = -1;
    EMRPatchRatioPolicyChoice EMRRNPolicy = EMRPatchRatioPolicyChoice::EMRMinimumOverMaximum;
    double EMRDCMinimumLength = -1;
    double EMRDCZeroTolerance = -1;
    double EMRDPAngleThreshold = -1;
    bool EMRDCStrict = false;
};
/**
 * @brief 配置环的平滑、切向或尖角检查参数；角度使用度。
 * Configures loop smoothness, tangency, or sharp-angle inspection parameters; angles are in degrees.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRLoopContinuityQueryConfiguration
{
    // 此连续性或尖角检查的角度阈值，单位为度。
    // Angle threshold for this continuity or sharp-angle check in degrees.
    std::optional<double> angle;
    std::optional<double> curvatureRatio;
};
/**
 * @brief 配置壳的平滑、切向或尖角检查参数；角度使用度。
 * Configures shell smoothness, tangency, or sharp-angle inspection parameters; angles are in degrees.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRShellContinuityQueryConfiguration
{
    // 此连续性或尖角检查的角度阈值，单位为度。
    // Angle threshold for this continuity or sharp-angle check in degrees.
    std::optional<double> angle;
    std::optional<double> curvatureRatio;
    std::optional<double> maximumAngle;
};
/**
 * @brief 配置小面面积阈值、内部离散容差及候选范围。
 * Configures small-face area threshold, faceting tolerance, and candidate domain.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSmallFaceAreaQueryConfiguration
{
    // 面积阈值，采用模型长度平方。
    // Area threshold in squared model length units.
    std::optional<double> minimumArea;
    std::optional<double> facetingTolerance;
    std::optional<EMRSizeQueryDomainChoice> candidateDomain;
};
/**
 * @brief 配置小体体积阈值、内部离散容差及候选范围。
 * Configures small-body volume threshold, faceting tolerance, and candidate domain.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSmallBodyVolumeQueryConfiguration
{
    // 体积阈值，采用模型长度立方。
    // Volume threshold in cubic model length units.
    std::optional<double> minimumVolume;
    std::optional<double> facetingTolerance;
    std::optional<EMRSizeQueryDomainChoice> candidateDomain;
};
/**
 * @brief 配置壳体曲面间隙的观察距离。
 * Configures the maximum gap distance inspected between shell surfaces.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRShellSurfaceGapQueryConfiguration
{
    // 本操作允许处理的最大缝隙，采用模型长度。
    // Maximum gap allowed to be handled by this operation in model length units.
    std::optional<double> maximumGap;
};
/**
 * @brief 分别配置 G2 比较的位置、角度、曲率和退化阈值。
 * Configures position, angle, curvature, and degeneracy thresholds for G2 continuity comparison.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRQualityG2PolicyConfiguration
{
    // 位置误差目标，采用模型长度。
    // Target positional error tolerance in model length units.
    double positionTolerance = -1;
    double angleTolerance = -1;
    double absoluteCurvatureTolerance = -1;
    double relativeCurvatureTolerance = -1;
    double minimumSpeed = 0;
    double minimumJacobianSine = 0;
    bool alignOppositeNormals = false;
};
/**
 * @brief 指定两侧曲线参数或曲面参数，以及比较方向和单侧取值。
 * Specifies curve or surface parameters on both sides, comparison orientations, and one-sided evaluation flags.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionG2PointConfiguration
{
    EMRSelectedGeometry first;
    EMRSelectedGeometry second;
    std::optional<double> firstParameter;
    std::optional<double> secondParameter;
    std::optional<std::array<double, 2>> firstUV;
    std::optional<std::array<double, 2>> secondUV;
    std::optional<int> firstCurveSide;
    std::optional<int> secondCurveSide;
    std::optional<int> firstSurfaceQuadrant;
    std::optional<int> secondSurfaceQuadrant;
    std::optional<bool> reverseFirstCurve;
    std::optional<bool> reverseSecondCurve;
    std::optional<int> firstNormalSign;
    std::optional<int> secondNormalSign;
};
/**
 * @brief 指定矩形面的中轴或接触宽度检查及阈值。
 * Specifies medial or contact-width inspection and width threshold for rectangular faces.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionRectangleConfiguration
{
    EMRSelectedGeometry operand;
    double widthThreshold = 0;
};
/**
 * @brief 设置连续线域检查的细分单元数和深度上限。
 * Sets subdivision cell-count and depth limits for continuous line-domain proof checks.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionLineProofResourcesConfiguration
{
    // 本次局部算法累计处理的细分单元数上限；不是网格单元数。
    // Maximum cumulative subdivision cells processed by this local algorithm (not mesh element count).
    std::size_t maximumCells = 256;
    // 局部参数域细分深度上限。
    // Maximum subdivision depth in the local parameter domain.
    unsigned maximumDepth = 8;
};
/**
 * @brief 配置曲线、参数曲线、曲面和体自相交检查的数值与周期域。
 * Configures numerical tolerances, resource budgets, and periodic UV windows for curve, pcurve, surface, and body self-intersection checks.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRInspectionSelfIntersectionConfiguration
{
    EMRIntersectionRepairNumericsConfiguration numerics;
    // 该数值算法的局部计算额度，与请求总次数和总秒数分别计量。
    // Local computational budget for this numerical algorithm, tracked separately from total request attempts and seconds.
    EMRIntersectionRepairResourcesConfiguration resources;
    std::optional<bool> includeBoundaryTouch;
    std::optional<bool> enablePeriodic;
    std::vector<EMRParameterInterval> periodicUVWindow;
};
/**
 * @brief 配置检查项目、作用域和各类质量、自相交及连续性检查参数。
 * Configures inspection checks, scopes, and parameters for quality, self-intersection, and continuity queries.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRModelInspectionConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    std::optional<std::vector<EMRInspectionProxyConfiguration>> proxyPairs;
    std::optional<std::vector<EMRInspectionNarrowConfiguration>> narrowFaces;
    std::optional<EMRQualityPatchPolicyConfiguration> patchPolicy;
    std::optional<std::vector<EMRModelInspectionCheckChoice>> checks;
    // 明确选择参与操作的对象及其方向、支撑和参数域。
    // Explicitly specifies participating operands along with their orientations, supports, and parameter domains.
    std::optional<std::vector<EMRSelectedGeometry>> operands;
    std::optional<EMRLoopContinuityQueryConfiguration> loopSmoothness;
    std::optional<EMRLoopContinuityQueryConfiguration> loopTangency;
    std::optional<EMRShellContinuityQueryConfiguration> shellSmoothness;
    std::optional<EMRShellContinuityQueryConfiguration> shellTangency;
    std::optional<EMRShellContinuityQueryConfiguration> shellSharpAngles;
    std::optional<EMRSmallFaceAreaQueryConfiguration> smallFaceArea;
    std::optional<EMRSmallBodyVolumeQueryConfiguration> smallBodyVolume;
    std::optional<EMRShellSurfaceGapQueryConfiguration> shellSurfaceGaps;
    std::optional<unsigned> samples;
    std::optional<int> kernelLevel;
    std::optional<double> minimumFaceArea;
    std::optional<double> minimumBodyVolume;
    std::optional<bool> implicitResidualChecks;
    std::optional<bool> implicitQualityChecks;
    std::optional<EMRQualityG2PolicyConfiguration> g2Policy;
    std::optional<std::vector<EMRInspectionG2PointConfiguration>> g2Points;
    std::vector<EMRSelectionSet> scopes;
    std::optional<std::vector<EMRInspectionRectangleConfiguration>> rectangleMedialFaces;
    std::optional<std::vector<EMRInspectionRectangleConfiguration>> rectangleContactFaces;
    std::optional<EMRInspectionLineProofResourcesConfiguration> g2LineResources;
    std::optional<EMRInspectionSelfIntersectionConfiguration> selfIntersection;
    std::optional<double> shellSamplingTolerance;
    std::optional<EMRLoopContinuityQueryConfiguration> loopSharpAngles;
    std::optional<EMRBoundResourcesConfiguration> savedMovementBounds;
};
/**
 * @brief 配置面环、分区、方向、支撑关联和重叠区域拓扑处理。
 * Configures face-loop, multi-region, orientation, support-attachment, and overlapping-region topology actions.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRFaceTopologyConfiguration
{
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRFaceTopologyActionChoice action = EMRFaceTopologyActionChoice::EMRInconsistentLoops;
    EMRSelectionSet faces;
    std::vector<EMRSelectedGeometry> boundary;
    std::vector<EMRSelectionReference> installedSupports;
    std::optional<EMRRegionFillRuleChoice> fillRule;
    std::optional<EMRFaceOrientationMethodChoice> orientationMethod;
    std::optional<EMRFaceOverlapKindChoice> overlapKind;
    std::optional<double> overlapTolerance;
    std::optional<bool> ignoreSameBodyPairs;
    std::optional<bool> allowPartialSplits;
    std::optional<bool> onlyPoorlyConnectedFaces;
};
/**
 * @brief 指定壳或面集合的重组方法和闭合要求。
 * Specifies the reorganization action and closure requirement for shells or face sets.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRShellTopologyConfiguration
{
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRShellTopologyActionChoice action = EMRShellTopologyActionChoice::EMRCloseBoundary;
    EMRSelectionSet shellsOrFaces;
    // 是否要求所选构造结果闭合。
    // Whether the constructed result is required to be closed.
    std::optional<bool> requireClosed;
};
/**
 * @brief 指定体与壳的重建方法及空腔处理策略。
 * Specifies the rebuild action and void-handling policy for bodies and shells.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRBodyTopologyConfiguration
{
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRBodyTopologyActionChoice action = EMRBodyTopologyActionChoice::EMROrientExisting;
    EMRSelectionSet bodiesAndShells;
    std::optional<EMRVoidPolicyChoice> voidPolicy;
};
/**
 * @brief 指定体间去重或布尔操作、操作数顺序及距离容差。
 * Specifies inter-body deduplication or Boolean action, operand order, and distance tolerance.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRBodyRelationConfiguration
{
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRBodyRelationActionChoice action = EMRBodyRelationActionChoice::EMRDuplicateRoots;
    EMRSelectionSet bodies;
    std::vector<EMRSelectionReference> orderedOperands;
    // 本操作工作容差，采用模型长度；原数值语义由对应消费者保留。
    // Working tolerance in model length units; original numeric semantics are preserved by the consumer.
    std::optional<double> tolerance;
    std::optional<bool> geometricDuplicate;
};
/**
 * @brief 指定所选对象的共享拓扑处理方法。
 * Specifies the shared-topology processing action for selected objects.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRSharedTopologyConfiguration
{
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRSharedTopologyActionChoice action = EMRSharedTopologyActionChoice::EMRSeparateSharedBodyFaces;
    EMRSelectionSet selected;
};
/**
 * @brief 选择补面或拓扑重建操作，配置支撑、边界环及闭合和方向要求。
 * Selects a face-building or topology-construction action and configures supports, boundary cycles, closure, and orientation requirements.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRTopologyConstructionConfiguration
{
    // 本操作开关；为 false 时保留配置但不执行。
    // Enable switch for this operation; false retains configuration without executing.
    bool enabled = true;
    // 明确选择本次执行的操作。
    // Explicitly selects the action to execute.
    EMRTopologyConstructionActionChoice action = EMRTopologyConstructionActionChoice::EMRBuildFaces;
    std::vector<EMRSelectionReference> supports;
    std::vector<std::vector<EMRSelectionReference>> boundaryCycles;
    // 是否允许对应构造使用近似几何。
    // Whether geometric approximation is permitted during construction.
    bool allowApproximation = false;
    // 是否复制源对象后构造结果。
    // Whether to copy source objects before constructing the result.
    bool copySources = true;
    // 是否要求所选构造结果闭合。
    // Whether the constructed result is required to be closed.
    bool requireClosed = false;
    bool allowReorientation = false;
    std::optional<EMRVoidPolicyChoice> voidPolicy;
    std::optional<EMRRegionFillRuleChoice> fillRule;
    std::optional<EMRFaceTopologyConfiguration> faceTopology;
    std::optional<EMRShellTopologyConfiguration> shellTopology;
    std::optional<EMRBodyTopologyConfiguration> bodyTopology;
    std::optional<EMRBodyRelationConfiguration> bodyRelations;
    std::optional<EMRSharedTopologyConfiguration> sharedTopology;
};
/**
 * @brief 保存一个模块的显式操作配置；空操作列表表示不请求该模块的默认操作。
 * Holds explicit operation configurations for a module; an empty operation list requests no default operation for that module.
 * @author 大型电磁工业软件教育部重点实验室
 */
template <class Options>
struct EMRConfiguredModule
{
    bool enabled = true;
    std::vector<Options> operations;
};
/**
 * @brief 保存各模块当前配置；未设置的模块沿用所选模式的原配置，已设置的模块使用明确操作列表。
 * Holds per-module repair configurations; unset modules inherit the selected preset defaults while set modules use their explicit operation lists.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EMRRepairConfiguration
{
    // 文件业务项仅覆盖预设参数，完整接口操作仍由下列成员承载。
    // File policy items only override preset parameters; full API operations remain represented by the members below.
    std::optional<EMRRepairPolicy> policy;
    std::optional<EMRConfiguredModule<EMRModelPreparationConfiguration>> preparation;
    std::optional<EMRConfiguredModule<EMRTopologyCleanupConfiguration>> topologyCleanup;
    std::optional<EMRConfiguredModule<EMRGeometrySimplifyConfiguration>> geometrySimplify;
    std::optional<EMRConfiguredModule<EMRBoundaryStitchConfiguration>> connectivity;
    std::optional<EMRConfiguredModule<EMRGeometryRebuildConfiguration>> geometryRebuild;
    std::optional<EMRConfiguredModule<EMRPCurveRepairConfiguration>> parameterRepair;
    std::optional<EMRConfiguredModule<EMRTolerizationConfiguration>> tolerization;
    std::optional<EMRConfiguredModule<EMRIntersectionRepairConfiguration>> intersection;
    std::optional<EMRConfiguredModule<EMRFeatureRebuildConfiguration>> featureRebuild;
    std::optional<EMRConfiguredModule<EMRModelInspectionConfiguration>> inspection;
    std::optional<EMRConfiguredModule<EMRTopologyConstructionConfiguration>> topologyConstruction;
};

}

struct ModelRepairOptions {
    bool enableModelRepair_=true;
    // 是否导出模型修复后的 SAT 文件。
    // Whether to export the repaired model as a SAT file.
    bool exportRepairedModel_ = false;
    // 仅交付 BODY 模型根；为 false 时同时交付独立曲线、曲面等几何根，原始输入始终保留。
    // Deliver only BODY model roots; when false, standalone curve/surface geometric roots are also delivered while original inputs remain preserved.
    bool EMRBodyRootsOnly = false;
    // 修复预设：-1=自定义模块组合，1=稳定，2=增强，3=完整自动修复（默认不设尝试或时间上限）。
    // Repair preset: -1=custom module combination, 1=stable, 2=enhanced, 3=complete automatic repair (no attempt or time limit by default).
    int modelRepairPreset_ = 3;
    EMRPublic::EMRBudgets EMRLimits;
    // 各分类接口及自定义修复使用的分栏与细分配置。
    // Sectioned and detailed per-module configuration used by categorized APIs and custom repair.
    EMRPublic::EMRRepairConfiguration EMRConfiguration{EMRRepairPolicy{}};
};

// ---- 网格生成选项
// Mesh Generation Options (MeshGenerationOptions) ----
// 网格生成配置大类；子选项按 MeshGenerationOptions 成员顺序排列，总选项放在本类末尾。
// Top-level mesh generation options; sub-options follow MeshGenerationOptions member order, with the aggregate struct at the end.

// 网格尺寸选项：参考波长与所有绝对长度均使用模型坐标单位。
// Mesh sizing options: reference wavelength and all absolute lengths use model coordinate units.
struct MeshSizingOptions
{
    MeshSizingMode sizingMode_ = MeshSizingMode::Uniform;
    // 独立网格生成默认取 1 个模型单位；求解器可传入实际波长。
    // Defaults to 1 model unit for standalone meshing; solvers may supply the actual wavelength.
    double referenceWavelength_ = 1.0;

    // 基础参数：h0 = meshSizeFactor * referenceWavelength，h_min = minMeshSizeRatio * h0。
    // Basic parameters: h0 = meshSizeFactor * referenceWavelength, h_min = minMeshSizeRatio * h0.
    // 目标尺寸占参考波长的倍数。
    // Target mesh size as a multiple of reference wavelength.
    double meshSizeFactor_ = 0.3;
    // 自适应最小尺寸占 h0 的比例。
    // Adaptive minimum mesh size as a ratio of h0.
    double minMeshSizeRatio_ = 0.02;
    double curvatureAngleDegrees_ = 20.0;
    double sizeGrowthRate_ = 1.35;

    // 高级参数：Advanced 模式的采样间距为 samplingSpacingRatio * h0（独立于最小尺寸比例）；Uniform 模式直接使用 h0。
    // Advanced parameters: Advanced mode uses sampling spacing samplingSpacingRatio * h0 (independent of minMeshSizeRatio); Uniform mode uses h0 directly.
    double samplingSpacingRatio_ = 0.1;
    // 邻近尺寸计算系数，保留面内与三维邻近各自的算法语义。
    // Proximity sizing factor preserving both in-surface and 3D proximity algorithm semantics.
    double proximityFactor_ = 0.5;
    // 高曲率采样模式：0=关闭，1=欧式距离，2=黎曼距离。
    // High-curvature sampling mode: 0=off, 1=Euclidean distance, 2=Riemannian distance.
    int highCurvatureSamplingMode_ = 2;
    int enableAdaptiveFaceMesh = 0;
    int enableAdaptiveVolMesh = 0;
    int enableCurvatureAdaptation = 1;
    int enableProximityAdaptation = 1;
    int enableParallel = 1;
    // 插值模式：0=线性，1=自然邻近，2=Sibson 自然邻近。
    // Interpolation mode: 0=linear, 1=natural neighbor, 2=Sibson natural neighbor.
    int interpolationMode_ = 1;
    int enableTensorFusion_ = 1;
    int enableRegularization_ = 1;
    int enableVolumeP0RobustCDT_ = 1;

    /**
     * @brief 用参考波长乘以尺寸因子计算目标网格尺寸，两个参数及结果均须为有限正值。
     * Computes target mesh size by multiplying reference wavelength by mesh size factor; both inputs and the result must be finite and positive.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double GetTargetMeshSize() const
    {
        if (!std::isfinite(referenceWavelength_) || referenceWavelength_ <= 0.0 ||
            !std::isfinite(meshSizeFactor_) || meshSizeFactor_ <= 0.0)
            throw std::invalid_argument("referenceWavelength and meshSizeFactor must be finite and positive");
        const double size = referenceWavelength_ * meshSizeFactor_;
        if (!std::isfinite(size) || size <= 0.0)
            throw std::invalid_argument("target mesh size must be finite and positive");
        return size;
    }

    /**
     * @brief 将目标网格尺寸按最小尺寸比例缩放，返回允许的最小网格尺寸。
     * Scales target mesh size by the minimum mesh size ratio to return the allowed minimum mesh size.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double GetMinimumMeshSize() const
    {
        if (!std::isfinite(minMeshSizeRatio_) || minMeshSizeRatio_ <= 0.0 || minMeshSizeRatio_ > 1.0)
            throw std::invalid_argument("minMeshSizeRatio must be in (0, 1]");
        const double size = GetTargetMeshSize() * minMeshSizeRatio_;
        if (!std::isfinite(size) || size <= 0.0)
            throw std::invalid_argument("minimum mesh size must be finite and positive");
        return size;
    }

    /**
     * @brief 按采样间距比例缩放目标网格尺寸，得到实际采样间距。
     * Scales target mesh size by the sampling spacing ratio to obtain the actual sampling spacing.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double GetSamplingSpacing() const
    {
        if (!std::isfinite(samplingSpacingRatio_) || samplingSpacingRatio_ <= 0.0)
            throw std::invalid_argument("samplingSpacingRatio must be finite and positive");
        const double spacing = GetTargetMeshSize() * samplingSpacingRatio_;
        if (!std::isfinite(spacing) || spacing <= 0.0)
            throw std::invalid_argument("sampling spacing must be finite and positive");
        return spacing;
    }

    /**
     * @brief 设置目标网格尺寸。
     * Sets the target mesh size by updating meshSizeFactor_ from an absolute size.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetTargetMeshSize(double absoluteSize)
    {
        if (!std::isfinite(absoluteSize) || absoluteSize <= 0.0 ||
            !std::isfinite(referenceWavelength_) || referenceWavelength_ <= 0.0)
            throw std::invalid_argument("absolute mesh size and referenceWavelength must be finite and positive");
        const double factor = absoluteSize / referenceWavelength_;
        if (!std::isfinite(factor) || factor <= 0.0)
            throw std::invalid_argument("absolute mesh size cannot be represented as meshSizeFactor");
        meshSizeFactor_ = factor;
    }
};

// 线网格生成选项。
// 1D edge mesh generation options.
struct EdgeMeshGenerationOptions
{
    // 当前暂无独立参数，保留结构体以便与面/体网格配置保持一致。
    // Currently has no standalone parameters; struct is retained for consistency with surface and volume mesh configurations.
};

// 面网格生成选项。
// Surface mesh generation options.
struct SurfMeshGenerationOptions
{
    // 是否使用 Delaunay 三角剖分。
    // Whether to use Delaunay triangulation.
    bool useDelaunay_ = true;
    // 是否使用推进前沿法。
    // Whether to use the advancing-front method.
    bool useAdvancingFront_ = false;
};

// 体网格生成选项。
// Volume mesh generation options.
struct VolumMeshGenerationOptions
{
    // 体网格生成时是否使用壳变换进行边界恢复。
    // Whether to use shell transformations for boundary recovery during volume meshing.
    bool useShellTrans_ = true;
};

// 原始 SAT 中按 BODY、LUMP、SHELL、FACE 链表定位的面尺寸规则。
// Face sizing rule located via BODY, LUMP, SHELL, and FACE traversal indices in the original SAT model.
struct LocalFaceRefinement
{
    int bodyIndex = 0;
    int lumpIndex = 0;
    int shellIndex = 0;
    int faceIndex = 0;
    // 局部目标网格尺寸（模型长度单位）。
    // Local target mesh size in model length units.
    double targetSize = 0.0;
};

// 网格生成总选项。
// Aggregate mesh generation options.
struct MeshGenerationOptions
{
    // 显式指定的当前 EGFace 编号及周期等距变换映射。
    // Explicit current EGFace IDs and periodic isometries.
    std::vector<PeriodicFaceMatch> periodicFaceMatches_;
    // 局部面尺寸加密规则列表。
    // List of local face mesh refinement rules.
    std::vector<LocalFaceRefinement> localFaceRefinements_;
    // 网格尺寸选项。
    // Mesh sizing options.
    MeshSizingOptions meshSizingOptions_;
    // 是否生成线网格。
    // Whether to generate 1D edge meshes.
    bool enableEdgeMeshGeneration_ = true;
    // 线网格生成选项。
    // 1D edge mesh generation options.
    EdgeMeshGenerationOptions edgeMeshGenerationOptions_;
    // 是否生成面网格。
    // Whether to generate 2D surface meshes.
    bool enableSurfMeshGeneration_ = true;
    // 面网格生成选项。
    // Surface mesh generation options.
    SurfMeshGenerationOptions surfMeshGenerationOptions_;
    // 是否生成体网格。
    // Whether to generate 3D volume meshes.
    bool enableVolumMeshGeneration_ = true;
    // 体网格生成选项。
    // Volume mesh generation options.
    VolumMeshGenerationOptions volumMeshGenerationOptions_;
    // 是否在体网格生成后、体网格优化前执行动态网格更新。
    // Whether to run dynamic mesh updates after volume meshing and before volume mesh optimization.
    bool enableDynamicMeshGeneration_ = false;
};

// ---- 网格优化选项
// Mesh Optimization Options (MeshOptiOptions) ----
// 网格优化配置大类；子选项按 MeshOptiOptions 成员顺序组织，依赖的算法参数先于使用点定义。
// Top-level mesh optimization options; sub-options follow MeshOptiOptions member order with dependent algorithm parameters defined before use.

// 数值光顺算法参数。
// Numerical smoothing algorithm parameters.
// 以下参数仅作为算法内部默认值使用，不通过配置文件对外开放。
// The following parameters serve as internal algorithm defaults and are not exposed via configuration files.

// 线搜索相关参数。
// Line-search parameters.
struct LineSearchOptions
{
    // 线搜索方式，默认使用强条件线搜索标准实现（对应枚举 MORE_THUENTE）。
    // Line-search method; defaults to the standard strong-condition line-search implementation (MORE_THUENTE).
    LineSearchWay lineSearchWay_ = LineSearchWay::MORE_THUENTE;

    // 线搜索的最大迭代次数，设置为 0 表示不限制迭代次数。
    // Maximum line-search iterations; 0 means unlimited.
    int maxLineSearchIter_ = 10;
    // 强 Wolfe 条件中的第一个参数（充分下降系数），通常取 1e-4。
    // First parameter (sufficient decrease) of the strong Wolfe conditions, typically 1e-4.
    double strongWolfeC1_ = 1e-4;
    // 强 Wolfe 条件中的第二个参数（曲率条件系数），通常取 0.9。
    // Second parameter (curvature condition) of the strong Wolfe conditions, typically 0.9.
    double strongWolfeC2_ = 0.9;
    // 最小步长，防止步长过小。
    // Minimum step size to prevent overly small steps.
    double alphaMin_ = 1e-20;
    // 最大步长，防止步长过大。
    // Maximum step size to prevent overly large steps.
    double alphaMax_ = 1e+20;
};

// 梯度下降法相关参数。
// Gradient-descent optimization parameters.
struct GradientDescentOptions
{
    // 梯度范数阈值，满足 ||∇F(k)|| <= epsG_ 时停止迭代。
    // Gradient-norm threshold; stops iteration when ||grad F(k)|| <= epsG_.
    double epsG_ = 1e-8;
    // 函数值更新阈值，满足 |F(k+1)-F(k)| <= epsF_ * max{|F(k)|, |F(k+1)|, 1} 时停止迭代。
    // Objective-value change threshold; stops when |F(k+1)-F(k)| <= epsF_ * max{|F(k)|, |F(k+1)|, 1}.
    double epsF_ = 0.;
    // 变量更新阈值，满足 ||X(k+1)-X(k)|| <= epsX_ 时停止迭代。
    // Variable-step threshold; stops iteration when ||X(k+1)-X(k)|| <= epsX_.
    double epsX_ = 1e-8;
    // 最大迭代次数，设置为 0 表示不限制迭代次数。
    // Maximum iteration count; 0 means unlimited.
    int maxIter_ = 7;
    // 运行时按问题维数设置，不属于配置参数。
    // Set at runtime from problem dimensionality; not a user configuration parameter.
    int varNum_ = 0;

    // 线搜索相关参数。
    // Line-search parameters.
    LineSearchOptions lineSearchOpti_{};
};

// 共轭梯度法相关参数。
// Conjugate-gradient optimization parameters.
struct ConjugateGradientOptions
{
    // 共轭梯度法类型（0：FR 公式；1：PR 公式；2：PR+ 公式）。
    // Conjugate-gradient beta-update variant (0: FR, 1: PR, 2: PR+).
    int cgType_ = 2;

    // 梯度范数阈值，满足 ||∇F(k)|| <= epsG_ 时停止迭代。
    // Gradient-norm threshold; stops iteration when ||grad F(k)|| <= epsG_.
    double epsG_ = 1e-8;
    // 函数值更新阈值，满足 |F(k+1)-F(k)| <= epsF_ * max{|F(k)|, |F(k+1)|, 1} 时停止迭代。
    // Objective-value change threshold; stops when |F(k+1)-F(k)| <= epsF_ * max{|F(k)|, |F(k+1)|, 1}.
    double epsF_ = 0.;
    // 变量更新阈值，满足 ||X(k+1)-X(k)|| <= epsX_ 时停止迭代。
    // Variable-step threshold; stops iteration when ||X(k+1)-X(k)|| <= epsX_.
    double epsX_ = 1e-8;
    // 最大迭代次数，设置为 0 表示不限制迭代次数。
    // Maximum iteration count; 0 means unlimited.
    int maxIter_ = 7;
    // 运行时按问题维数设置，不属于配置参数。
    // Set at runtime from problem dimensionality; not a user configuration parameter.
    int varNum_ = 0;

    // 线搜索相关参数。
    // Line-search parameters.
    LineSearchOptions lineSearchOpti_{};
};

// 拟牛顿法相关参数。
// Quasi-Newton optimization parameters.
struct QuasiNewtonOptions
{
    // 拟牛顿法类型（0：BFGS；1：L-BFGS；2：SR1；3：DFP）。
    // Quasi-Newton method variant (0: BFGS, 1: L-BFGS, 2: SR1, 3: DFP).
    int qnType_ = 1;
    // 是否使用 B 作为近似海森矩阵（true 时需矩阵求逆但理论性质更佳，适用于变量数较少场景；false 时使用逆海森近似 H）。
    // Whether to maintain Hessian approximation B (true requires inversion but has stronger theoretical properties for small dimension; false maintains inverse Hessian approximation H).
    bool Bbased_ = true;
    // 数值稳定性相关的阈值。
    // Numerical stability threshold.
    double eps_ = 1e-10;

    // 梯度范数阈值，满足 ||∇F(k)|| <= epsG_ 时停止迭代。
    // Gradient-norm threshold; stops iteration when ||grad F(k)|| <= epsG_.
    double epsG_ = 1e-8;
    // 函数值更新阈值，满足 |F(k+1)-F(k)| <= epsF_ * max{|F(k)|, |F(k+1)|, 1} 时停止迭代。
    // Objective-value change threshold; stops when |F(k+1)-F(k)| <= epsF_ * max{|F(k)|, |F(k+1)|, 1}.
    double epsF_ = 0.;
    // 变量更新阈值，满足 ||X(k+1)-X(k)|| <= epsX_ 时停止迭代。
    // Variable-step threshold; stops iteration when ||X(k+1)-X(k)|| <= epsX_.
    double epsX_ = 1e-8;
    // 最大迭代次数，设置为 0 表示不限制迭代次数。
    // Maximum iteration count; 0 means unlimited.
    int maxIter_ = 7;
    // 运行时按问题维数设置，不属于配置参数。
    // Set at runtime from problem dimensionality; not a user configuration parameter.
    int varNum_ = 0;

    // L-BFGS 历史信息条数，运行时根据问题维数设置，不属于配置参数。
    // Number of L-BFGS history pairs, set at runtime from problem dimension; not a user configuration parameter.
    int m_ = 5;

    // 线搜索相关参数。
    // Line-search parameters.
    LineSearchOptions lineSearchOpti_{};
};

// 网格质量优化算法相关参数。
// Parameters for numerical mesh quality optimization algorithms.
struct MeshOptiAlgorithmOptions
{
    // 梯度下降法相关参数。
    // Gradient-descent optimization parameters.
    GradientDescentOptions gdOptions_{};
    // 共轭梯度法相关参数。
    // Conjugate-gradient optimization parameters.
    ConjugateGradientOptions cgOptions_{};
    // 拟牛顿法相关参数。
    // Quasi-Newton optimization parameters.
    QuasiNewtonOptions qnOptions_{};
};

// 面网格拓扑优化相关参数。
// Surface mesh topology optimization parameters.
struct SurfaceMeshTopologyOptimizationOptions
{
    // 劣质面网格质量阈值。
    // Quality threshold identifying poor surface triangles.
    double badFaceQuality_ = 0.9;
    // 质量改善判定阈值。
    // Minimum improvement tolerance required to accept a quality change.
    double qualityImproveTolerance_ = 1.0e-12;
};

// 面网格数值光顺相关参数。
// Surface mesh numerical smoothing parameters.
struct SurfaceMeshSmoothOptimizationOptions
{
    // 目标函数计算方式。
    // Objective-function aggregation method.
    CalculateWay calculateWay_ = CalculateWay::SUM;
    // p 范数的阶数 p。
    // Exponent p for p-norm objective aggregation.
    double p_ = 2.0;
    // 是否检查网格合法性（无翻转/退化）。
    // Whether to enforce mesh validity checks (no inverted or degenerate elements).
    bool meshLegality_ = true;
    // 是否使用对数屏障函数。
    // Whether to enable a logarithmic barrier penalty.
    bool useLogBarrier_ = false;
    // 对数屏障函数系数。
    // Logarithmic barrier weighting coefficient.
    double logBarrier_ = 0.2;

    // 数值光顺算法类型。
    // Numerical smoothing solver type.
    MeshSmoothType smoothType_ = MeshSmoothType::CG;
    // 数值光顺作用范围方式。
    // Numerical smoothing scope mode.
    MeshSmoothWay smoothWay_ = MeshSmoothWay::SIGLE_REGION;
    // 劣质面网格质量阈值。
    // Quality threshold identifying poor surface triangles.
    double badFaceQuality_ = 0.9;
    // 连续迭代次数。
    // Number of consecutive smoothing iterations.
    int ConsecuIterNum_ = 7;

    // 数值优化算法参数。
    // Numerical optimization solver parameters.
    MeshOptiAlgorithmOptions meshOptiAlgorithmOptions_{};
};

// 面网格 Laplacian 光顺相关参数。
// Surface mesh Laplacian smoothing parameters.
struct SurfaceMeshLaplacianSmoothOptions
{
    // 劣质面网格质量阈值。
    // Quality threshold identifying poor surface triangles.
    double badFaceQuality_ = 0.9;
    // 质量改善判定阈值。
    // Minimum improvement tolerance required to accept a quality change.
    double qualityImproveTolerance_ = 1.0e-12;
    // 每个搜索区间的二分搜索迭代次数。
    // Number of binary-search iterations per search interval.
    int binarySearchIterNum_ = 2;
};

// 面网格优化选项。
// Surface mesh optimization options.
struct SurfaceMeshOptimizationOptions
{
    // 面网格质量评价指标。
    // Surface mesh quality metric.
    MeshQualityMetric meshQualityMetric_ = MeshQualityMetric::ASPECT_RATIO;
    // 面网格质量目标函数列表（权重与函数对）。
    // Weighted surface mesh quality objective functions.
    std::vector<std::pair<double, MeshQualityFunc>> meshQualityFunc_ = {
        {1.0, MeshQualityFunc::ASPECT_RATIO_FUNC}};

    // 网格优化步骤的执行顺序与次数。
    // Ordered sequence and repetition of mesh optimization steps.
    std::vector<MeshOptiProcedureType> optiProcedure_ = {
        MeshOptiProcedureType::TOPOLOGY_OPTIMIZATION,
        MeshOptiProcedureType::SMOOTH_LAPLACIAN,
        MeshOptiProcedureType::TOPOLOGY_OPTIMIZATION,
        MeshOptiProcedureType::SMOOTH_LAPLACIAN};

    // 拓扑优化参数。
    // Topology optimization parameters.
    SurfaceMeshTopologyOptimizationOptions topologyOptimizationOptions_{};
    // 数值光顺参数。
    // Numerical smoothing optimization parameters.
    SurfaceMeshSmoothOptimizationOptions smoothOptimizationOptions_{};
    // Laplacian 光顺参数。
    // Laplacian smoothing parameters.
    SurfaceMeshLaplacianSmoothOptions laplacianSmoothOptions_{};
};

// 体网格薄元分解相关参数。
// Volume mesh sliver (thin-element) decomposition parameters.
struct VolumeMeshThinElementDecompositionOptions
{
    // 薄元识别质量阈值。
    // Quality threshold below which elements are classified as slivers.
    double minSliverRegionQuality_ = 1.0e-3;
};

// 体网格拓扑优化相关参数。
// Volume mesh topology optimization parameters.
struct VolumeMeshTopologyOptimizationOptions
{
    // 多面移除自适应扩张允许的最大面数。
    // Maximum face count for adaptive multi-face removal expansion.
    std::size_t maxAdaptiveMultiFaceCount_ = 10;
    // 边移除允许的最小环（ring）大小。
    // Minimum ring size allowed for edge removal.
    int minEdgeRemovalRingSize_ = 3;
    // 边移除允许的最大环（ring）大小。
    // Maximum ring size allowed for edge removal.
    int maxEdgeRemovalRingSize_ = 10;
    // 劣质网格单元质量阈值。
    // Quality threshold identifying poor volume elements.
    double badRegionQualityThreshold_ = 0.3;
    // LocalReconnection 是否采用首次改进即接受策略。
    // Whether LocalReconnection accepts the first improving candidate.
    bool useFirstImprovementCandidate_ = false;
    // EdgeRemoval 是否采用首次改进即接受策略。
    // Whether EdgeRemoval accepts the first improving candidate.
    bool edgeRemovalUseFirstImprovementCandidate_ = false;
};

// 体网格数值光顺相关参数。
// Volume mesh numerical smoothing parameters.
struct VolumeMeshSmoothOptimizationOptions
{
    // 目标函数计算方式。
    // Objective-function aggregation method.
    CalculateWay calculateWay_ = CalculateWay::SUM;
    // p 范数的阶数 p。
    // Exponent p for p-norm objective aggregation.
    double p_ = 2.0;
    // 是否检查网格合法性（无翻转/退化）。
    // Whether to enforce mesh validity checks (no inverted or degenerate elements).
    bool meshLegality_ = true;
    // 是否使用对数屏障函数。
    // Whether to enable a logarithmic barrier penalty.
    bool useLogBarrier_ = false;
    // 对数屏障函数系数。
    // Logarithmic barrier weighting coefficient.
    double logBarrier_ = 0.2;

    // 数值光顺算法类型。
    // Numerical smoothing solver type.
    MeshSmoothType smoothType_ = MeshSmoothType::CG;
    // 数值光顺作用范围方式。
    // Numerical smoothing scope mode.
    MeshSmoothWay smoothWay_ = MeshSmoothWay::SIGLE_REGION;
    // 劣质体网格质量阈值。
    // Quality threshold identifying poor tetrahedral elements.
    double badRegionQuality_ = 0.3;
    // 连续迭代次数。
    // Number of consecutive smoothing iterations.
    int ConsecuIterNum_ = 7;

    // 数值优化算法参数。
    // Numerical optimization solver parameters.
    MeshOptiAlgorithmOptions meshOptiAlgorithmOptions_{};
};

// 体网格 Laplacian 光顺相关参数。
// Volume mesh Laplacian smoothing parameters.
struct VolumeMeshLaplacianSmoothOptions
{
    // 劣质网格单元质量阈值。
    // Quality threshold identifying poor volume elements.
    double badRegionQuality_ = 0.3;
    // 退化体积判定阈值。
    // Tolerance for detecting degenerate element volume.
    double degenerateVolumeTolerance_ = 1.0e-12;
    // 质量改善判定阈值。
    // Minimum improvement tolerance required to accept a quality change.
    double qualityImproveTolerance_ = 1.0e-12;
    // 顶点移动距离判定阈值。
    // Minimum vertex displacement tolerance.
    double moveTolerance_ = 1.0e-12;
    // 每个搜索区间的二分搜索迭代次数。
    // Number of binary-search iterations per search interval.
    int binarySearchIterNum_ = 2;
};

// 体网格壳变换相关参数。
// Volume mesh shell-transformation parameters.
struct VolumeMeshShellTransformationOptions
{
    // 壳裙边允许的最小环（ring）大小。
    // Minimum shell skirt ring size allowed.
    int minShellRingSize_ = 3;
    // 壳裙边允许的最大环（ring）大小。
    // Maximum shell skirt ring size allowed.
    int maxShellRingSize_ = 10;
    // RecursiveST 允许的最大递归层数。
    // Maximum recursion depth allowed for RecursiveST.
    int maxRecursiveLevel_ = 5;
    // 劣质网格单元质量阈值。
    // Quality threshold identifying poor volume elements.
    double badRegionQualityThreshold_ = 0.3;
};

// 体网格优化选项。
// Volume mesh optimization options.
struct VolumeMeshOptimizationOptions
{
    // 体网格质量评价指标。
    // Volume mesh quality metric.
    MeshQualityMetric meshQualityMetric_ = MeshQualityMetric::ASPECT_RATIO;
    // 体网格质量目标函数列表（权重与函数对）。
    // Weighted volume mesh quality objective functions.
    std::vector<std::pair<double, MeshQualityFunc>> meshQualityFunc_ = {
        {1.0, MeshQualityFunc::ASPECT_RATIO_FUNC}};

    // 网格优化步骤的执行顺序与次数。
    // Ordered sequence and repetition of mesh optimization steps.
    std::vector<MeshOptiProcedureType> optiProcedure_ = {
        MeshOptiProcedureType::THIN_ELEMENT_DECOMPOSITION,
        MeshOptiProcedureType::TOPOLOGY_OPTIMIZATION,
        MeshOptiProcedureType::SMOOTH_LAPLACIAN,
        MeshOptiProcedureType::TOPOLOGY_OPTIMIZATION,
        MeshOptiProcedureType::SMOOTH_LAPLACIAN};

    // 薄元分解参数。
    // Thin-element (sliver) decomposition parameters.
    VolumeMeshThinElementDecompositionOptions thinElementDecompositionOptions_{};
    // 拓扑优化参数。
    // Topology optimization parameters.
    VolumeMeshTopologyOptimizationOptions topologyOptimizationOptions_{};
    // 数值光顺参数。
    // Numerical smoothing optimization parameters.
    VolumeMeshSmoothOptimizationOptions smoothOptimizationOptions_{};
    // Laplacian 光顺参数。
    // Laplacian smoothing parameters.
    VolumeMeshLaplacianSmoothOptions laplacianSmoothOptions_{};
    // 壳变换参数。
    // Shell-transformation parameters.
    VolumeMeshShellTransformationOptions shellTransformationOptions_{};
};

// 网格优化总选项。
// Aggregate mesh optimization options.
struct MeshOptiOptions
{
    // 是否启用面网格优化流程。
    // Whether to enable the surface mesh optimization pipeline.
    bool enableSurfaceMeshOptimization_ = true;
    // 是否启用体网格优化流程。
    // Whether to enable the volume mesh optimization pipeline.
    bool enableVolumeMeshOptimization_ = true;

    // 面网格优化参数。
    // Surface mesh optimization options.
    SurfaceMeshOptimizationOptions surfaceMeshOptimizationOptions_{};
    // 体网格优化参数。
    // Volume mesh optimization options.
    VolumeMeshOptimizationOptions volumeMeshOptimizationOptions_{};
};

// ---- 网格输入输出选项
// Mesh I/O Options (MeshIOOptions) ----
// 网格输入输出配置大类；格式子选项按 MeshIOOptions 成员顺序排列，总选项放在本类末尾。
// Top-level mesh I/O options; per-format sub-options follow MeshIOOptions member order, with the aggregate struct at the end.

// 网格 TetView 格式输入输出相关参数。
// TetView mesh format I/O options.
struct MeshTetViewIOOptions
{
    // 是否输出边文件。
    // Whether to export edge files.
    bool outEdge_ = false;
    // 是否输出面文件。
    // Whether to export face files.
    bool outFace_ = false;
    // 是否输出体文件。
    // Whether to export region (volume) files.
    bool outReg_ = true;
    // 是否输出整个网格。
    // Whether to export the complete mesh.
    bool wholeMesh_ = false;
};

// 网格 VTK 格式输入输出相关参数。
// VTK mesh format I/O options.
struct MeshVTKIOOptions
{
    // VTK 文件类型：true 表示使用 XML 格式（.vtu）；false 表示使用 Legacy 格式（.vtk）。
    // VTK file type: true for XML format (.vtu), false for Legacy format (.vtk).
    bool xml_ = true;
    // VTK 文件编码格式：true 表示使用二进制格式；false 表示使用 ASCII 格式。
    // VTK encoding: true for binary format, false for ASCII format.
    bool binary_ = true;

    // 网格输出元素与属性配置。
    // Mesh output element and attribute selections.
    // 输出的网格元素类型列表。
    // List of mesh entity types to export.
    std::vector<EMEntityClassType> meshEleOut_{EMEntityClassType::Vertex, EMEntityClassType::Face, EMEntityClassType::Region};
    MeshAttrList meshAttrOut_ =
        {
            // 顶点尺寸属性 (vertSize)。
            // Vertex size attribute (vertSize).
            {VertexAttrNames[0], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Vertex},
            // 顶点类型属性 (vertType)。
            // Vertex type attribute (vertType).
            {VertexAttrNames[1], MeshAttrDataType::Int, MeshAttrDim::SCALAR, EMEntityClassType::Vertex},
            // 四面体质量属性 (tetQuality)。
            // Tetrahedron quality attribute (tetQuality).
            {RegionAttrNames[0], MeshAttrDataType::Dbl, MeshAttrDim::SCALAR, EMEntityClassType::Region},
    };
};

// 网格 OBJ 格式输入输出相关参数。
// OBJ mesh format I/O options.
struct MeshOBJIOOptions
{
    // 是否输出顶点法向量。
    // Whether to export vertex normals.
    bool vertNormal_ = true;
    // 是否在顶点行附加输出尺寸 size（格式：v x y z size）。
    // Whether to append vertex size to vertex records (v x y z size).
    bool vertSize_ = false;
};

// 网格 STL 格式输入输出相关参数。
// STL mesh format I/O options.
struct MeshSTLIOOptions
{
    // bool faceNormal_ = true; // 预留注释：是否输出面法向量（STL 格式规范要求始终输出面法向量）。
    // Reserved (commented out): whether to export face normals (STL format always requires face normals).
    // STL 文件编码格式：true 表示使用二进制格式；false 表示使用 ASCII 格式。
    // STL encoding: true for binary format, false for ASCII format.
    bool binary_ = true;
};

// 网格 PLY 格式输入输出相关参数。
// PLY mesh format I/O options.
struct MeshPLYIOOptions
{
    // 仅支持 binary_little_endian 字节序。
    // Supports binary_little_endian byte order only.
    // 顶点属性仅限 float 或 double（读入后统一存为 double）。
    // Vertex properties may only be float or double (stored uniformly as double).
    // 面仅限三角面，索引类型仅限 int 或 uint（读入后统一存为 int）。
    // Faces are triangles only, with int or uint indices (stored uniformly as int).
    // 遇到非三角形面直接跳过。
    // Non-triangular faces are skipped directly.

    // 是否输出顶点法向量。
    // Whether to export vertex normals.
    bool vertNormal_ = true;
    // PLY 文件编码格式：true 表示使用二进制格式；false 表示使用 ASCII 格式。
    // PLY encoding: true for binary format, false for ASCII format.
    bool binary_ = true;
};

// 网格 OFF 格式输入输出相关参数。
// OFF mesh format I/O options.
struct MeshOFFIOOptions
{
    // 是否输出顶点法向量。
    // Whether to export vertex normals.
    bool vertNormal_ = false;
};

// 网格 MSH 格式输入输出相关参数。
// Gmsh MSH format I/O options.
struct MeshMSHIOOptions
{
    // MSH 文件版本号，支持 2（2.2）和 4（4.1）。
    // MSH format version; supports 2 (2.2) and 4 (4.1).
    int version_ = 2;
    // MSH 文件中的单元类型：4 表示四面体，2 表示三角形。
    // Element type in MSH files: 4 for tetrahedra, 2 for triangles.
    int eleType_ = 4;
    // bool binary_ = true; // 预留注释：MSH 编码格式（true 为二进制，false 为 ASCII；当前默认直接使用 ASCII）。
    // Reserved (commented out): MSH encoding (true for binary, false for ASCII; currently defaults directly to ASCII).
};

// 网格与 CAD 模型几何邻近度（Hausdorff / BBox）输出参数与结果。
// Output options and results for mesh-to-CAD geometric proximity (Hausdorff / bounding-box ratio).
struct MeshGeomProximityIOOptions
{
    // 是否在导出阶段输出 Hausdorff / BBox 报告。
    // Whether to emit the Hausdorff / bounding-box report during export.
    bool outHausBbox_ = false;
    // 当前结果是否有效（由计算工具填充）。
    // Whether the current proximity metrics are valid (populated by the evaluator).
    bool valid_ = false;

    // 采样点数量（当前实现采用表面网格顶点）。
    // Number of sample points (currently surface mesh vertices).
    int sampleCount_ = 0;

    // 模型包围盒对角线长度 (D_bbox)。
    // Model bounding-box diagonal length (D_bbox).
    double bboxDiag_ = 0.0;
    // 平均 Hausdorff 距离 (d_H^avg)。
    // Mean Hausdorff distance (d_H^avg).
    double hausAvg_ = 0.0;
    // 最大 Hausdorff 距离 (d_H^max)。
    // Maximum Hausdorff distance (d_H^max).
    double hausMax_ = 0.0;
    // 95% 分位 Hausdorff 距离 (d_H^P95)。
    // 95th-percentile Hausdorff distance (d_H^P95).
    double hausP95_ = 0.0;
    // 归一化平均 Hausdorff 距离 (d_H^avg
    // D_bbox)。 / Normalized mean Hausdorff distance (d_H^avg / D_bbox).
    double hausBboxAvg_ = 0.0;
    // 归一化最大 Hausdorff 距离 (d_H^max
    // D_bbox)。 / Normalized maximum Hausdorff distance (d_H^max / D_bbox).
    double hausBboxMax_ = 0.0;
    // 归一化 95% 分位 Hausdorff 距离 (d_H^P95
    // D_bbox)。 / Normalized 95th-percentile Hausdorff distance (d_H^P95 / D_bbox).
    double hausBboxP95_ = 0.0;
};

// 严格水密表面检查启用项配置：每个字段控制 StrictWatertightSurfaceStats 中对应统计项是否参与“通过”判定。
// Configuration of enabled strict watertight surface checks; each flag controls whether the corresponding StrictWatertightSurfaceStats metric gates pass/fail.
// 字段默认 true 表示启用对应判定（严格模式）；置 false 时跳过该项判定，但统计值仍会计算并记录到日志。
// Defaults to true (strict mode); setting false skips gating on that metric while still computing and logging its value.
// 顶点数、面数和唯一边数大于零为基础前提，不可关闭。
// Positive vertex, face, and unique-edge counts are mandatory preconditions and are not configurable.
struct StrictWatertightChecks
{
    // 是否要求边界边数量为 0。
    // Whether to require zero boundary edges.
    bool checkBoundaryEdge_ = true;
    // 是否要求非流形边数量为 0。
    // Whether to require zero non-manifold edges.
    bool checkNonManifoldEdge_ = true;
    // 是否要求非法面数量为 0。
    // Whether to require zero invalid faces.
    bool checkInvalidFace_ = true;
    // 是否要求退化面数量为 0。
    // Whether to require zero degenerate faces.
    bool checkDegenerateFace_ = true;
    // 是否要求未使用顶点数量为 0。
    // Whether to require zero unused vertices.
    bool checkUnusedVertex_ = true;
    // 是否要求重复面数量为 0。
    // Whether to require zero duplicate faces.
    bool checkDuplicateFace_ = true;
    // 是否要求法向不一致边数量为 0。
    // Whether to require zero edges with inconsistent face orientation.
    bool checkInconsistentOrientationEdge_ = true;
    // 是否要求非流形点数量为 0。
    // Whether to require zero non-manifold vertices.
    bool checkNonManifoldVertex_ = true;
    // 是否要求连通分量数量恰为 1。
    // Whether to require exactly one connected component.
    bool checkSingleConnectedComponent_ = true;
    // 是否要求额外分量面数量为 0。
    // Whether to require zero faces outside the largest connected component.
    bool checkExtraComponentFace_ = true;
    // 是否要求自交面片对数量为 0。
    // Whether to require zero self-intersecting triangle pairs.
    bool checkSelfIntersectionPair_ = true;
    // 是否要求重叠面片对数量为 0。
    // Whether to require zero overlapping coplanar triangle pairs.
    bool checkOverlappingFacePair_ = true;
};

// 网格输出总选项。
// Aggregate mesh I/O options.
struct MeshIOOptions
{
    // 输出网格目录或基路径。
    // Output mesh directory or base path.
    std::string meshPath_;
    // 输入/输出网格文件名（不含扩展名）。
    // Input/output mesh base filename (without extension).
    std::string meshName_;

    // 是否输出 TetView 格式文件。
    // Whether to export TetView format files.
    bool outTetview_ = false;
    // TetView 格式输入输出参数。
    // TetView format I/O parameters.
    MeshTetViewIOOptions tetviewOptions_;

    // 是否输出 VTK 格式文件。
    // Whether to export VTK format files.
    bool outVTK_ = true;
    // VTK 格式输入输出参数。
    // VTK format I/O parameters.
    MeshVTKIOOptions vtkOptions_;

    // 是否输出 OBJ 格式文件。
    // Whether to export OBJ format files.
    bool outOBJ_ = false;
    // OBJ 格式输入输出参数。
    // OBJ format I/O parameters.
    MeshOBJIOOptions objOptions_;

    // 是否输出 STL 格式文件。
    // Whether to export STL format files.
    bool outSTL_ = false;
    // STL 格式输入输出参数。
    // STL format I/O parameters.
    MeshSTLIOOptions stlOptions_;

    // 是否输出 PLY 格式文件。
    // Whether to export PLY format files.
    bool outPLY_ = false;
    // PLY 格式输入输出参数。
    // PLY format I/O parameters.
    MeshPLYIOOptions plyOptions_;

    // 是否输出 OFF 格式文件。
    // Whether to export OFF format files.
    bool outOFF_ = false;
    // OFF 格式输入输出参数。
    // OFF format I/O parameters.
    MeshOFFIOOptions offOptions_;

    // 是否输出 MSH 格式文件。
    // Whether to export MSH format files.
    bool outMSH_ = false;
    // MSH 格式输入输出参数。
    // MSH format I/O parameters.
    MeshMSHIOOptions mshOptions_;

    // 几何邻近度输出参数与结果。
    // Geometric proximity output options and results.
    MeshGeomProximityIOOptions geomProximityOptions_;
};

// ---- 日志文件选项
// Log File Options (LogFileOptions) ----
// 日志文件配置大类，无内部子选项。
// Top-level log file configuration category with no nested sub-options.

// 日志文件选项。
// Log file options.
struct LogFileOptions
{
    // 日志文件格式。
    // Log file format.
    LogFileFormat format_ = LogFileFormat::Text;
    // 日志文件“基路径”，后缀将按 format 自动替换为 .txt/.json/.logfmt。
    // Log file base path; extension is automatically replaced with .txt/.json/.logfmt according to format.
    std::string logPath_;
    // 日志文件名（不含路径与扩展名）。
    // Log base filename (without directory or extension).
    std::string logName_;
    // 是否覆盖已有文件（true=截断重写；false=追加）。
    // Whether to overwrite existing files (true=truncate, false=append).
    bool overwrite_ = true;
    // 是否在每次写入后立即刷新文件缓冲区。
    // Whether to flush the file buffer immediately after every write.
    bool flushEveryWrite_ = true;

    // 控制哪些字段包含在日志输出中。
    // Controls which fields are included in log output.
    // 是否包含时间戳。
    // Include timestamp.
    bool withTimeStamp_ = true;
    // 是否包含日志级别。
    // Include log level.
    bool withLevel_ = true;
    // 是否包含进程 ID。
    // Include process ID.
    bool withPid_ = false;
    // 是否包含线程 ID。
    // Include thread ID.
    bool withThreadId_ = false;
    // 是否包含线程名称（通过 SetThreadName 设置）。
    // Include thread name (configured via SetThreadName).
    bool withThreadName_ = false;
    // 应用名称。
    // Application name.
    bool withAppName_ = false;
    // 是否包含模块/类别。
    // Include module/category.
    bool withCategory_ = true;
    // 是否包含函数名。
    // Include function name.
    bool withFunction_ = true;
    // 是否包含日志消息。
    // Include log message.
    bool withMessage_ = true;
    // 额外字段（TXT：行末以 "k=v ..." 合并为一列；JSON：放入 extra 对象；logfmt：追加为若干 k=v）。
    // Extra fields (TXT: merged into a trailing "k=v ..." column; JSON: placed in extra object; logfmt: appended as k=v pairs).
    bool withExtras_ = true;

    // 时间格式选项。
    // Timestamp formatting options.
    // 是否使用 UTC 时间（否则使用本地时间）。
    // Use UTC time if true; otherwise use local time.
    bool useUtc_ = false;
    // 时间戳是否包含毫秒。
    // Whether timestamps include milliseconds.
    bool withMillis_ = true;
    // 时间戳格式模板（strftime 语法）。
    // Timestamp format pattern (strftime syntax).
    std::string timePattern_ = "%Y-%m-%d %H:%M:%S";

    // TXT 字段分隔符（仅 Text 格式生效）。
    // Field delimiter for TXT output (effective only in Text format).
    char textFieldSep_ = '\t';

    // 应用名称。
    // Application name.
    std::string appName_ = "TianShuMesh";

    // 日志级别阈值（含）：低于此级别的日志将被丢弃。
    // Minimum inclusive log level threshold; messages below this level are discarded.
    LogLevel minLevel_ = LogLevel::Trace;

    // 国际化语言设置（影响级别文本与 TXT 表头列名）。
    // Localization language (affects level labels and TXT header column names).
    LogFileLanguage language_ = LogFileLanguage::Chinese;

    // 控制台镜像输出选项。
    // Console mirroring options.
    // 是否将日志镜像输出到控制台。
    // Whether to mirror log output to the console.
    bool mirror2Console_ = false;
    // WARN/ERROR/FATAL 级别是否输出到 stderr（否则输出到 stdout）。
    // Whether WARN/ERROR/FATAL messages go to stderr (otherwise stdout).
    bool consoleErrors2Stderr_ = true;
};

// =============================== 检查与统计结果 ===============================
// =============================== Inspection and Statistics Results ===============================
// 这些结构体保存检查过程的输出结果，不直接控制流程开关。
// Result structs storing inspection outputs; they do not directly control pipeline switches.

// 严格水密表面网格检查统计信息。
// Statistics from strict watertight surface mesh inspection.
struct StrictWatertightSurfaceStats
{
    // 表面网格顶点总数。
    // Total number of surface mesh vertices.
    size_t vertexCount_ = 0;
    // 表面三角面总数。
    // Total number of surface mesh triangles.
    size_t faceCount_ = 0;
    // 由三角面提取出的唯一无向边数量。
    // Number of unique undirected edges extracted from triangles.
    size_t uniqueEdgeCount_ = 0;
    // 仅被一个三角面使用的边数量，非零表示存在孔洞或开放边界。
    // Number of edges incident to only one triangle; non-zero indicates holes or open boundaries.
    size_t boundaryEdgeCount_ = 0;
    // 被超过两个三角面使用的边数量，非零表示存在非流形边。
    // Number of edges shared by more than two triangles; non-zero indicates non-manifold edges.
    size_t nonManifoldEdgeCount_ = 0;
    // 顶点索引越界等非法三角面数量。
    // Number of invalid triangles (e.g., out-of-range vertex indices).
    size_t invalidFaceCount_ = 0;
    // 顶点重复或零面积等退化三角面数量。
    // Number of degenerate triangles (duplicate vertices or zero area).
    size_t degenerateFaceCount_ = 0;
    // 未被任何有效三角面使用的孤立顶点数量。
    // Number of isolated vertices not referenced by any valid triangle.
    size_t unusedVertexCount_ = 0;
    // 顶点集合完全相同的重复三角面数量。
    // Number of duplicate triangles sharing the exact same vertex set.
    size_t duplicateFaceCount_ = 0;
    // 共享边两侧三角面方向不相反的边数量，非零表示法向不一致。
    // Number of shared edges whose adjacent triangles do not traverse the edge in opposite directions; non-zero indicates inconsistent orientation.
    size_t inconsistentOrientationEdgeCount_ = 0;
    // 顶点邻域不是单一扇面的非流形点数量。
    // Number of non-manifold vertices whose one-ring neighborhood is not a single fan.
    size_t nonManifoldVertexCount_ = 0;
    // 通过共享边连接得到的有效面片连通分量数量。
    // Number of edge-connected components among valid surface triangles.
    size_t connectedComponentCount_ = 0;
    // 除最大连通分量外的有效三角面数量，非零表示存在多壳或内部悬空壳。
    // Number of valid triangles outside the largest connected component; non-zero indicates multiple shells or floating interior shells.
    size_t extraComponentFaceCount_ = 0;
    // 非相邻三角面发生几何穿插的面片对数量。
    // Number of non-adjacent triangle pairs exhibiting geometric self-intersection.
    size_t selfIntersectionPairCount_ = 0;
    // 非相邻三角面发生共面重叠的面片对数量。
    // Number of non-adjacent triangle pairs exhibiting coplanar overlap.
    size_t overlappingFacePairCount_ = 0;
};

// 表面网格边长统计信息。
// Surface mesh edge-length statistics.
struct SurfaceEdgeLengthStats
{
    // 由表面三角面提取出的唯一无向边数量。
    // Number of unique undirected edges extracted from surface triangles.
    size_t uniqueEdgeCount_ = 0;
    // 成功计算出正长度的边数量。
    // Number of edges with a valid positive computed length.
    size_t validEdgeLengthCount_ = 0;
    // 几何长度为 0 或无法计算正长度的边数量。
    // Number of edges with zero geometric length or invalid positive length.
    size_t zeroLengthEdgeCount_ = 0;
    // 有效边长最小值。
    // Minimum valid edge length.
    double minLength_ = 0.0;
    // 有效边长最大值。
    // Maximum valid edge length.
    double maxLength_ = 0.0;
    // 有效边长平均值。
    // Mean valid edge length.
    double avgLength_ = 0.0;
};

// 表面网格顶点密度统计信息。
// Surface mesh vertex density (sizing) statistics.
struct SurfaceDensityStats
{
    // 表面网格顶点总数。
    // Total number of surface mesh vertices.
    size_t vertexCount_ = 0;
    // 成功写入密度的顶点数量。
    // Number of vertices assigned a valid density value.
    size_t validVertexCount_ = 0;
    // 未参与任何有效边、无法计算密度的顶点数量。
    // Number of vertices incident to no valid edges for which density cannot be computed.
    size_t zeroIncidentVertexCount_ = 0;
    // 用于密度计算的唯一无向边数量。
    // Number of unique undirected edges used in density calculation.
    size_t uniqueEdgeCount_ = 0;
    // 基于边长均值计算密度时使用的缩放系数。
    // Scale factor applied to mean incident edge length when computing vertex density.
    double scale_ = 1.0;
    // 写入顶点密度的最小值。
    // Minimum assigned vertex density.
    double minSize_ = 0.0;
    // 写入顶点密度的最大值。
    // Maximum assigned vertex density.
    double maxSize_ = 0.0;
    // 写入顶点密度的平均值。
    // Mean assigned vertex density.
    double avgSize_ = 0.0;
};

/**
 * @brief 通过实体列表和 ACIS 体内的块、壳、面顺序定位原始面。
 * Locate an original face by entity list index and zero-based lump, shell, and face indices inside an ACIS body.
 * @author 大型电磁工业软件教育部重点实验室
 */
struct EModelFaceIndex
{
    // 体在原始实体列表中的零基索引。
    // Zero-based index of the body in the original entity list.
    unsigned int bodyIndex = 0;
    // 块在体中的零基索引。
    // Zero-based index of the lump in the body.
    int idLump = -1;
    // 壳在块中的零基索引。
    // Zero-based index of the shell in the lump.
    int idShell = -1;
    // 面在壳中的零基索引。
    // Zero-based index of the face in the shell.
    int idFace = -1;

    /**
     * @brief 默认选择首个实体，体内各级索引待填写。
     * Default-construct targeting the first entity with uninitialized body-level indices.
     * @author 大型电磁工业软件教育部重点实验室
     */
    EModelFaceIndex() = default;
};

#endif // TIANSHUMESH_COMMON_COMCONSTANTS_H_
