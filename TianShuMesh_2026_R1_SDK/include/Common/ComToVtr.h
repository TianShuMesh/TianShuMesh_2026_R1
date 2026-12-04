// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComToVtr.h
 * @brief 二维矢量操作。
 * 2D vector operations.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMTOVTR_H_
#define TIANSHUMESH_COMMON_COMTOVTR_H_

#include "ComSupportExports.h"

class ComToPoint;
class ComToTensor;

class COMMON_SUPPORT_API ComToVtr
{
public:
    /**
     * @brief 用给定的分量构造 ComToVtr。
     * Constructs a ComToVtr with the given u and v components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr(const double &uValue = 0.0, const double &vValue = 0.0);

    /**
     * @brief 析构 ComToVtr 对象。
     * Destroys the ComToVtr object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ~ComToVtr();

    /**
     * @brief 设置矢量每一个元素的值。
     * Sets both components (u, v) of the 2D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetComToVtr(const double &uValue, const double &vValue) { u_ = uValue, v_ = vValue; };

    /**
     * @brief 获得矢量 U 方向的值。
     * Returns the u component of the 2D vector.
     * @return double 型分量结果。
     * Component value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getu() const { return u_; };

    /**
     * @brief 获得矢量 V 方向的值。
     * Returns the v component of the 2D vector.
     * @return double 型分量结果。
     * Component value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getv() const { return v_; };

    /**
     * @brief 重置矢量值为零。
     * Resets both vector components to zero.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void ReSet();

    /**
     * @brief 归一化矢量。
     * Normalizes the 2D vector to unit length.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void UnitComToVtr();

    /**
     * @brief 矢量元素加上指定的 double 数值。
     * Adds the given double offsets to each component of the 2D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddComToVtr(const double &xValue = 0.0, const double &yValue = 0.0);

    /**
     * @brief 矢量元素减去指定的 double 数值。
     * Subtracts the given double offsets from each component of the 2D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SubComToVtr(const double &xValue = 0.0, const double &yValue = 0.0);

    /**
     * @brief 求矢量的模值。
     * Computes the Euclidean magnitude (length) of the 2D vector.
     * @return double 型模值结果。
     * Magnitude value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Magnitude();

    /**
     * @brief 求矢量的模值的平方。
     * Computes the squared Euclidean magnitude of the 2D vector.
     * @return double 型模值平方结果。
     * Squared magnitude value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double MagSquare();

    /**
     * @brief 矢量比例缩放。
     * Scales the 2D vector by a scalar factor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void Scale(const double &value = 1.0);

    /**
     * @brief 矢量取反。
     * Negates both components of the 2D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void Negate();

    /**
     * @brief 加号（+）重载运算。
     * Overloaded addition operator (+).
     * @return 相加后的 ComToVtr 矢量。
     * Resulting ComToVtr sum.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr operator+(const ComToVtr &rightValue) const;

    /**
     * @brief 减号（-）重载运算。
     * Overloaded subtraction operator (-).
     * @return 相减后的 ComToVtr 矢量。
     * Resulting ComToVtr difference.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr operator-(const ComToVtr &rightValue) const;

    /**
     * @brief 乘号（*）重载运算，二维矢量叉乘。
     * Overloaded multiplication operator (*) computing the 2D scalar cross product.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double operator*(const ComToVtr &rightValue) const;

    /**
     * @brief 乘号（*）重载运算，乘以 double 型数值。
     * Overloaded multiplication operator (*) scaling by a double scalar.
     * @return 缩放后的 ComToVtr 矢量。
     * Scaled ComToVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr operator*(const double &rightValue) const;

    /**
     * @brief 除号（/）重载运算，除以 double 型数值。
     * Overloaded division operator (/) dividing by a double scalar.
     * @return 除法结果 ComToVtr 矢量。
     * Resulting ComToVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr operator/(const double &rightValue) const;

    /**
     * @brief 复制 ComToVtr 的分量值。
     * Copy-constructs a ComToVtr by copying its components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr(const ComToVtr &rightValue);

    /**
     * @brief 以传入对象的状态为当前 ComToVtr 赋值。
     * Copy-assigns components from another ComToVtr.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr &operator=(const ComToVtr &rightValue);

    /**
     * @brief 重载相等比较运算符（==）。
     * Overloaded equality comparison operator (==).
     * @return 比较结果（非零表示相等，0 表示不等）。
     * Comparison result (non-zero if equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator==(const ComToVtr &right) const;

    /**
     * @brief 重载不等比较运算符（!=）。
     * Overloaded inequality comparison operator (!=).
     * @return 比较结果（非零表示不等，0 表示相等）。
     * Comparison result (non-zero if not equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator!=(const ComToVtr &right) const;

    /**
     * @brief 重载大于比较运算符（>）。
     * Overloaded greater-than comparison operator (>).
     * @return 比较结果（非零表示大于，0 表示不大于）。
     * Comparison result (non-zero if greater, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator>(const ComToVtr &right) const;

    /**
     * @brief 重载小于比较运算符（<）。
     * Overloaded less-than comparison operator (<).
     * @return 比较结果（非零表示小于，0 表示不小于）。
     * Comparison result (non-zero if less, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator<(const ComToVtr &right) const;

    /**
     * @brief 用给定的二维参数点构造 ComToVtr。
     * Constructs a ComToVtr explicitly from a 2D parametric point ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    explicit ComToVtr(const ComToPoint &rightValue);

    /**
     * @brief 以传入二维参数点的坐标分量为当前 ComToVtr 赋值。
     * Assigns components to this ComToVtr from a 2D parametric point ComToPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr &operator=(const ComToPoint &rightValue);

    /**
     * @brief 二维叉乘运算。
     * Computes the 2D scalar cross product.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double CrossProduct(const ComToVtr &right) const;

    /**
     * @brief 二维点乘运算。
     * Computes the 2D dot product.
     * @return double 型点乘结果。
     * Scalar dot product result as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double DotProduct(const ComToVtr &right) const;

    /**
     * @brief 向量外积。
     * Computes the outer product of two 2D vectors.
     * @return 两个向量的外积张量。
     * Resulting 2x2 outer-product tensor ComToTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor OuterProduct(const ComToVtr &right) const;

public:
    /**
     * @brief 二维矢量点乘友元函数。
     * Friend function computing the dot product of two 2D vectors.
     * @author 大型电磁工业软件教育部重点实验室
     */
    friend COMMON_SUPPORT_API double dotP(const ComToVtr &AComToVtr, const ComToVtr &BComToVtr);

private:
    // 二维矢量两个方向上的分量值
    // Vector components along the u and v directions
    double u_, v_;
};

/**
 * @brief 二维矢量点乘函数。
 * Computes the dot product of two 2D vectors.
 * @author 大型电磁工业软件教育部重点实验室
 */
COMMON_SUPPORT_API double dotP(const ComToVtr &AComToVtr, const ComToVtr &BComToVtr);

#endif // TIANSHUMESH_COMMON_COMTOVTR_H_
