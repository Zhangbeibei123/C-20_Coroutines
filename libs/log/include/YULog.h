#ifndef __YULOG_H__
#define __YULOG_H__

#include "macro.h"
#include "dllist.h"
#include "co/co_coroutine.h"

#include "Num2String.h"
#include "YUTimestamp.h"

#include <stdint.h>
#include <string>

#ifdef _LOG_API_EXPORT
#define LOG_API_EXPORT API_EXPORT
#else
#define LOG_API_EXPORT
#endif

constexpr uint32_t LOG_LEVEL_TRANCE = 0;
constexpr uint32_t LOG_LEVEL_DEBUG = 1;
constexpr uint32_t LOG_LEVEL_INFO = 2;
constexpr uint32_t LOG_LEVEL_WARNING = 3;
constexpr uint32_t LOG_LEVEL_ERROR = 4;
constexpr uint32_t LOG_LEVEL_FATAL = 5;

class LOG_API_EXPORT YULog
{
public:
    static void init(const char *dirPath, uint32_t level);

    static void release();

    static YULog *getInstance();

public:
    static const char *getThreadId();

    static size_t threadId2Buf(char *buf);

    static std::string byte2Hex(const char *data, size_t size, char separator);

    static const std::string &level2Str(uint8_t level);

    static size_t level2Buf(uint8_t level, char *buf);

    static char toHexUpper(uint8_t val)
    {
        return "0123456789ABCDEF"[val & 0xF];
    }

    static char toHexLower(uint8_t val)
    {
        return "0123456789abcdef"[val & 0xF];
    }

public:
    void setLevel(uint32_t level);

    uint32_t level() const;

    void setSaveDays(uint32_t saveDays);

    void setMaxSize(uint32_t maxSize);

    void addQueue(DLList *node);

private:
    YULog();
    ~YULog();

    void create(const char *dirPath, uint32_t level);

    void destroy();

private:
    Coroutine<void> consumeLogs(const std::string &moduleName,int64_t &curDay, uint32_t &index, DLList &logs);

    Coroutine<void> consumeRecordList(std::string moduleName);

    Coroutine<void> consumeQueue(DLList *node);

    Coroutine<void> consume();

    Coroutine<void> checkNextDay();

    void worker();

    void removeExpiredFiles();

private:
    struct Impl;
    Impl *m_impl;
};

class LOG_API_EXPORT YULogLine
{
public:
    YULogLine(uint32_t level, uint32_t lineNo, const char *fileName, const char *funcName, std::string moduleName);

    ~YULogLine();

    YULogLine(YULogLine &other) = delete;

    YULogLine(YULogLine &&other) = delete;

    YULogLine &operator=(YULogLine &other) = delete;

    YULogLine &operator=(YULogLine &&other) = delete;

    YULogLine &operator<<(bool arg)
    {
        if (arg)
        {
            append("true", 4);
        }
        else
        {
            append("false", 5);
        }

        return *this;
    }

    YULogLine &operator<<(char arg)
    {
        append(&arg, 1);

        return *this;
    }

    YULogLine &operator<<(int16_t arg);

    YULogLine &operator<<(uint16_t arg);

    YULogLine &operator<<(unsigned long arg);

    YULogLine &operator<<(int32_t arg);

    YULogLine &operator<<(uint32_t arg);

    YULogLine &operator<<(int64_t arg);

    YULogLine &operator<<(uint64_t arg);

    YULogLine &operator<<(float arg);

    YULogLine &operator<<(double arg);

    YULogLine &operator<<(const char *arg)
    {
        append(arg, strlen(arg));
        return *this;
    }

    YULogLine &operator<<(const std::string &arg)
    {
        append(arg.c_str(), arg.size());
        return *this;
    }

    YULogLine &operator<<(const std::string_view &arg)
    {
        append(arg.data(), arg.size());
        return *this;
    }

private:
    void expand();

    void adjustExpend(size_t len);

    void append(const char *data, size_t len);

private:
    struct YULogQueue *m_queue;
    struct YULogRecord *m_record;
};

#define LOG_LINE(level, moduleName) YULogLine(level, __LINE__, __FILE__, __FUNCTION__, moduleName)

#endif // __YULOG_H__
