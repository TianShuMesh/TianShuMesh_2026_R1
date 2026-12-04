// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComPeriodicPlan.h
 * @brief 定义 PeriodicEntityRelation、PeriodicResolvedPair、PeriodicGeometryPlan 及周期几何规划辅助接口。
 * Defines PeriodicEntityRelation, PeriodicResolvedPair, PeriodicGeometryPlan, and helper interfaces for periodic geometry planning.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMPERIODICPLAN_H_
#define TIANSHUMESH_COMMON_COMPERIODICPLAN_H_

#include "ComPeriodic.h"
#include <algorithm>
#include <map>

// 仅包含值类型的生成器契约，禁止任何 CAD 指针从解析器逸出。
// Value-only generator contract; no CAD pointers escape the resolver.
struct PeriodicEntityRelation
{
    int masterID = -1;
    int slaveID = -1;
    // 边参数方向是否反向
    // Whether the edge parameter direction is reversed
    bool reversed = false;
};

struct PeriodicResolvedPair
{
    PeriodicFaceMatch request;
    int masterRegionID = -1;
    int slaveRegionID = -1;
    std::vector<PeriodicEntityRelation> vertices;
    std::vector<PeriodicEntityRelation> edges;
    double maxGeometryError = 0.0;
    std::size_t geometrySamples = 0;
};

struct PeriodicEntityPath
{
    int representativeID = -1;
    // 从代表实体到映射键实体的变换
    // Transform from the representative entity to the map key entity
    PeriodicTransform transform;
    bool reversed = false;
    // 整个等价类中最严格的容差
    // Strictest tolerance over the entire equivalence class
    double tolerance = 0.0;
    int pairIndex = -1;
};

struct PeriodicGeometryPlan
{
    std::vector<PeriodicResolvedPair> pairs;
    std::map<int, PeriodicEntityPath> vertices;
    std::map<int, PeriodicEntityPath> edges;
    std::map<int, PeriodicEntityPath> faces;
    // 按参数递增顺序排列的边端点，而非 ACIS 枚举顺序
    // Increasing-parameter edge endpoints, not ACIS enumeration order
    std::map<int, std::array<int, 2>> edgeEndpoints;
    std::map<int, ComPoint> vertexPoints;
    // 所属 CFACE 法向相对于有向 FACE 法向的符号；薄片使用 +1
    // Sign of the owning CFACE normal relative to the oriented FACE; sheets use +1
    std::map<int, int> faceNormalSigns;
    // 相邻 CAD 面 -> 受保护边 -> 共边重数
    // Adjacent CAD face -> protected edge -> coedge multiplicity
    std::map<int, std::map<int,int>> boundaryUses;
};

