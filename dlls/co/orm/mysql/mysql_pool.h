#ifndef __MYSQL_POOL_H__
#define __MYSQL_POOL_H__

#include "mysql_binder.h"

#include "macro.h"
#include "orm/orm_result.h"

#include <string>
#include <thread>

#ifdef _MYSQL_API_EXPORT
#define MYSQL_API_EXPORT API_EXPORT
#else
#define MYSQL_API_EXPORT
#endif

class MYSQL_API_EXPORT MysqlPool
{
    friend class MysqlTransaction;

public:
    MysqlPool(const char *host, const char *user, const char *pwd, const char *db, unsigned int port);
    ~MysqlPool();

    void execSql(struct LoopWorker *worker, MysqlBinder *binder, OrmResult *result, void (*callback)(OrmResult *result));

private:
    static void clearConnQueryWorker(std::stop_token token, MysqlPool *pool);

    static void heapClearConnQueryCallback(struct HeapNode *node);


private:
    struct Impl;
    Impl *m_impl;
};

class MYSQL_API_EXPORT MysqlTransaction
{
public:
    MysqlTransaction(MysqlPool *pool);
    ~MysqlTransaction();

    void execSql(LoopWorker *worker, MysqlBinder *binder, OrmResult *result, void (*callback)(OrmResult *result));

    void begin(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result));

    void commit(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result));

    void rollback(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result));

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __MYSQL_POOL_H__
