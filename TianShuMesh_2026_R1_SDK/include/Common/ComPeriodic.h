// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComPeriodic.h
 * @brief 定义 PeriodicTransform、PeriodicFaceMatch、PeriodicStage 等周期性网格数据结构，供公共网格算法使用。
 * Defines periodic meshing data structures including PeriodicTransform, PeriodicFaceMatch, and PeriodicStage for common meshing algorithms.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMPERIODIC_H_
#define TIANSHUMESH_COMMON_COMPERIODIC_H_

#include "ComPoint.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

// 坐标视为列向量，x_slave = Q * x_master + t，Q 按行存储。
// Coordinates are treated as column vectors with x_slave = Q * x_master + t, where Q is stored in row-major order.
// 坐标、平移量和 absoluteTolerance 均采用模型的长度单位。
// Coordinates, translation vectors, and absoluteTolerance are all expressed in model length units.
struct PeriodicTransform
{
    std::array<double, 9> Q{{1, 0, 0, 0, 1, 0, 0, 0, 1}};
    std::array<double, 3> t{{0, 0, 0}};

    /**
     * @brief 构造平移变换；输入必须有限，平移量必须可表示。
     * Constructs a translation transform; input components must be finite and representable.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static PeriodicTransform Translation(const std::array<double, 3> &displacement)
    {
        PeriodicTransform result;
        result.t = displacement;
        if (!result.IsIsometry())
            throw std::invalid_argument("Periodic translation requires finite model-length components.");
        return result;
    }

    /**
     * @brief 构造绕经过 point、方向为 axis 的轴旋转 radians 弧度的周期变换。
     * Constructs a periodic rotation transform of radians around the axis passing through point in direction axis.
     * @details 旋转方向遵循右手定则。
     * Rotation direction follows the right-hand rule.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static PeriodicTransform Rotation(const std::array<double, 3> &axis, double radians,
                                      const std::array<double, 3> &point = {{0, 0, 0}})
    {
        const auto direction = UnitDirection(axis);
        if (!std::isfinite(radians))
            throw std::invalid_argument("Periodic rotation requires a finite angle in radians.");
        const double cosine = std::cos(radians), sine = std::sin(radians);
        const double halfSine = std::sin(0.5 * radians);
        const double oneMinusCosine = 2.0 * halfSine * halfSine;
        PeriodicTransform result;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                result.Q[3 * i + j] = (i == j ? cosine : 0.0) + oneMinusCosine * direction[i] * direction[j];
        result.Q[1] -= sine * direction[2]; result.Q[2] += sine * direction[1];
        result.Q[3] += sine * direction[2]; result.Q[5] -= sine * direction[0];
        result.Q[6] -= sine * direction[1]; result.Q[7] += sine * direction[0];
        return AboutPoint(result, point);
    }

    /**
     * @brief 构造关于经过 point、法向为 normal 的平面的镜像变换。
     * Constructs a periodic reflection transform across the plane passing through point with normal vector normal.
     * @details 法向量无须归一化。
     * The normal vector does not need to be normalized.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static PeriodicTransform Reflection(const std::array<double, 3> &normal,
                                        const std::array<double, 3> &point = {{0, 0, 0}})
    {
        const auto direction = UnitDirection(normal);
        PeriodicTransform result;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                result.Q[3 * i + j] = (i == j ? 1.0 : 0.0) - 2.0 * direction[i] * direction[j];
        return AboutPoint(result, point);
    }

    /**
     * @brief 返回点 p 经周期变换 Qp + t 后的坐标。
     * Returns the coordinates of point p after applying the periodic transform Q * p + t.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint Apply(const ComPoint &p) const
    {
        const double x[3] = {p.Getx(), p.Gety(), p.Getz()};
        double y[3] = {t[0], t[1], t[2]};
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                y[i] += Q[3 * i + j] * x[j];
        return ComPoint(y[0], y[1], y[2]);
    }

    /**
     * @brief 返回周期刚体变换的逆变换，包含逆平移。
     * Returns the inverse of this periodic rigid transform, including the inverse translation.
     * @author 大型电磁工业软件教育部重点实验室
     */
    PeriodicTransform Inverse() const
    {
        PeriodicTransform inverse;
        for (int i = 0; i < 3; ++i)
        {
            inverse.t[i] = 0.0;
            for (int j = 0; j < 3; ++j)
            {
                inverse.Q[3 * i + j] = Q[3 * j + i];
                inverse.t[i] -= Q[3 * j + i] * t[j];
            }
        }
        return inverse;
    }

