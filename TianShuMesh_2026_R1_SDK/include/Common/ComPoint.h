// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComPoint.h
 * @brief 空间三维点与二维参数点操作。
 * 3D spatial point and 2D parametric point operations.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMPOINT_H_
#define TIANSHUMESH_COMMON_COMPOINT_H_

#include "ComSupportExports.h"

#include <cmath>
#include <functional>

class ComVtr;
class ComToVtr;

// double 类型坐标量化键值，用于哈希表
// Quantized key for double-precision coordinates used in hash tables
struct QuantKey
{
    long long qx, qy, qz;
    /**
     * @brief 判断两个量化键的三个整数分量是否完全相等。
     * Checks whether all three quantized integer components of two keys are equal.
     * @author 大型电磁工业软件教育部重点实验室
     */
    bool operator==(const QuantKey &o) const
    {
        return qx == o.qx && qy == o.qy && qz == o.qz;
    }
};

// QuantKey 的哈希函数对象
// Hash functor for QuantKey
struct QuantKeyHasher
{
    /**
     * @brief 计算给定 QuantKey 的哈希值。
     * Computes the hash value for the given QuantKey.
     * @author 大型电磁工业软件教育部重点实验室
     */
    size_t operator()(const QuantKey &k) const noexcept
    {
        // 简单合并三个分量的哈希值
        // Combines the hashes of the three quantized components
        size_t h = std::hash<long long>{}(k.qx);
        h ^= std::hash<long long>{}(k.qy) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        h ^= std::hash<long long>{}(k.qz) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        return h;
    }
};

/**
 * @brief 将 double 坐标按步长 eps 量化到整数网格上。
 * Quantizes double-precision coordinates onto an integer grid with spacing eps.
 * @author 大型电磁工业软件教育部重点实验室
 */
inline QuantKey make_key(double x, double y, double z, double eps)
{
    return QuantKey{
        static_cast<long long>(std::llround(x / eps)),
        static_cast<long long>(std::llround(y / eps)),
        static_cast<long long>(std::llround(z / eps))};
}

class COMMON_SUPPORT_API ComPoint
{
public:
    /**
     * @brief 用给定的分量构造 ComPoint。
     * Constructs a ComPoint with the given coordinate components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint(const double &xValue = 0.0, const double &yValue = 0.0, const double &zValue = 0.0);

    /**
     * @brief 析构 ComPoint 对象。
     * Destroys the ComPoint object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ~ComPoint();

    /**
     * @brief 设置三维点每一个元素的值。
     * Sets all three coordinate components of the 3D point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetComPoint(const double &xValue, const double &yValue, const double &zValue);

    /**
     * @brief 获得三维点 X 方向的值。
     * Returns the X coordinate of the 3D point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getx() const { return value_[0]; };

    /**
     * @brief 获得三维点 Y 方向的值。
     * Returns the Y coordinate of the 3D point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Gety() const { return value_[1]; };

    /**
     * @brief 获得三维点 Z 方向的值。
     * Returns the Z coordinate of the 3D point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getz() const { return value_[2]; };

    /**
     * @brief 获得三维点 index 方向的值。
     * Returns the coordinate component at the specified axis index.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double GetValue(const int &index) const;

    /**
     * @brief 设置三维点 index 方向的值。
     * Sets the coordinate component at the specified axis index.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetValue(const int &index, const double &value);

    /**
     * @brief 重置三维点值为零。
     * Resets all coordinates of the 3D point to zero.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void ReSet();

    /**
     * @brief 归一化三维点。
     * Normalizes the 3D point coordinates to unit length.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void UnitComPoint();

    /**
     * @brief 三维点元素加上指定的 double 数值。
     * Adds the given double offsets to each coordinate of the 3D point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddComPoint(const double &xValue = 0.0, const double &yValue = 0.0, const double &zValue = 0.0);

    /**
     * @brief 三维点元素减去指定的 double 数值。
     * Subtracts the given double offsets from each coordinate of the 3D point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SubComPoint(const double &xValue = 0.0, const double &yValue = 0.0, const double &zValue = 0.0);

    /**
     * @brief 求三维点到零点（原点）的距离。
     * Computes the Euclidean distance from the 3D point to the origin.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double DistanceToOrigin();

    /**
     * @brief 求三维点到零点（原点）的距离的平方。
     * Computes the squared Euclidean distance from the 3D point to the origin.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double DistanceToOriginSquare();

    /**
     * @brief 三维点取反。
     * Negates all coordinates of the 3D point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void Negate();

    /**
     * @brief 加号（+）重载运算。
     * Overloaded addition operator (+).
     * @return 相加后的 ComPoint 三维点。
     * Resulting 3D point as ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint operator+(const ComPoint &rightValue) const;

    /**
     * @brief 减号（-）重载运算。
     * Overloaded subtraction operator (-).
     * @return 相减后的 ComPoint 三维点。
     * Resulting 3D point as ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint operator-(const ComPoint &rightValue) const;

    /**
     * @brief 乘号（*）重载运算，乘以 double 型数值。
     * Overloaded multiplication operator (*) scaling by a double value.
     * @return 缩放后的 ComPoint 三维点。
     * Scaled 3D point as ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint operator*(const double &rightValue) const;

    /**
     * @brief 除号（/）重载运算，除以 double 型数值。
     * Overloaded division operator (/) dividing by a double value.
     * @return 除法结果 ComPoint 三维点。
     * Resulting 3D point as ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint operator/(const double &rightValue) const;

    /**
     * @brief 复制 ComPoint 的分量值。
     * Copy-constructs a ComPoint by copying its coordinate components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint(const ComPoint &rightValue);

    /**
     * @brief 以传入对象的状态为当前 ComPoint 赋值。
     * Copy-assigns coordinates from another ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint &operator=(const ComPoint &rightValue);

    /**
     * @brief 重载相等比较运算符（==）。
     * Overloaded equality comparison operator (==).
     * @return 比较结果（非零表示相等，0 表示不等）。
     * Comparison result (non-zero if equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator==(const ComPoint &right) const;

    /**
     * @brief 逐分量精确比较两个点的三个坐标。
     * Performs exact component-wise equality comparison of all three coordinates.
     * @author 大型电磁工业软件教育部重点实验室
     */
    bool completEqual(const ComPoint &right) const;

