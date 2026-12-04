// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComMeshData.h
 * @brief 网格数据与属性的类型擦除容器。
 * Type-erased containers for mesh data and attributes.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMMESHDATA_H_
#define TIANSHUMESH_COMMON_COMMESHDATA_H_

#include "ComConstants.h"

#include <any>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// =============================== 容器操作类与网格数据容器 ===============================
// =============================== Container Helpers and Mesh Data Containers ===============================
// VectorHolder 通过类型擦除统一处理不同元素类型的 vector，工厂映射负责创建具体容器。
// VectorHolder unifies vectors of different element types via type erasure, while factory maps construct concrete containers.

// -----------------------------------------------------------------------------
// 类型擦除基类：支持常用容器操作接口
// Type-erased base class providing common container operations
// -----------------------------------------------------------------------------
struct VectorHolder
{
    using value_type = void;

    /**
     * @brief 按默认析构顺序销毁 VectorHolder。
     * Destroys VectorHolder using default destruction order.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual ~VectorHolder() = default;

    // 容量管理
    // Capacity management
    /**
     * @brief 预留容纳指定元素数所需的空间。
     * Reserves storage capacity for at least the specified number of elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void reserve(std::size_t n) = 0;

    /**
     * @brief 请求收缩属性数组的预留容量。
     * Requests shrinking the reserved capacity of the attribute array.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void shrink_to_fit() = 0;

    // 元素访问
    // Element access
    /**
     * @brief 返回当前元素数。
     * Returns the current number of elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual std::size_t size() const = 0;

    /**
     * @brief 判断容器当前是否没有元素。
     * Checks whether the container currently holds no elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual bool empty() const = 0;

    /**
     * @brief 清除当前保存的内容。
     * Clears all stored elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void clear() = 0;

    // 列表式赋值
    // Initializer-list assignment
    /**
     * @brief 用初始化列表中的属性值替换当前数组内容。
     * Replaces the current array contents with attribute values from an initializer list.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void assign(std::initializer_list<std::any> init) = 0;

    /**
     * @brief 按下标直接访问元素，由调用方保证索引有效。
     * Accesses an element directly by index; the caller must ensure the index is valid.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual std::any operator[](std::size_t idx) const = 0;

    /**
     * @brief 检查下标边界并访问相应元素。
     * Accesses an element by index with bounds checking.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual std::any at(std::size_t idx) const = 0;

    /**
     * @brief 将类型匹配的值追加到容器末尾。
     * Appends a type-compatible value to the end of the container.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void push_back(const std::any &value) = 0;

    /**
     * @brief 移除属性数组的最后一个元素。
     * Removes the last element from the attribute array.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void pop_back() = 0;

    /**
     * @brief 返回元素连续存储区的只读首地址。
     * Returns a read-only pointer to the start of the contiguous element storage.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual const void *data() const = 0;

    /**
     * @brief 返回元素连续存储区的可写首地址。
     * Returns a writable pointer to the start of the contiguous element storage.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void *data() = 0;

    /**
     * @brief 多态克隆当前容器，用于深拷贝。
     * Polymorphically clones the container to produce an independent copy.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual std::unique_ptr<VectorHolder> clone() const = 0;

    // 在位置 pos 插入 data 指向的 count 个元素（按派生的 T 大小）
    // Inserts count elements pointed to by data at position pos (using the derived type T)
    /**
     * @brief 在 pos 处插入缓冲区中连续的 count 个元素，数据类型须与数组元素一致。
     * Inserts count contiguous elements from a raw buffer at position pos; the data type must match the array element type.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void insert(std::size_t pos, void const *data, std::size_t count) = 0;

    // 在位置 pos 插入 count 个 value
    // Inserts count copies of value at position pos
    /**
     * @brief 在 pos 处插入 count 份给定属性值。
     * Inserts count copies of the given attribute value at position pos.
     * @author 大型电磁工业软件教育部重点实验室
     */
    virtual void insert(std::size_t pos, std::size_t count, const std::any &value) = 0;
};

// -----------------------------------------------------------------------------
// 模板派生类：针对 T 提供全部实现
// Templated derived class providing full implementation for element type T
// -----------------------------------------------------------------------------
template <typename T>
struct TypedVectorHolder : VectorHolder
{
    using value_type = T;
    // 默认构造
    // Default construction
    /**
     * @brief 初始化 TypedVectorHolder 的默认状态。
     * Default-constructs an empty TypedVectorHolder.
     * @author 大型电磁工业软件教育部重点实验室
     */
    TypedVectorHolder() = default;

