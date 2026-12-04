// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComTensor.h
 * @brief 三维张量操作。
 * 3x3 tensor operations.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMTENSOR_H_
#define TIANSHUMESH_COMMON_COMTENSOR_H_

#include "ComSupportExports.h"

class ComVtr;

class COMMON_SUPPORT_API ComTensor
{
public:
    /**
     * @brief 将三维张量的九个分量初始化为零。
     * Initializes all nine components of the 3x3 tensor to zero.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor();

    /**
     * @brief 将九个输入分量按行存入三维张量。
     * Constructs a 3x3 tensor from nine input components in row-major order.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor(const double &m11, const double &m12, const double &m13,
              const double &m21, const double &m22, const double &m23,
              const double &m31, const double &m32, const double &m33);

    /**
     * @brief 析构 ComTensor 对象。
     * Destroys the ComTensor object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ~ComTensor();

    /**
     * @brief 按行列位置设置张量中的元素值。
     * Sets a tensor entry by row and column indices.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetEntry(const int &row, const int &col, const double &value);

    /**
     * @brief 按三个矢量设置张量中的元素值。
     * Sets the tensor entries from three 3D vectors.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void SetComTensor(const ComVtr &aValue, const ComVtr &bValue, const ComVtr &cValue);

    /**
     * @brief 按行列位置获取张量中的元素值。
     * Returns a tensor entry by row and column indices.
     * @return double 型元素值。
     * The entry value as double.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double GetEntry(const int &row, const int &col) const;

    /**
     * @brief 张量求逆。
     * Computes the inverse of the 3x3 tensor.
     * @return 逆张量 ComTensor。
     * The inverse ComTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor Inverse() const;

    /**
     * @brief 张量转置。
     * Computes the transpose of the 3x3 tensor.
     * @return 转置张量 ComTensor。
     * The transposed ComTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor Transpose() const;

    /**
     * @brief 求矩阵的行列式。
     * Computes the determinant of the 3x3 matrix.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double Determinant() const;

    /**
     * @brief 求矩阵的 Frobenius 范数，即矩阵所有元素平方和的平方根。
     * Computes the Frobenius norm of the matrix, i.e., the square root of the sum of squared entries.
     * @author 大型电磁工业软件教育部重点实验室
     */
    double FrobeniusNorm() const;

    /**
     * @brief 加号（+）重载运算符。
     * Overloaded addition operator (+).
     * @return 相加后的 ComTensor 张量。
     * Resulting ComTensor sum.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor operator+(const ComTensor &rightValue) const;

    /**
     * @brief 减号（-）重载运算符。
     * Overloaded subtraction operator (-).
     * @return 相减后的 ComTensor 张量。
     * Resulting ComTensor difference.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor operator-(const ComTensor &rightValue) const;

    /**
     * @brief 乘号（*）重载运算符，张量乘以 double 型数值。
     * Overloaded multiplication operator (*) scaling the tensor by a double scalar.
     * @return 缩放后的 ComTensor 张量。
     * Scaled ComTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor operator*(const double &rightValue) const;

    /**
     * @brief 乘号（*）重载运算符，张量相乘。
     * Overloaded multiplication operator (*) for tensor-tensor matrix multiplication.
     * @return 相乘后的 ComTensor 张量。
     * Resulting product ComTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor operator*(const ComTensor &rightValue) const;

    /**
     * @brief 除号（/）重载运算符，张量除以 double 型数值。
     * Overloaded division operator (/) dividing the tensor by a double scalar.
     * @return 除法结果 ComTensor 张量。
     * Resulting ComTensor quotient.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor operator/(const double &rightValue) const;

    /**
     * @brief 除号（/）重载运算符，张量相除。
     * Overloaded division operator (/) for tensor-tensor division.
     * @return 相除后的 ComTensor 张量。
     * Resulting ComTensor quotient.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor operator/(const ComTensor &rightValue) const;

    /**
     * @brief 乘号（*）重载运算符，张量乘以矢量。
     * Overloaded multiplication operator (*) multiplying the tensor by a 3D vector.
     * @return 相乘后的 ComVtr 矢量。
     * Resulting transformed ComVtr vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComVtr operator*(const ComVtr &rightValue) const;

    /**
     * @brief 复制 ComTensor 的分量值。
     * Copy-constructs a ComTensor by copying all components.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor(const ComTensor &rightValue);

    /**
     * @brief 以传入对象的状态为当前 ComTensor 赋值。
     * Copy-assigns components from another ComTensor.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComTensor &operator=(const ComTensor &rightValue);

public:
    /**
     * @brief 通过列主元高斯消元实现对三元一次方程组的求解（Ax + b = 0，注意这里的方程形式）。
     * Solves the 3x3 linear system Ax + b = 0 using partial-pivoting Gaussian elimination (note the equation form Ax + b = 0 rather than Ax = b).
     * @author 大型电磁工业软件教育部重点实验室
     */
    friend COMMON_SUPPORT_API void PivotalGaussianElimination(const ComTensor &A, const ComVtr &b, ComVtr &x);

public:
    // 3×3 张量分量矩阵
    // 3x3 tensor component matrix
    double value_[3][3];
};

/**
 * @brief 通过列主元高斯消元实现对三元一次方程组的求解（Ax + b = 0，注意这里的方程形式）。
 * Solves the 3x3 linear system Ax + b = 0 using partial-pivoting Gaussian elimination (note the equation form Ax + b = 0 rather than Ax = b).
 * @author 大型电磁工业软件教育部重点实验室
 */
COMMON_SUPPORT_API void PivotalGaussianElimination(const ComTensor &A, const ComVtr &b, ComVtr &x);

#endif // TIANSHUMESH_COMMON_COMTENSOR_H_
