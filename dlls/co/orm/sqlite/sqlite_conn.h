#ifndef __SQLITE_CONN_H__
#define __SQLITE_CONN_H__

#include "sqlite_binder.h"

#include "macro.h"
#include "orm/orm_result.h"

#ifdef _SQLITE_API_EXPORT
#define SQLITE_API_EXPORT API_EXPORT
#else
#define SQLITE_API_EXPORT
#endif

class SQLITE_API_EXPORT SqliteConn
{
    friend class SqlitePool;

public:
    SqliteConn(const char *path);
    ~SqliteConn();

    void execSql(SqliteBinder *binder, OrmResult *result);

private:
    std::shared_ptr<struct SqliteQuery> getQuery(SqliteBinder *binder, OrmResult *result);

    void clearQuery();

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __SQLITE_CONN_H__