    /**
     * @brief 构造 TypedVectorHolder 并预留容纳 n 个元素的空间。
     * Constructs a TypedVectorHolder and reserves storage for n elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    explicit TypedVectorHolder(std::size_t n) { elements.reserve(n); }

    // 列表初始化
    // Initializer-list construction
    /**
     * @brief 用初始化列表 init 构造 TypedVectorHolder。
     * Constructs a TypedVectorHolder from the initializer list init.
     * @author 大型电磁工业软件教育部重点实验室
     */
    TypedVectorHolder(std::initializer_list<T> init)
        : elements(init)
    {
    }

    // 容量管理
    // Capacity management
    /**
     * @brief 预留容纳指定元素数所需的空间。
     * Reserves storage capacity for at least the specified number of elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void reserve(std::size_t n) override { elements.reserve(n); }

    /**
     * @brief 请求收缩属性数组的预留容量。
     * Requests shrinking the reserved capacity of the attribute array.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void shrink_to_fit() override { elements.shrink_to_fit(); }

    // 元素访问
    // Element access
    /**
     * @brief 返回当前元素数。
     * Returns the current number of elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::size_t size() const override { return elements.size(); }

    /**
     * @brief 判断容器当前是否没有元素。
     * Checks whether the container currently holds no elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    bool empty() const override { return elements.empty(); }

    /**
     * @brief 清除当前保存的内容。
     * Clears all stored elements.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void clear() override { elements.clear(); }

    // 列表式赋值
    // Initializer-list assignment
    /**
     * @brief 用初始化列表中的属性值替换当前数组内容。
     * Replaces the current array contents with attribute values from an initializer list.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void assign(std::initializer_list<std::any> init) override
    {
        elements.clear();
        for (auto &val : init)
            elements.push_back(std::any_cast<T>(val));
    }

    /**
     * @brief 按下标直接访问元素，由调用方保证索引有效。
     * Accesses an element directly by index; the caller must ensure the index is valid.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::any operator[](std::size_t idx) const override { return elements[idx]; }

    /**
     * @brief 检查下标边界并访问相应元素。
     * Accesses an element by index with bounds checking.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::any at(std::size_t idx) const override
    {
        if (idx >= elements.size())
            throw std::out_of_range("TypedVectorHolder::at() 越界");
        return elements[idx];
    }

    /**
     * @brief 将类型匹配的值追加到容器末尾。
     * Appends a type-compatible value to the end of the container.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void push_back(const std::any &value) override { elements.push_back(std::any_cast<T>(value)); }

    /**
     * @brief 移除属性数组的最后一个元素。
     * Removes the last element from the attribute array.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void pop_back() override { elements.pop_back(); }

    // 指针与底层数据访问
    // Pointer and raw data access
    /**
     * @brief 返回底层连续存储区的可写类型化指针（`elements.data()`）。
     * Returns a writable typed pointer to the underlying contiguous storage (`elements.data()`).
     * @author 大型电磁工业软件教育部重点实验室
     */
    T *data_typed() { return elements.data(); }

    /**
     * @brief 返回底层连续存储区的只读类型化指针（`elements.data()`）。
     * Returns a read-only typed pointer to the underlying contiguous storage (`elements.data()`).
     * @author 大型电磁工业软件教育部重点实验室
     */
    const T *data_typed() const { return elements.data(); }

    /**
     * @brief 返回元素连续存储区的只读首地址。
     * Returns a read-only pointer to the start of the contiguous element storage.
     * @author 大型电磁工业软件教育部重点实验室
     */
    const void *data() const override { return static_cast<const void *>(elements.data()); }

