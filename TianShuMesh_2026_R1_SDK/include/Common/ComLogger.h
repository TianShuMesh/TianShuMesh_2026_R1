// Copyright (c) 2026, 电子科技大学，大型电磁工业软件教育部重点实验室
// 保留所有权利。
// All rights reserved.

/**
 * @file ComLogger.h
 * @brief 线程安全的日志记录器头文件。
 * Thread-safe logger header file.
 * @author 大型电磁工业软件教育部重点实验室
 */

#ifndef TIANSHUMESH_COMMON_COMLOGGER_H_
#define TIANSHUMESH_COMMON_COMLOGGER_H_

#include "ComConstants.h"
#include "ComSupportExports.h"

#include <string>
#include <string_view>
#include <vector>
#include <utility>
#include <fstream>
#include <mutex>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <thread>
#include <iostream>
#include <filesystem>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <share.h>
#endif

using LogExtras = std::vector<std::pair<std::string, std::string>>;

class ComLogger
{
public:
    /**
     * @brief 默认构造 ComLogger 对象。
     * Default-constructs a ComLogger object.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComLogger() = default;

    /**
     * @brief 用传入的参数初始化并打开 ComLogger 对象。
     * Initializes and opens a ComLogger object with the given options.
     * @author 大型电磁工业软件教育部重点实验室
     */
    explicit ComLogger(LogFileOptions opts)
    {
        setParameters(std::move(opts));
        open();
    }

    /**
     * @brief 设置日志记录器相关参数。
     * Sets the logger configuration parameters.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void setParameters(LogFileOptions opts) { opts_ = std::move(opts); }

    /**
     * @brief 析构 ComLogger 对象并关闭日志文件。
     * Destroys the ComLogger object and closes the log file.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ~ComLogger() { close(); }

    /**
     * @brief 禁止复制构造 ComLogger 对象。
     * Disables copy construction of ComLogger.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComLogger(const ComLogger &) = delete;

    /**
     * @brief 禁止复制赋值 ComLogger 对象。
     * Disables copy assignment of ComLogger.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComLogger &operator=(const ComLogger &) = delete;

    /**
     * @brief 禁止移动构造 ComLogger 对象。
     * Disables move construction of ComLogger.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComLogger(ComLogger &&) = delete;

    /**
     * @brief 禁止移动赋值 ComLogger 对象。
     * Disables move assignment of ComLogger.
     * @author 大型电磁工业软件教育部重点实验室
     */
    ComLogger &operator=(ComLogger &&) = delete;

    /**
     * @brief 打开日志文件。
     * Opens the log file.
     * @return 成功返回 true，失败返回 false。
     * Returns true on success, false on failure.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API bool open();

    /**
     * @brief 关闭日志文件。
     * Closes the log file.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void close();

    /**
     * @brief 设置当前线程的名称（用于日志输出）。
     * Sets the name of the current thread for log output.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static COMMON_SUPPORT_API void SetThreadName(std::string name);

    /**
     * @brief 记录日志条目。
     * Writes a log entry.
     * @param level 日志级别。
     * Log severity level.
     * @param category 模块/类别。
     * Module or category name.
     * @param funcName 函数名。
     * Function name.
     * @param message 日志消息。
     * Log message text.
     * @param extras 额外的键值对字段。
     * Additional key-value metadata fields.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void log(LogLevel level, std::string_view category, std::string_view funcName, std::string_view message, const LogExtras &extras = {});

    /**
     * @brief 按给定级别写入日志文件，关闭本条消息的控制台镜像。
     * Writes a message to the log file at the given level without mirroring it to the console.
     * @author 大型电磁工业软件教育部重点实验室
     */
    COMMON_SUPPORT_API void logFileOnly(LogLevel level, std::string_view category, std::string_view funcName, std::string_view message);

    /**
     * @brief 便捷方法：以跟踪级别记录消息及附加字段（各级别日志快捷函数之一）。
     * Convenience shortcut: logs a message and extra fields at Trace level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void trace(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Trace, c, f, m, e); }

    /**
     * @brief 以调试级别记录消息及附加字段。
     * Logs a message and extra fields at Debug level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void debug(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Debug, c, f, m, e); }

    /**
     * @brief 以信息级别记录消息及附加字段。
     * Logs a message and extra fields at Info level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void info(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Info, c, f, m, e); }

    /**
     * @brief 以警告级别记录消息及附加字段。
     * Logs a message and extra fields at Warn level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void warn(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Warn, c, f, m, e); }

    /**
     * @brief 以错误级别记录消息及附加字段。
     * Logs a message and extra fields at Error level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void error(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Error, c, f, m, e); }

    /**
     * @brief 以致命错误级别记录消息及附加字段。
     * Logs a message and extra fields at Fatal level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void fatal(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Fatal, c, f, m, e); }

    /**
     * @brief 以性能级别记录消息及附加字段。
     * Logs a message and extra fields at Perf level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void perf(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Perf, c, f, m, e); }

    /**
     * @brief 以统计级别记录消息及附加字段。
     * Logs a message and extra fields at Stat level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void stat(std::string_view c, std::string_view f, std::string_view m, const LogExtras &e = {}) { log(LogLevel::Stat, c, f, m, e); }

    /**
     * @brief 返回日志文件语言。
     * Returns the configured log file language.
     * @return 当前日志配置使用的语言。
     * The language currently configured for log output.
     * @author 大型电磁工业软件教育部重点实验室
     */
    LogFileLanguage language() const { return opts_.language_; }

private:
    /**
     * @brief 按最低级别过滤并格式化日志，根据 mirrorToConsole 决定是否同步输出到控制台。
     * Filters by minimum level, formats the log entry, and optionally mirrors it to the console according to mirrorToConsole.
     * @author 大型电磁工业软件教育部重点实验室
     */
    void writeLog(LogLevel level, std::string_view category, std::string_view funcName,
                  std::string_view message, const LogExtras &extras, bool mirrorToConsole);

