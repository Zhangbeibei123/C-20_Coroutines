#ifndef __YUDAT_H__
#define __YUDAT_H__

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

class LOG_API_EXPORT YUDat
{
public:
    static void init(const char *dirPath);

    static void release();

    static YUDat *getInstance();

public:
    void setSaveDays(uint32_t saveDays);

    void setMaxSize(long maxSize);

    void append(const std::string &moduleName, uint32_t len, char *data);

    void append(const std::string &moduleName, uint32_t len, void *data)
    {
        append(moduleName, len, (char *)data);
    }

    void addQueue(DLList *node);

private:
    YUDat();

    ~YUDat();

    void create(const char *dirPath);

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

#define DAT_LINE(moduleName, len, data) YUDat::getInstance()->append(moduleName, len, data)

#endif // __YUDAT_H__
