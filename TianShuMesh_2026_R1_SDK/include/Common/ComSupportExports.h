// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComSupportExports.h
 * @brief 定义公共支持库在动态库之间使用的导入与导出宏。
 * Define import and export macros for the common support dynamic library.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMSUPPORTEXPORTS_H_
#define TIANSHUMESH_COMMON_COMSUPPORTEXPORTS_H_

#if defined(COMMONSUPPORT_EXPORTS)
#define COMMON_SUPPORT_API __declspec(dllexport)
#elif defined(TISINTERNAL) || defined(COMMONSUPPORT_STATIC)
#define COMMON_SUPPORT_API
#else
#define COMMON_SUPPORT_API __declspec(dllimport)
#endif

#endif // TIANSHUMESH_COMMON_COMSUPPORTEXPORTS_H_
