// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComVtr.h
 * @brief 三维矢量操作。
 * 3D vector operations.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMVTR_H_
#define TIANSHUMESH_COMMON_COMVTR_H_

#include "ComSupportExports.h"

class ComPoint;
class ComTensor;

class COMMON_SUPPORT_API ComVtr
{
public:
    /**
     * @brief 用给定的分量构造 ComVtr。
     * Constructs a ComVtr with the given x, y, and z components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr(const double &xValue = 0.0, const double &yValue = 0.0, const double &zValue = 0.0);

    /**
     * @brief 析构 ComVtr 对象。
     * Destroys the ComVtr object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ~ComVtr();

    /**
     * @brief 设置矢量每一个元素的值。
     * Sets all three components (x, y, z) of the 3D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetComVtr(const double &xValue, const double &yValue, const double &zValue) { x_ = xValue, y_ = yValue, z_ = zValue; };

    /**
     * @brief 获得矢量 X 方向的值。
     * Returns the x component of the 3D vector.
     * @return double 型分量结果。
     * Component value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getx() const { return x_; };

    /**
     * @brief 获得矢量 Y 方向的值。
     * Returns the y component of the 3D vector.
     * @return double 型分量结果。
     * Component value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Gety() const { return y_; };

    /**
     * @brief 获得矢量 Z 方向的值。
     * Returns the z component of the 3D vector.
     * @return double 型分量结果。
     * Component value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Getz() const { return z_; };

    /**
     * @brief 重置矢量值为零。
     * Resets all three vector components to zero.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void ReSet();

    /**
     * @brief 归一化矢量。
     * Normalizes the 3D vector to unit length.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void UnitComVtr();

    /**
     * @brief 矢量元素加上指定的 double 数值。
     * Adds the given double offsets to each component of the 3D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void AddComVtr(const double &xValue = 0.0, const double &yValue = 0.0, const double &zValue = 0.0);

    /**
     * @brief 矢量元素减去指定的 double 数值。
     * Subtracts the given double offsets from each component of the 3D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SubComVtr(const double &xValue = 0.0, const double &yValue = 0.0, const double &zValue = 0.0);

    /**
     * @brief 求矢量的模值。
     * Computes the Euclidean magnitude (length) of the 3D vector.
     * @return double 型模值结果。
     * Magnitude value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Magnitude();

    /**
     * @brief 求矢量的模值的平方。
     * Computes the squared Euclidean magnitude of the 3D vector.
     * @return double 型模值平方结果。
     * Squared magnitude value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double MagSquare();

    /**
     * @brief 矢量比例缩放。
     * Scales the 3D vector by a scalar factor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void Scale(const double &value = 1.0);

    /**
     * @brief 矢量取反。
     * Negates all three components of the 3D vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void Negate();

    /**
     * @brief 加号（+）重载运算。
     * Overloaded addition operator (+).
     * @return 相加后的 ComVtr 矢量。
     * Resulting ComVtr sum.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr operator+(const ComVtr &rightValue) const;

    /**
     * @brief 减号（-）重载运算。
     * Overloaded subtraction operator (-).
     * @return 相减后的 ComVtr 矢量。
     * Resulting ComVtr difference.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr operator-(const ComVtr &rightValue) const;

    /**
     * @brief 乘号（*）重载运算，三维矢量叉乘。
     * Overloaded multiplication operator (*) computing the 3D vector cross product.
     * @return 叉乘后的 ComVtr 矢量。
     * Resulting cross-product ComVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr operator*(const ComVtr &rightValue) const;

    /**
     * @brief 乘号（*）重载运算，乘以 double 型数值。
     * Overloaded multiplication operator (*) scaling by a double scalar.
     * @return 缩放后的 ComVtr 矢量。
     * Scaled ComVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr operator*(const double &rightValue) const;

    /**
     * @brief 除号（/）重载运算，除以 double 型数值。
     * Overloaded division operator (/) dividing by a double scalar.
     * @return 除法结果 ComVtr 矢量。
     * Resulting ComVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr operator/(const double &rightValue) const;

    /**
     * @brief 复制 ComVtr 的分量值。
     * Copy-constructs a ComVtr by copying its components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr(const ComVtr &rightValue);

    /**
     * @brief 以传入对象的状态为当前 ComVtr 赋值。
     * Copy-assigns components from another ComVtr.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr &operator=(const ComVtr &rightValue);

    /**
     * @brief 重载相等比较运算符（==）。
     * Overloaded equality comparison operator (==).
     * @return 比较结果（非零表示相等，0 表示不等）。
     * Comparison result (non-zero if equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator==(const ComVtr &right) const;

    /**
     * @brief 重载不等比较运算符（!=）。
     * Overloaded inequality comparison operator (!=).
     * @return 比较结果（非零表示不等，0 表示相等）。
     * Comparison result (non-zero if not equal, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator!=(const ComVtr &right) const;

    /**
     * @brief 重载大于比较运算符（>）。
     * Overloaded greater-than comparison operator (>).
     * @return 比较结果（非零表示大于，0 表示不大于）。
     * Comparison result (non-zero if greater, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator>(const ComVtr &right) const;

    /**
     * @brief 重载小于比较运算符（<）。
     * Overloaded less-than comparison operator (<).
     * @return 比较结果（非零表示小于，0 表示不小于）。
     * Comparison result (non-zero if less, 0 otherwise).
     * @author 大型电磁工业软件教育部重点实验室
     */
    int operator<(const ComVtr &right) const;

    /**
     * @brief 以输入点的坐标分量构造三维向量。
     * Constructs a 3D vector explicitly from the coordinates of a ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    explicit ComVtr(const ComPoint &rightValue);

    /**
     * @brief 以传入三维点的坐标分量为当前 ComVtr 赋值。
     * Assigns components to this ComVtr from the coordinates of a ComPoint.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr &operator=(const ComPoint &rightValue);

    /**
     * @brief 三维叉乘运算。
     * Computes the 3D vector cross product.
     * @return 叉乘后的 ComVtr 矢量。
     * Resulting cross-product ComVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr CrossProduct(const ComVtr &right) const;

    /**
     * @brief 三维点乘运算。
     * Computes the 3D vector dot product.
     * @return double 型点乘结果。
     * Scalar dot product result as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double DotProduct(const ComVtr &right) const;

    /**
     * @brief 向量外积。
     * Computes the outer product of two 3D vectors.
     * @return 两个向量的外积张量。
     * Resulting 3x3 outer-product tensor ComTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor OuterProduct(const ComVtr &right) const;

public:
    /**
     * @brief 三维矢量点乘友元函数。
     * Friend function computing the dot product of two 3D vectors.
     * @author 大型电磁工业软件教育部重点实验室
     */
    friend COMMON_SUPPORT_API double dotP(const ComVtr &AComVtr, const ComVtr &BComVtr);

public:
    // 矢量三个方向上的分量值
    // Vector components along the x, y, and z axes
    double x_, y_, z_;
};

/**
 * @brief 三维矢量点乘函数。
 * Computes the dot product of two 3D vectors.
 * @author 大型电磁工业软件教育部重点实验室
 */
COMMON_SUPPORT_API double dotP(const ComVtr &AComVtr, const ComVtr &BComVtr);

#endif // TIANSHUMESH_COMMON_COMVTR_H_