    /**
     * @brief 用于 TXT 格式表头的国际化键名结构。
     * Internationalized key-name structure for TXT format headers.
     * @author 大型电磁工业软件教育部重点实验室
     */
    struct I18nKeys
    {
        // 时间
        // Timestamp
        std::string time;
        // 级别
        // Log level
        std::string level;
        // 进程 ID
        // Process ID
        std::string pid;
        // 线程 ID
        // Thread ID
        std::string tid;
        // 线程名
        // Thread name
        std::string tname;
        // 应用名
        // Application name
        std::string app;
        // 模块/类别
        // Module or category
        std::string category;
        // 函数
        // Function name
        std::string function;
        // 消息
        // Log message
        std::string msg;
        // 额外字段
        // Extra fields label
        std::string extras_label;
        // 列标题
        // Column headers
        std::string columns;
    };

private:
    /**
     * @brief 根据配置的格式格式化日志行。
     * Formats a log line according to the configured output format.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::string fmtLine(LogLevel level, std::string_view category, std::string_view funcName, std::string_view message, const LogExtras &extras) const;

    /**
     * @brief 格式化为纯文本格式（使用分隔符）。
     * Formats a log entry as delimiter-separated plain text.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::string fmtText(LogLevel level, std::string_view category, std::string_view funcName, std::string_view message, const LogExtras &extras) const;

    /**
     * @brief 格式化为 JSON 格式。
     * Formats a log entry as a JSON string.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::string fmtJson(LogLevel level, std::string_view category, std::string_view funcName, std::string_view message, const LogExtras &extras) const;

    /**
     * @brief 格式化为 Logfmt 格式（key=value）。
     * Formats a log entry in Logfmt format (key=value pairs).
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::string fmtLogfmt(LogLevel level, std::string_view category, std::string_view funcName, std::string_view message, const LogExtras &extras) const;

    /**
     * @brief 生成时间戳字符串。
     * Generates a formatted timestamp string.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::string MakeTimestamp() const;

    /**
     * @brief 将日志级别转换为字符串。
     * Converts a log level enum value to its string representation.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::string Level2String(LogLevel lv) const;

    /**
     * @brief 获取进程 ID 字符串。
     * Retrieves the current process ID as a string.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static std::string PidString();

    /**
     * @brief 获取线程 ID 字符串。
     * Retrieves the current thread ID as a string.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static std::string TidString();

    /**
     * @brief 获取线程名称字符串。
     * Retrieves the current thread name string.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static std::string TnameString();

    /**
     * @brief 根据当前语言设置获取键名。
     * Returns the localized key names for the active language setting.
     * @author 大型电磁工业软件教育部重点实验室
     */
    I18nKeys keys() const;

    /**
     * @brief JSON 字符串转义。
     * Escapes special characters for JSON string output.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static std::string EscapeJson(std::string_view s);

    /**
     * @brief 判断字符串在 Logfmt 格式中是否需要加引号；复杂值必须加引号，否则无法正确解析。
     * Determines whether a string requires quoting in Logfmt format; complex values must be quoted to remain parseable.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static bool needQuoteLogfmt(std::string_view s);

    /**
     * @brief 为 Logfmt 格式的日志值添加引号并转义特殊字符。
     * Quotes a Logfmt value and escapes special characters.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static std::string QuoteLogfmt(std::string_view s);

    /**
     * @brief 根据日志级别选择控制台输出流（stdout/stderr）。
     * Selects the console output stream (stdout or stderr) for the given log level.
     * @return 指定日志级别对应的控制台输出流。
     * Reference to the console output stream corresponding to the log level.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::ostream &ConsoleStreamForLevel(LogLevel lv) const;

    /**
     * @brief 根据格式自动生成有效的文件路径（包含正确的扩展名）。
     * Generates a valid log file path with the appropriate extension for the active format.
     * @author 大型电磁工业软件教育部重点实验室
     */
    std::string genFilePathWithExt() const;

    /**
     * @brief 替换或添加文件扩展名。
     * Replaces an existing file extension or appends a new one.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static std::string ReplaceOrAppendExt(std::string path, std::string filename, const std::string &new_ext);

    /**
     * @brief 检查文件是否为空。
     * Checks whether the specified log file is empty.
     * @author 大型电磁工业软件教育部重点实验室
     */
    static bool isLogFileEmpty(const std::string &path);

private:
    // 日志配置选项
    // Logger configuration options
    LogFileOptions opts_;
    // 线程安全互斥锁
    // Mutex for thread-safe logging
    mutable std::mutex mtx_;
    // 日志文件流
    // Output stream for the log file
    std::ofstream stream_;
    // 文件序言（在文件为空时写入）
    // File preamble written when the log file is empty
    std::string preamble_;
    // 线程局部存储：线程名称
    // Thread-local storage for the thread name
    static thread_local std::string tlsThreadName_;
};

#endif // TIANSHUMESH_COMMON_COMLOGGER_H_
