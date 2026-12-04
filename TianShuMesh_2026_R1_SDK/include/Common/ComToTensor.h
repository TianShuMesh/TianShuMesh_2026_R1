// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComToTensor.h
 * @brief 2×2 张量操作。
 * 2x2 tensor operations.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMTOTENSOR_H_
#define TIANSHUMESH_COMMON_COMTOTENSOR_H_

#include "ComSupportExports.h"

class ComToVtr;

class COMMON_SUPPORT_API ComToTensor
{
public:
    /**
     * @brief 默认构造 ComToTensor 对象。
     * Default-constructs a ComToTensor object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor();

    /**
     * @brief 析构 ComToTensor 对象。
     * Destroys the ComToTensor object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ~ComToTensor();

    /**
     * @brief 按行列位置设置张量中的元素值。
     * Sets a tensor entry by row and column indices.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetEntry(const int &row, const int &col, const double &value);

    /**
     * @brief 按两个矢量设置张量中的元素值。
     * Sets the tensor entries from two 2D vectors.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetComToTensor(const ComToVtr &aValue, const ComToVtr &bValue);

    /**
     * @brief 按行列位置获取张量中的元素值。
     * Returns a tensor entry by row and column indices.
     * @return double 型元素值。
     * The entry value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double GetEntry(const int &row, const int &col) const;

    /**
     * @brief 张量求逆（2×2 解析公式：inv = 1/(ad-bc) * [[d, -b], [-c, a]]）。
     * Computes the inverse of the 2x2 tensor using the closed-form formula inv = 1/(ad-bc) * [[d, -b], [-c, a]].
     * @return 逆张量 ComToTensor。
     * The inverse ComToTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor Inverse() const;

    /**
     * @brief 张量转置。
     * Computes the transpose of the 2x2 tensor.
     * @return 转置张量 ComToTensor。
     * The transposed ComToTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor Transpose() const;

    /**
     * @brief 对一般 2×2 矩阵进行特征分解。
     * Performs eigendecomposition of a general 2x2 matrix.
     * @param eigenvalues 输出特征值数组 eigenvalues[0/1]（按降序排列）。
     * Output array eigenvalues[0/1] sorted in descending order.
     * @param eigenvectors 输出列为单位特征向量的 2×2 矩阵（第 k 列对应 eigenvalues[k]）。
     * Output 2x2 matrix whose columns are unit eigenvectors (column k corresponds to eigenvalues[k]).
     * @author 大型电磁工业软件教育部重点实验室
     */
    void Eigendecompose(double eigenvalues[2], ComToTensor &eigenvectors) const;

    /**
     * @brief 各向异性张量求交（同步对角化），实现 M_result = (*this) ∩ other。
     * Computes the anisotropic metric tensor intersection via simultaneous diagonalization: M_result = (*this) ∩ other.
     * @details 算法步骤
     * Algorithm steps:
     * 1. 计算 N = M1^(-1) * M2。
     * Compute N = M1^(-1) * M2.
     * 2. 对 N 进行特征分解，得公共基 E = [e1 | e2]。
     * Eigendecompose N to obtain the common basis E = [e1 | e2].
     * 3. 计算 λi = ei^T * M1 * ei（二次型商），μi = νi * λi。
     * Compute λi = ei^T * M1 * ei (quadratic-form quotient) and μi = νi * λi.
     * 4. 构造 M = E^(-T) * diag(max(λ1, μ1), max(λ2, μ2)) * E^(-1)。
     * Form M = E^(-T) * diag(max(λ1, μ1), max(λ2, μ2)) * E^(-1).
     * @return 融合后的 ComToTensor 张量。
     * The intersected ComToTensor metric tensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor IntersectWith(const ComToTensor &other) const;

    /**
     * @brief 加号（+）重载运算符。
     * Overloaded addition operator (+).
     * @return 相加后的 ComToTensor 张量。
     * Resulting ComToTensor sum.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor operator+(const ComToTensor &rightValue) const;

    /**
     * @brief 减号（-）重载运算符。
     * Overloaded subtraction operator (-).
     * @return 相减后的 ComToTensor 张量。
     * Resulting ComToTensor difference.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor operator-(const ComToTensor &rightValue) const;

    /**
     * @brief 乘号（*）重载运算符，张量乘以 double 型数值。
     * Overloaded multiplication operator (*) scaling the tensor by a double scalar.
     * @return 缩放后的 ComToTensor 张量。
     * Scaled ComToTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor operator*(const double &rightValue) const;

    /**
     * @brief 乘号（*）重载运算符，张量相乘。
     * Overloaded multiplication operator (*) for 2x2 tensor multiplication.
     * @return 相乘后的 ComToTensor 张量。
     * Resulting product ComToTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor operator*(const ComToTensor &rightValue) const;

    /**
     * @brief 除号（/）重载运算符，张量除以 double 型数值。
     * Overloaded division operator (/) dividing the tensor by a double scalar.
     * @return 除法结果 ComToTensor 张量。
     * Resulting ComToTensor quotient.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor operator/(const double &rightValue) const;

    /**
     * @brief 除号（/）重载运算符，张量相除。
     * Overloaded division operator (/) for 2x2 tensor division.
     * @return 相除后的 ComToTensor 张量。
     * Resulting ComToTensor quotient.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor operator/(const ComToTensor &rightValue) const;

    /**
     * @brief 乘号（*）重载运算符，张量乘以二维矢量。
     * Overloaded multiplication operator (*) multiplying the 2x2 tensor by a 2D vector.
     * @return 相乘后的 ComToVtr 矢量。
     * Resulting transformed ComToVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToVtr operator*(const ComToVtr &rightValue) const;

    /**
     * @brief 复制 ComToTensor 的分量值。
     * Copy-constructs a ComToTensor by copying all components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor(const ComToTensor &rightValue);

    /**
     * @brief 以传入对象的状态为当前 ComToTensor 赋值。
     * Copy-assigns components from another ComToTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComToTensor &operator=(const ComToTensor &rightValue);

    /**
     * @brief 通过列主元高斯消元实现对二元一次方程组的求解（Ax + b = 0，注意这里的方程形式）。
     * Solves the 2x2 linear system Ax + b = 0 using partial-pivoting Gaussian elimination (note the equation form Ax + b = 0 rather than Ax = b).
     * @author 大型电磁工业软件教育部重点实验室
     */
    friend COMMON_SUPPORT_API void PivotalGaussianElimination(const ComToTensor &A, const ComToVtr &b, ComToVtr &x);

public:
    // 2×2 张量分量矩阵
    // 2x2 tensor component matrix
    double value_[2][2];
};

/**
 * @brief 通过列主元高斯消元实现对二元一次方程组的求解（Ax + b = 0，注意这里的方程形式）。
 * Solves the 2x2 linear system Ax + b = 0 using partial-pivoting Gaussian elimination (note the equation form Ax + b = 0 rather than Ax = b).
 * @author 大型电磁工业软件教育部重点实验室
 */
COMMON_SUPPORT_API void PivotalGaussianElimination(const ComToTensor &A, const ComToVtr &b, ComToVtr &x);

#endif // TIANSHUMESH_COMMON_COMTOTENSOR_H_
