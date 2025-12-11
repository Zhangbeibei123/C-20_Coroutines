#ifndef __MysqlConnManager_H__
#define __MysqlConnManager_H__

#include <unordered_map>
#include <vector>

#include "co/co_coroutine.h"
#include "MysqlDefine.h"

class CoMysql;


class MYSQL_API_EXPORT MysqlConnManager
{
public:
    static MysqlConnManager* getInstance();

    CoMysql* getMysql();

    Coroutine<void> init();
    Coroutine<void> run();
    Coroutine<void> stop();

    ~MysqlConnManager();
private:
    MysqlConnManager();
private:
    // co_await coMsql->exeSql(binder)
    CoMysql* m_mysql;
};

#endif // __MysqlConnManager_H__
