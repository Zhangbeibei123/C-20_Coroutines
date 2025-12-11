#include "framework/framework_plugin.h"
#include "Emulator.h"

int32_t plugin_module_level()
{
    return 0;
}

const char *plugin_module_name()
{
    return "Emulator";
}

const char *plugin_module_desc()
{
    return "Emulator";
}

static Coroutine<void> init()
{
    co_await EmulatorManager::getInstance()->init();
    co_return;
}

static Coroutine<void> run()
{
    EmulatorManager::getInstance()->run();
    co_return;
}

static Coroutine<void> stop()
{
    co_await EmulatorManager::getInstance()->stop();
    co_return;
}

bool plugin_module_load(struct FrameworkModule *m)
{
    m->init = init;
    m->run = run;
    m->stop = stop;

    return true;
}

bool plugin_module_unload(struct FrameworkModule *m)
{
    delete EmulatorManager::getInstance();
    return true;
}
