#include "file_utils.h"
#include "co/co_worker.h"
#include <assert.h>
#include <format>
#include "co/mysql/co_mysql.h"
#include "MysqlConnManager.h"
#include "utils/exe_utils.h"
#include "utils/ini_utils.h"

MysqlConnManager* MysqlConnManager::getInstance()
{
    static MysqlConnManager *g_instance = new MysqlConnManager();
    return g_instance;
}

MysqlConnManager::MysqlConnManager()
{
    m_mysql = nullptr;
}

MysqlConnManager::~MysqlConnManager()
{
    delete m_mysql;
    m_mysql = nullptr;
}

CoMysql* MysqlConnManager::getMysql()
{
    return m_mysql;
}

Coroutine<void> MysqlConnManager::init()
{
    std::string configDirPath = ExeUtils::getExeDirPath() + "//..//配置文件";

    IniUtils setIni;
    setIni.load(configDirPath + "//mysql.ini");

    auto addr = setIni.getKeyValue("数据库配置", "地址");
    auto user = setIni.getKeyValue("数据库配置", "用户名");
    auto pwd = setIni.getKeyValue("数据库配置", "密码");
    auto dbName = setIni.getKeyValue("数据库配置", "数据库名");
    auto port = std::stoi(setIni.getKeyValue("数据库配置", "端口"));

    // 初始化数据库链接
    m_mysql = new CoMysql(addr.c_str(), user.c_str(), pwd.c_str(), dbName.c_str(), port);
    co_return;
}

Coroutine<void> MysqlConnManager::run()
{
    co_return;
}

Coroutine<void> MysqlConnManager::stop()
{
    co_return;
}