namespace PeriodicDetail {
#ifdef TISINTERNAL
/**
 * @brief 在相邻周期分支中选择使共边两个端点最接近裁剪参数范围的位移。
 * Selects the adjacent periodic branch shift that brings both coedge endpoints closest to the trimmed parameter bounds.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline double SurfaceChartShift(const std::array<double, 2> &endpoints, const std::array<double, 2> &bounds, double period)
{
    // 零端点也有参数误差，保留原有相对容差并补足周期尺度的下限。
    // Zero endpoints also exhibit parameter error; keep the original relative tolerance and add a period-scaled lower bound.
    const double periodTolerance = std::abs(period) * 1.0e-10;
    const double lower = bounds[0] - (std::max)(std::abs(bounds[0]) * 1.0e-3, periodTolerance);
    const double upper = bounds[1] + (std::max)(std::abs(bounds[1]) * 1.0e-3, periodTolerance);
    const auto distance = [&](double shift) {
        return (std::max)({0.0, lower - (endpoints[0] + shift), lower - (endpoints[1] + shift),
                          endpoints[0] + shift - upper, endpoints[1] + shift - upper});
    };
    // 共边两端必须采用同一周期分支；维持已处于最佳分支的原始坐标。
    // Both coedge endpoints must share the same periodic branch; keep original coordinates when already on the optimal branch.
    const double original = distance(0.0);
    if (original == 0.0)
        return 0.0;
    const double positive = distance(period), negative = distance(-period);
    if (positive < original && positive < negative)
        return period;
    if (negative < original && negative < positive)
        return -period;
    return 0.0;
}

/**
 * @brief 为已确认共享同一 CAD 角点的闭环选择周期分支，保留同一缝边的两个图像。
 * Selects periodic branches for a closed loop confirmed to share the same CAD corner vertices, preserving both images of a seam edge.
 * @return 各共边的整周期位移；出现不满足衔接容差的周期位移、存在更合适的裁剪图分支或首尾跨过半周期时返回空数组。
 * Integer-period shifts for each coedge; returns an empty vector if a shift violates join tolerance, a better chart branch exists, or the loop closure crosses half a period.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline std::vector<double> AlignClosedSurfaceChart(const std::vector<std::array<double, 2>> &coedges,
                                                    const std::array<double, 2> &bounds, double period)
{
    if (coedges.empty() || !(period > 0.0) || !std::isfinite(period))
        return {};
    // 共角由拓扑确认，采用与裁剪图区间相同的相对参数容差。
    // Shared corners are confirmed topologically; use the same relative parameter tolerance as the trimmed chart interval.
    const double joinTolerance = period * 1.0e-3;
    std::vector<double> shifts(coedges.size());
    for (size_t i = 1; i < coedges.size(); ++i)
    {
        const double gap = (coedges[i - 1][1] + shifts[i - 1]) - coedges[i][0];
        const double shift = std::round(gap / period) * period;
        if (!std::isfinite(shift) || (shift != 0.0 && std::abs(gap - shift) > joinTolerance))
            return {};
        if (shift != 0.0 && SurfaceChartShift({coedges[i][0] + shift, coedges[i][1] + shift}, bounds, period) != 0.0)
            return {};
        shifts[i] = shift;
    }
    if (std::abs(coedges.back()[1] + shifts.back() - coedges.front()[0]) > period * 0.5)
        return {};
    return shifts;
}

/**
 * @brief 根据全局面尺寸策略的查询结果和模式返回周期配对的拒绝原因，允许生成时返回空指针。
 * Returns the rejection reason for periodic pairing based on global surface sizing policy presence and mode, or nullptr when allowed.
 * @details 均匀模式下各配对成员共用同一标量尺寸上限，两侧取最小值仍为该上限；合并非均匀或张量尺寸场还需要将尺寸场拉回到同一坐标系。
 * Under uniform mode all paired members share the same scalar size bound so taking the minimum across sides preserves that bound; merging nonuniform or tensor size fields requires pulling the size field back into a common coordinate frame.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline const char *UniformSizingRejection(bool hasGlobalPolicy, bool uniformMode)
{
    if (!hasGlobalPolicy || !uniformMode)
        return "Nonuniform/local/anisotropic periodic sizing";
    return nullptr;
}
#endif

/**
 * @brief 判断三维点的三个坐标分量是否均为有限数值（`std::isfinite`）。
 * Checks whether all three coordinate components of a 3D point are finite (`std::isfinite`).
 * @author 大型电磁工业软件教育部重点实验室
 */
inline bool Finite(const ComPoint &p)
{
    return std::isfinite(p.Getx()) && std::isfinite(p.Gety()) && std::isfinite(p.Getz());
}

/**
 * @brief 获取两个三维点之间的欧氏距离。
 * Computes the Euclidean distance between two 3D points.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline double Distance(const ComPoint &a, const ComPoint &b)
{
    return std::hypot(a.Getx() - b.Getx(), a.Gety() - b.Gety(), a.Getz() - b.Getz());
}

/**
 * @brief 用给定阶段、原因及错误码构造周期网格错误记录。
 * Constructs a PeriodicMeshError record with the specified stage, reason, and error code.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline PeriodicMeshError Error(PeriodicStage stage, const std::string &reason,
                               PeriodicErrorCode code = PeriodicErrorCode::GenerationFailed)
{
    PeriodicMeshError error;
    error.stage = stage;
    error.code = code;
    error.reason = reason;
    return error;
}
} // namespace PeriodicDetail

#endif // TIANSHUMESH_COMMON_COMPERIODICPLAN_H_