    /**
     * @brief 重载不等比较运算符（!=）。
     * Overloaded inequality comparison operator (!=).
     * @return 比较结果（非零表示不等，0 表示相等）。
     * Comparison result (non-zero if not equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator!=(const ComPoint &right) const;

    /**
     * @brief 重载大于比较运算符（>）。
     * Overloaded greater-than comparison operator (>).
     * @return 比较结果（非零表示大于，0 表示不大于）。
     * Comparison result (non-zero if greater, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator>(const ComPoint &right) const;

    /**
     * @brief 重载小于比较运算符（<）。
     * Overloaded less-than comparison operator (<).
     * @return 比较结果（非零表示小于，0 表示不小于）。
     * Comparison result (non-zero if less, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator<(const ComPoint &right) const;

    /**
     * @brief 用给定的三维矢量构造 ComPoint。
     * Constructs a ComPoint explicitly from a 3D vector ComVtr.
     * @author 大型电磁工业软件教育部重点实验室
     */
    explicit ComPoint(const ComVtr &right);

    /**
     * @brief 以传入三维矢量的分量值为当前 ComPoint 赋值。
     * Assigns coordinates to this ComPoint from a 3D vector ComVtr.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint &operator=(const ComVtr &right);

    /**
     * @brief 三维叉乘运算。
     * Computes the 3D cross product.
     * @return 叉乘结果 ComPoint。
     * Resulting cross product as ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComPoint crossProduct(const ComPoint &right) const;

    /**
     * @brief 三维点乘运算。
     * Computes the 3D dot product.
     * @return double 型点乘结果。
     * Scalar dot product result as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double dotProduct(const ComPoint &right) const;

public:
    // 点三个方向上的坐标值
    // Point coordinates along the three axes (x, y, z)
    double value_[3];
};

class COMMON_SUPPORT_API ComToPoint
{
public:
    /**
     * @brief 用给定的分量构造 ComToPoint。
     * Constructs a ComToPoint with the given parametric coordinates.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint(const double &uValue = 0.0, const double &vValue = 0.0);

    /**
     * @brief 析构 ComToPoint 对象。
     * Destroys the ComToPoint object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ~ComToPoint();

    /**
     * @brief 设置参数点每一个元素的值。
     * Sets both parametric coordinate components (u, v).
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetComToPoint(const double &uValue, const double &vValue);

    /**
     * @brief 获得参数点 u 方向的值。
     * Returns the u-coordinate of the parametric point.
     * @return double 型坐标结果。
     * Coordinate value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getu() const;

    /**
     * @brief 获得参数点 v 方向的值。
     * Returns the v-coordinate of the parametric point.
     * @return double 型坐标结果。
     * Coordinate value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getv() const;

    /**
     * @brief 重置参数点值为零。
     * Resets both coordinates of the parametric point to zero.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void ReSet();

    /**
     * @brief 归一化参数点。
     * Normalizes the parametric point coordinates to unit length.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void UnitComToPoint();

    /**
     * @brief 参数点元素加上指定的 double 数值。
     * Adds the given double offsets to each coordinate of the parametric point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddComToPoint(const double &uValue = 0.0, const double &vValue = 0.0);

    /**
     * @brief 参数点元素减去指定的 double 数值。
     * Subtracts the given double offsets from each coordinate of the parametric point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SubComToPoint(const double &uValue = 0.0, const double &vValue = 0.0);

    /**
     * @brief 求参数点到零点（原点）的距离。
     * Computes the Euclidean distance from the parametric point to the origin.
     * @return double 型距离结果。
     * Distance value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double DistanceToOrigin();

    /**
     * @brief 求参数点到零点（原点）的距离的平方。
     * Computes the squared Euclidean distance from the parametric point to the origin.
     * @return double 型距离平方结果。
     * Squared distance value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double DistanceToOriginSquare();

    /**
     * @brief 参数点取反。
     * Negates both coordinates of the parametric point.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void Negate();

    /**
     * @brief 加号（+）重载运算。
     * Overloaded addition operator (+).
     * @return 相加后的 ComToPoint 对象。
     * Resulting parametric point as ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint operator+(const ComToPoint &rightValue) const;

    /**
     * @brief 减号（-）重载运算。
     * Overloaded subtraction operator (-).
     * @return 相减后的 ComToPoint 对象。
     * Resulting parametric point as ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint operator-(const ComToPoint &rightValue) const;

    /**
     * @brief 乘号（*）重载运算，乘以 double 型数值。
     * Overloaded multiplication operator (*) scaling by a double value.
     * @return 缩放后的 ComToPoint 对象。
     * Scaled parametric point as ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint operator*(const double &rightValue) const;

    /**
     * @brief 除号（/）重载运算，除以 double 型数值。
     * Overloaded division operator (/) dividing by a double value.
     * @return 除法结果 ComToPoint 对象。
     * Resulting parametric point as ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint operator/(const double &rightValue) const;

    /**
     * @brief 复制 ComToPoint 的分量值。
     * Copy-constructs a ComToPoint by copying its coordinate components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint(const ComToPoint &rightValue);

    /**
     * @brief 以传入对象的状态为当前 ComToPoint 赋值。
     * Copy-assigns coordinates from another ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint &operator=(const ComToPoint &rightValue);

    /**
     * @brief 重载相等比较运算符（==）。
     * Overloaded equality comparison operator (==).
     * @return 比较结果（非零表示相等，0 表示不等）。
     * Comparison result (non-zero if equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator==(const ComToPoint &right) const;

    /**
     * @brief 重载不等比较运算符（!=）。
     * Overloaded inequality comparison operator (!=).
     * @return 比较结果（非零表示不等，0 表示相等）。
     * Comparison result (non-zero if not equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator!=(const ComToPoint &right) const;

    /**
     * @brief 重载大于比较运算符（>）。
     * Overloaded greater-than comparison operator (>).
     * @return 比较结果（非零表示大于，0 表示不大于）。
     * Comparison result (non-zero if greater, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator>(const ComToPoint &right) const;

    /**
     * @brief 重载小于比较运算符（<）。
     * Overloaded less-than comparison operator (<).
     * @return 比较结果（非零表示小于，0 表示不小于）。
     * Comparison result (non-zero if less, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator<(const ComToPoint &right) const;

    /**
     * @brief 用给定的二维矢量构造 ComToPoint。
     * Constructs a ComToPoint explicitly from a 2D vector ComToVtr.
     * @author 大型电磁工业软件教育部重点实验室
     */
    explicit ComToPoint(const ComToVtr &right);

    /**
     * @brief 以传入二维矢量的分量值为当前 ComToPoint 赋值。
     * Assigns coordinates to this ComToPoint from a 2D vector ComToVtr.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint &operator=(const ComToVtr &right);

    /**
     * @brief 二维伪叉乘运算，用于判断两个向量的相对方向（顺时针或逆时针）及它们的平面面积关系。
     * Computes the 2D pseudo cross product to determine relative orientation (clockwise or counterclockwise) and signed planar area.
     * @return double 型标量叉乘结果。
     * Scalar pseudo cross product result as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double crossProduct(const ComToPoint &right) const;

    /**
     * @brief 二维点乘运算。
     * Computes the 2D dot product.
     * @return double 型点乘结果。
     * Scalar dot product result as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double dotProduct(const ComToPoint &right) const;

    /**
     * @brief 加号（+）重载运算，将参数点按二维矢量平移。
     * Overloaded addition operator (+) translating the parametric point by a 2D vector.
     * @return 平移后的 ComToPoint 对象。
     * Translated parametric point as ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToPoint operator+(const ComToVtr &rightValue) const;

public:
    double value_[2];
};

#endif // TIANSHUMESH_COMMON_COMPOINT_H_
