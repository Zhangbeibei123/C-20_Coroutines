#ifndef __SQLITE_POOL_H__
#define __SQLITE_POOL_H__

#include "sqlite_binder.h"

#include "macro.h"
#include "orm/orm_result.h"

#include <string>
#include <thread>

#ifdef _SQLITE_API_EXPORT
#define SQLITE_API_EXPORT API_EXPORT
#else
#define SQLITE_API_EXPORT
#endif

class SQLITE_API_EXPORT SqlitePool
{
    friend class SqliteTransaction;

public:
    SqlitePool(const char *path);

    ~SqlitePool();

    const std::string &path() const;

    void execSql(struct LoopWorker *worker, SqliteBinder *binder, OrmResult *result, void (*callback)(OrmResult *));

private:
    static void clearConnQueryWorker(std::stop_token token, SqlitePool *pool);

    static void heapClearConnQueryCallback(struct HeapNode *node);

private:
    struct Impl;
    Impl *m_impl;
};

class SQLITE_API_EXPORT SqliteTransaction
{
public:
    SqliteTransaction(const char *path);
    ~SqliteTransaction();

    void execSql(LoopWorker *worker, SqliteBinder *binder, OrmResult *result, void (*callback)(OrmResult *));

    void begin(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *));

    void commit(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *));

    void rollback(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *));

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __SQLITE_POOL_H__
