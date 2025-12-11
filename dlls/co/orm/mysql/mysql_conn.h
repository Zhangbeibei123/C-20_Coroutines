#ifndef __MYSQL_CONN_H__
#define __MYSQL_CONN_H__

#include "mysql_binder.h"

#include "macro.h"
#include "orm/orm_result.h"

#ifdef _MYSQL_API_EXPORT
#define MYSQL_API_EXPORT API_EXPORT
#else
#define MYSQL_API_EXPORT
#endif

class MYSQL_API_EXPORT MysqlConn
{
    friend class MysqlPool;

public:
    MysqlConn(const char *host, const char *user, const char *pwd, const char *db, unsigned int port, bool autoCommit);
    ~MysqlConn();

    void exeSql(MysqlBinder *binder, OrmResult *result);

    void commit(OrmResult *result);

    void rollback(OrmResult *result);

private:
    bool checkConnection(OrmResult *result);

    std::shared_ptr<struct MysqlQuery> getQuery(MysqlBinder *binder, OrmResult *result);

    void clearQuery();

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __MYSQL_CONN_H__
