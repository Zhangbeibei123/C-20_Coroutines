#include "framework/framework_plugin.h"
#include "co/co_coroutine.h"

#include "MysqlConnManager.h"
#include <future>
#include <functional>
#include "MysqlConnManager.h"

int32_t plugin_module_level()
{
    return INT_MIN;
}

const char *plugin_module_name()
{
    return "DBSvr Mysql";
}

const char *plugin_module_desc()
{
    return "DBSvr.Mysql plugin";
}


static Coroutine<void> init()
{
    co_await MysqlConnManager::getInstance()->init();
    co_return;
}

static Coroutine<void> run()
{
    MysqlConnManager::getInstance()->run();
    co_return;
}

static Coroutine<void> stop()
{
    co_await MysqlConnManager::getInstance()->stop();
    co_return;
}

bool plugin_module_load(struct FrameworkModule* m)
{
    m->init = init;
    m->run = run;
    m->stop = stop;

    return true;
}

bool plugin_module_unload(struct FrameworkModule* m)
{
    delete  MysqlConnManager::getInstance();
    return true;
}