    /**
     * @brief 返回元素连续存储区的可写首地址。
     * Returns a writable pointer to the start of the contiguous element storage.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void *data() override { return static_cast<void *>(elements.data()); }

    /**
     * @brief 克隆一份独立副本。
     * Clones an independent copy of this container.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::unique_ptr<VectorHolder> clone() const override
    {
        auto copy = std::make_unique<TypedVectorHolder<T>>();
        copy->elements = elements;
        return copy;
    }

    /**
     * @brief 在 pos 处插入缓冲区中连续的 count 个元素，数据类型须与数组元素一致。
     * Inserts count contiguous elements from a raw buffer at position pos; the data type must match the array element type.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void insert(std::size_t pos, void const *data, std::size_t count) override
    {
        auto ptr = static_cast<T const *>(data);
        // 将 [ptr, ptr+count) 插入到 elements.begin()+pos
        // Inserts range [ptr, ptr + count) at elements.begin() + pos
        elements.insert(elements.begin() + pos, ptr, ptr + count);
    }

    /**
     * @brief 在 pos 处插入 count 份给定属性值。
     * Inserts count copies of the given attribute value at position pos.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void insert(std::size_t pos, std::size_t count, const std::any &value) override
    {
        T v = std::any_cast<T>(value);
        elements.insert(elements.begin() + pos, count, v);
    }

    // 范围访问
    // Range iteration
    /**
     * @brief 返回指向首元素的可写迭代器。
     * Returns a mutable iterator to the first element.
     * @author 大型电磁工业软件教育部重点实验室
     */
    auto begin() { return elements.begin(); }

    /**
     * @brief 返回尾后可写迭代器，用于限定遍历范围。
     * Returns a mutable past-the-end iterator defining the traversal range.
     * @author 大型电磁工业软件教育部重点实验室
     */
    auto end() { return elements.end(); }

    /**
     * @brief 返回指向首元素的只读迭代器。
     * Returns a const iterator to the first element.
     * @author 大型电磁工业软件教育部重点实验室
     */
    auto begin() const { return elements.begin(); }

    /**
     * @brief 返回尾后只读迭代器，用于限定遍历范围。
     * Returns a const past-the-end iterator defining the traversal range.
     * @author 大型电磁工业软件教育部重点实验室
     */
    auto end() const { return elements.end(); }

    /**
     * @brief 删除指定下标处的元素，越界时抛出异常。
     * Erases the element at the specified index, throwing std::out_of_range if out of bounds.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void erase(std::size_t idx)
    {
        if (idx >= elements.size())
            throw std::out_of_range("erase index");
        elements.erase(elements.begin() + idx);
    }

    /**
     * @brief 返回底层元素向量 @c elements 的只读引用。
     * Returns a const reference to the underlying @c elements vector.
     * @author 大型电磁工业软件教育部重点实验室
     */
    const std::vector<T> &data_vector() const { return elements; }

private:
    std::vector<T> elements;
};

// “工厂”映射：每个网格元素类型该构造哪个 TypedVectorHolder<T>
// Factory map specifying which TypedVectorHolder<T> to construct for each mesh entity class type
inline std::unordered_map<EMEntityClassType, std::function<std::unique_ptr<VectorHolder>()>>
    MeshElementFactory = {
        {EMEntityClassType::Vertex, [] { return std::make_unique<TypedVectorHolder<double>>(); }},
        {EMEntityClassType::Edge, [] { return std::make_unique<TypedVectorHolder<int>>(); }},
        {EMEntityClassType::Face, [] { return std::make_unique<TypedVectorHolder<int>>(); }},
        {EMEntityClassType::Region, [] { return std::make_unique<TypedVectorHolder<int>>(); }},
};

// “工厂”映射：每个网格属性数据类型该构造哪个 TypedVectorHolder<T>
// Factory map specifying which TypedVectorHolder<T> to construct for each mesh attribute data type
inline std::unordered_map<MeshAttrDataType, std::function<std::unique_ptr<VectorHolder>()>>
    MeshAttrDataFactory = {
        {MeshAttrDataType::Int, [] { return std::make_unique<TypedVectorHolder<int>>(); }},
        // 预留的 unsigned char 属性工厂项（当前未启用）
        // Reserved unsigned char attribute factory entry (currently disabled): {MeshAttrDataType::UChar, [] { return std::make_unique<TypedVectorHolder<unsigned char>>(); }},
        {MeshAttrDataType::Dbl, [] { return std::make_unique<TypedVectorHolder<double>>(); }},
};

// 完整网格容器
// Complete mesh container
using Mesh = std::unordered_map<EMEntityClassType, std::unique_ptr<VectorHolder>>;

// 完整网格属性容器
// Complete mesh attribute container
using MeshAttr = std::unordered_map<EMEntityClassType, std::unordered_map<std::string, std::pair<std::unique_ptr<VectorHolder>, MeshAttrDataType>>>;

#endif // TIANSHUMESH_COMMON_COMMESHDATA_H_