    /**
     * @brief 组合两个周期变换，先施加 after，再施加当前变换。
     * Composes two periodic transforms, applying after first and then this transform.
     * @details 按原值组合调用方提供的变换，保留输入的正交误差。
     * Composes caller-supplied transforms verbatim, preserving any orthogonality error from the inputs.
     * @author 大型电磁工业软件教育部重点实验室
     */
    PeriodicTransform Compose(const PeriodicTransform &after) const
    {
        PeriodicTransform result;
        const ComPoint translation = Apply(ComPoint(after.t[0], after.t[1], after.t[2]));
        result.t = {{translation.Getx(), translation.Gety(), translation.Getz()}};
        result.Q.fill(0.0);
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 3; ++k)
                    result.Q[3 * i + j] += Q[3 * i + k] * after.Q[3 * k + j];
        return result;
    }

    /**
     * @brief 计算周期变换线性部分 Q 的行列式。
     * Computes the determinant of the linear part Q of the periodic transform.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Determinant() const
    {
        return Q[0] * (Q[4] * Q[8] - Q[5] * Q[7]) -
               Q[1] * (Q[3] * Q[8] - Q[5] * Q[6]) +
               Q[2] * (Q[3] * Q[7] - Q[4] * Q[6]);
    }

    /**
     * @brief 检查变换是否保持距离（正交且各分量有限）。
     * Checks whether the transform preserves distances (orthogonal with finite components).
     * @author 大型电磁工业软件教育部重点实验室
     */
    bool IsIsometry() const
    {
        // 无量纲，独立于 CAD 几何容差
        // Dimensionless tolerance independent of CAD geometric tolerance
        constexpr double matrixTolerance = 1.0e-10;
        for (double value : Q) if (!std::isfinite(value)) return false;
        for (double value : t) if (!std::isfinite(value)) return false;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
            {
                double dot = 0.0;
                for (int k = 0; k < 3; ++k) dot += Q[3 * k + i] * Q[3 * k + j];
                if (!std::isfinite(dot) || std::abs(dot - (i == j ? 1.0 : 0.0)) > matrixTolerance)
                    return false;
            }
        return std::abs(std::abs(Determinant()) - 1.0) <= matrixTolerance;
    }

private:
    /**
     * @brief 校验方向向量并返回其单位向量。
     * Validates a direction vector and returns its unit vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static std::array<double, 3> UnitDirection(const std::array<double, 3> &direction)
    {
        for (double value : direction)
            if (!std::isfinite(value))
                throw std::invalid_argument("Periodic axis/normal requires finite components.");
        const double scale = std::fmax(std::fmax(std::abs(direction[0]), std::abs(direction[1])), std::abs(direction[2]));
        if (scale == 0.0)
            throw std::invalid_argument("Periodic axis/normal must be nonzero.");
        std::array<double, 3> unit{{direction[0] / scale, direction[1] / scale, direction[2] / scale}};
        const double length = std::hypot(unit[0], unit[1], unit[2]);
        for (double &value : unit) value /= length;
        return unit;
    }

    /**
     * @brief 调整给定变换的平移量，使 point 成为不动点。
     * Adjusts the translation of the given transform so that point becomes a fixed point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static PeriodicTransform AboutPoint(PeriodicTransform result, const std::array<double, 3> &point)
    {
        for (double value : point)
            if (!std::isfinite(value))
                throw std::invalid_argument("Periodic axis/plane point requires finite model-length coordinates.");
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                result.t[i] += ((i == j ? 1.0 : 0.0) - result.Q[3 * i + j]) * point[j];
        if (!result.IsIsometry())
            throw std::invalid_argument("Periodic transform cannot be represented by finite Q,t.");
        return result;
    }
};

struct PeriodicFaceMatch
{
    // 当前修复后或非流形 EModel 的 EGFace ID
    // Current repaired or non-manifold EModel EGFace ID
    int masterFaceID = -1;
    int slaveFaceID = -1;
    PeriodicTransform transform;
    // 必须为有限的正绝对长度容差
    // Required finite positive absolute length tolerance
    double absoluteTolerance = 0.0;
};

enum class PeriodicStage { Input, Resolve, Geometry, Constraints, Edges, Surfaces, Volume, Postprocess, Query, Export };
enum class PeriodicErrorCode
{
    InvalidInput, InvalidEntity, AmbiguousTopology, GeometryMismatch, ConstraintConflict,
    Unsupported, MissingMeshEntity, InvalidConnectivity, InvalidOrientation, StaleResult, GenerationFailed, IoFailure
};

struct PeriodicMeshError
{
    // 从零开始的请求索引；-1 表示整个请求集合
    // Zero-based request index; -1 means the entire request set
    int pairIndex = -1;
    PeriodicStage stage = PeriodicStage::Input;
    PeriodicErrorCode code = PeriodicErrorCode::InvalidInput;
    // 实体维度：0=CAD 顶点，1=CAD 边，2=CAD 面
    // Entity dimension: 0=CAD vertex, 1=CAD edge, 2=CAD face
    int entityDimension = -1;
    int masterEntityID = -1;
    int slaveEntityID = -1;
    int meshEntityID = -1;
    double measuredError = 0.0;
    double allowedError = 0.0;
    bool hasMeasuredError = false;
    bool meshMayHaveChanged = false;
    std::string reason;
};

class PeriodicMeshException : public std::runtime_error
{
public:
    /**
     * @brief 用错误记录 error 初始化 PeriodicMeshException。
     * Constructs a PeriodicMeshException from the given error record.
     * @author 大型电磁工业软件教育部重点实验室
     */
    explicit PeriodicMeshException(const PeriodicMeshError &error)
        : std::runtime_error(error.reason), error_(error) {}

    /**
     * @brief 返回存储的周期网格错误记录 @c error_。
     * Returns the stored periodic mesh error record @c error_.
     * @author 大型电磁工业软件教育部重点实验室
     */
    const PeriodicMeshError &Error() const { return error_; }
private:
    PeriodicMeshError error_;
};

struct PeriodicNodeMatch
{
    int masterVertexID = -1;
    int slaveVertexID = -1;
};

struct PeriodicTriangleMatch
{
    int masterTriangleID = -1;
    int slaveTriangleID = -1;
    // 记录主三角形各顶点槽位对应的从三角形槽位。
    // Records the slave triangle vertex slot corresponding to each master triangle vertex slot.
    std::array<int, 3> slaveSlotForMaster{{0, 1, 2}};
};

struct PeriodicMeshMap
{
    int pairIndex = -1;
    int masterFaceID = -1;
    int slaveFaceID = -1;
    // 主体域 ID；薄片模型为 -1
    // Master region ID; -1 for a sheet body
    int masterRegionID = -1;
    int slaveRegionID = -1;
    PeriodicTransform transform;
    double absoluteTolerance = 0.0;
    // 这些索引从当前原始顶点和面数组的零位开始（见 EMeshGetRawVertexAt）。
    // These indices are zero-based into the current raw vertex and face arrays (see EMeshGetRawVertexAt).
    // 并非 EMEntity::entityID（CAD 分类编号）、全实体快照 ID 或文件 ID。
    // NOT EMEntity::entityID (CAD classification), all-entity snapshot IDs, or file IDs.
    std::vector<PeriodicNodeMatch> nodes;
    std::vector<PeriodicTriangleMatch> triangles;
    // 进程内局部 EMesh 生命周期令牌；不得跨网格复用
    // Process-local EMesh lifetime token; never reuse across meshes
    std::uint64_t meshInstanceID = 0;
    std::uint64_t meshRevision = 0;
    double maxCoordinateError = 0.0;
    double maxGeometryError = 0.0;
    std::size_t geometrySamples = 0;
    bool valid = false;
    bool volumeBoundaryVerified = false;
    // 仅表示采样数值覆盖验证，并非严格几何全等证明
    // Indicates numerical sampling coverage rather than a formal congruence proof
    bool sampledGeometryValidation = true;
};

#endif // TIANSHUMESH_COMMON_COMPERIODIC_H_
